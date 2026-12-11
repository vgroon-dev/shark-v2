#pragma once
// Surround: obsidiana alrededor de los pies (y debajo), la defensa clasica
// contra cristales. Portado del Surround de GatoClient con el esqueleto del
// SelfTrap: AcSwitchSlot + buildBlock apoyado en un bloque vecino, y las
// celdas intentadas esperan al servidor antes de repetirse.
//
//   - Dinamico, como el original: la huella del AABB (1 o 2 celdas por eje,
//     asi sirve aunque estes en el borde de un bloque) y un anillo a la
//     altura de los pies alrededor de ella.
//   - Piso: el bloque bajo cada celda de la huella (en el original sale por
//     la rama del boton cuando el boton esta apagado).
//   - Soporte: si una pared no tiene donde apoyarse, primero va el bloque de
//     abajo (el blockBelow del original).
//   - Diagonales, Netherite si no hay obsidiana y Apagar al saltar, como el
//     original. Centrar no teletransporta: empuja unos ticks hacia el centro
//     del bloque con la velocidad, para que el movimiento siga siendo normal.
//   - Romper cristales: solo los que ocupan un hueco pendiente (el original
//     golpeaba todos los que tenia cerca).
//   - Render de los huecos pendientes, con fade al taparse.

// Estado para la UI (lo publica el tick, lo lee el menu).
enum SurroundStatus { SR_ST_IDLE, SR_ST_DONE, SR_ST_PLACING, SR_ST_NO_BLOCKS, SR_ST_BLOCKED, SR_ST_PAUSED };
static std::atomic<int> g_srStatus{SR_ST_IDLE};

static const char* SurroundStatusText() {
	switch (g_srStatus.load()) {
		case SR_ST_DONE: return T(S_SurroundStDone);
		case SR_ST_PLACING: return T(S_SurroundStPlacing);
		case SR_ST_NO_BLOCKS: return T(S_SurroundStNoBlocks);
		case SR_ST_BLOCKED: return T(S_SurroundStBlocked);
		case SR_ST_PAUSED: return T(S_SurroundStPaused);
	}
	return T(S_SurroundStIdle);
}

// Huecos pendientes para el overlay (copia bajo mutex, sin punteros del juego).
static std::mutex g_srCellsMutex;
static std::vector<vec3_ti> g_srCellsShared;

#if defined(__aarch64__)

// Celdas intentadas hace poco: no se repiten hasta que el servidor tuvo
// tiempo de confirmar (o de rechazar) la colocacion. La usan Surround y
// Platform, cada uno con la suya.
struct AcRetryRing {
	StAttempt slots[64] = {};
	int head = 0;
	bool Recent(uint64_t key, int ticks) const {
		for (const StAttempt& a : slots) {
			if (a.tick != 0 && a.key == key && AcTicksSince(a.tick) < ticks) return true;
		}
		return false;
	}
	void Note(uint64_t key) {
		slots[head] = {key, g_acTick};
		head = (head + 1) % 64;
	}
	void Clear() {
		memset(slots, 0, sizeof(slots));
		head = 0;
	}
};

static const int kSrRetryTicks = 3;
static const int kSrMaxBpt = 10;
static bool g_srWas = false;
static int g_srCenterTicks = 0;
static uint32_t g_srLastPlace = 0;
static AcRetryRing g_srRetry;
static std::unordered_map<uint64_t, uint32_t> g_srCrystalHits;  // rid -> tick del golpe (no repetir)

static void SrPublishCells(const std::vector<vec3_ti>& cells) {
	std::lock_guard<std::mutex> lock(g_srCellsMutex);
	g_srCellsShared = cells;
}

static void SrReset() {
	g_srWas = false;
	g_srCenterTicks = 0;
	g_srLastPlace = 0;
	g_srRetry.Clear();
	g_srCrystalHits.clear();
	SrPublishCells({});
}

// El jugador apreto saltar en el ultimo paquete de movimiento.
static bool SrJumpPressed() {
	return AuthInputLive() && (AuthInput(AUTH_JUMP_DOWN) || AuthInput(AUTH_JUMP_CURRENT_RAW));
}

static bool SrBoxHitsCell(const GaxBox& b, const vec3_ti& c) {
	return b.lower.x < c.x + 0.999f && b.upper.x > c.x + 0.001f && b.lower.y < c.y + 0.999f && b.upper.y > c.y + 0.001f &&
		   b.lower.z < c.z + 0.999f && b.upper.z > c.z + 0.001f;
}

static void SurroundOnNormalTick(LocalPlayer* lp, Level* level, GameMode* gm) {
	if (!surround) {
		if (g_srWas) SrReset();
		g_srStatus = SR_ST_IDLE;
		return;
	}
	if (!g_srWas) g_srCenterTicks = surroundCenter ? 8 : 0;  // recien encendido
	g_srWas = true;
	AcAdvanceTick();
	if (panic || inMenu || !lp || !level || !gm || !GaxValid(lp) || lp->getHealth() <= 0) return;
	if (surroundJumpDisable && SrJumpPressed()) {
		surround = false;
		SrReset();
		g_srStatus = SR_ST_IDLE;
		return;
	}
	BlockSource* region = lp->getDimensionBlockSource();
	if (!region) return;

	// Centrar: unos ticks de velocidad hacia el centro del bloque (tope 0.2
	// por tick para no pasar por un salto de velocidad).
	const GaxBox& me = GaxAABB(lp);
	if (g_srCenterTicks > 0) {
		g_srCenterTicks--;
		float cx = (me.lower.x + me.upper.x) * 0.5f, cz = (me.lower.z + me.upper.z) * 0.5f;
		float dx = floorf(cx) + 0.5f - cx, dz = floorf(cz) + 0.5f - cz;
		vec3_t* v = FlyVelocity(lp);
		bool done = fabsf(dx) < 0.03f && fabsf(dz) < 0.03f;
		v->x = done ? 0.0f : ImClamp(dx, -0.2f, 0.2f);
		v->z = done ? 0.0f : ImClamp(dz, -0.2f, 0.2f);
		if (done) g_srCenterTicks = 0;
	}

	// Huella en celdas y altura de los pies (la tolerancia evita parpadear
	// entre dos alturas, como el original).
	int fx0 = (int)floorf(me.lower.x + 0.001f), fx1 = ImMax(fx0, (int)floorf(me.upper.x - 0.001f));
	int fz0 = (int)floorf(me.lower.z + 0.001f), fz1 = ImMax(fz0, (int)floorf(me.upper.z - 0.001f));
	int feetY = (int)floorf(me.lower.y + 0.05f);

	// Lista en orden de colocacion: piso, soportes y despues las paredes, asi
	// cada una ya tiene donde apoyarse. Las celdas con aire van todas al
	// render; solo las apoyables y libres son candidatas.
	struct Cand {
		vec3_ti cell, clicked;
		unsigned char face;
		uint64_t key;
	};
	Cand cand[kSrMaxBpt];
	int n = 0;
	const int budget = ImClamp(surroundBlocksPerTick, 1, kSrMaxBpt);
	std::vector<vec3_ti> missing;
	bool blockersReady = false, blocked = false;
	auto consider = [&](int x, int y, int z) {
		if (!AcIsAir(AcBlockAt(region, x, y, z))) return;
		vec3_ti cell{x, y, z};
		uint64_t key = AcPackCell(x, y, z);
		for (const vec3_ti& m : missing) if (m.x == x && m.y == y && m.z == z) return;  // soporte de dos paredes
		missing.push_back(cell);
		if (n >= budget || g_srRetry.Recent(key, kSrRetryTicks)) return;
		vec3_ti clicked = cell;
		unsigned char face = 0;
		if (!AcxAnchor(region, cell, clicked, face)) return;
		if (!blockersReady) {
			StCollectBlockers(level, (float)(fx0 - 2), (float)(feetY - 2), (float)(fz0 - 2), (float)(fx1 + 3), (float)(feetY + 2), (float)(fz1 + 3));
			blockersReady = true;
		}
		if (!StCellFree(x, y, z)) {
			blocked = true;
			return;
		}
		cand[n++] = Cand{cell, clicked, face, key};
	};
	if (surroundFloor) {
		for (int x = fx0; x <= fx1; x++) {
			for (int z = fz0; z <= fz1; z++) consider(x, feetY - 1, z);
		}
	}
	for (int x = fx0 - 1; x <= fx1 + 1; x++) {
		for (int z = fz0 - 1; z <= fz1 + 1; z++) {
			bool insideX = x >= fx0 && x <= fx1, insideZ = z >= fz0 && z <= fz1;
			if (insideX && insideZ) continue;                     // la huella misma
			if (!insideX && !insideZ && !surroundCorners) continue;  // diagonales
			if (!AcIsAir(AcBlockAt(region, x, feetY, z))) continue;
			// sin vecino donde apoyarla, primero el bloque de abajo
			vec3_ti wall{x, feetY, z}, clicked;
			unsigned char face;
			if (surroundSupport && !AcxAnchor(region, wall, clicked, face)) consider(x, feetY - 1, z);
			consider(x, feetY, z);
		}
	}
	if (surroundRender) SrPublishCells(missing);
	else SrPublishCells({});

	if (missing.empty()) {
		g_srStatus = SR_ST_DONE;
		return;
	}
	// mientras se centra la huella todavia cruza dos bloques: esperar ahorra
	// obsidiana
	if (g_srCenterTicks > 0) {
		g_srStatus = SR_ST_PLACING;
		return;
	}
	if (surroundEatStop && AcEatingActive(lp)) {  // cambiar de slot cortaria la manzana
		g_srStatus = SR_ST_PAUSED;
		return;
	}

	// Cristales en un hueco: se golpean (una vez cada 10 ticks por cristal)
	// para que el bloque pueda entrar.
	if (surroundBreakCrystals) {
		for (auto it = g_srCrystalHits.begin(); it != g_srCrystalHits.end();) {
			if (AcTicksSince(it->second) > 40) it = g_srCrystalHits.erase(it);
			else ++it;
		}
		for (AcEntity& c : AcCollectCrystals(lp, level, 5.0f)) {
			bool inGap = false;
			for (const vec3_ti& cell : missing) {
				if (SrBoxHitsCell(c.box, cell)) { inGap = true; break; }
			}
			if (!inGap) continue;
			auto hit = g_srCrystalHits.find(c.rid);
			if (hit != g_srCrystalHits.end() && AcTicksSince(hit->second) < 10) continue;
			AcAttack(gm, c.actor);
			lp->swing();
			g_srCrystalHits[c.rid] = g_acTick;
		}
	}

	if (n == 0) {
		g_srStatus = blocked ? SR_ST_BLOCKED : SR_ST_PLACING;
		return;
	}
	if (g_srLastPlace && AcTicksSince(g_srLastPlace) < surroundDelay) {
		g_srStatus = SR_ST_PLACING;
		return;
	}

	// Un solo cambio de slot para toda la tanda: obsidiana y, si no hay,
	// netherite.
	void* ci = (void*)CI;
	AcSlotsBegin(lp);
	int slot = AcSwitchSlot(lp, ci, surroundSwitch, Ac::NameObsidian);
	if (slot < 0 && surroundNetherite) slot = AcSwitchSlot(lp, ci, surroundSwitch, Ac::NameNetheriteBlock);
	if (slot >= 0) {
		for (int i = 0; i < n; i++) {
			if (surroundRotate) {
				glm::vec3 target((float)cand[i].cell.x + 0.5f, (float)cand[i].cell.y + 0.5f, (float)cand[i].cell.z + 0.5f);
				AcAimAt(GaxPos(lp), target);
			}
			OffhandFn<void (*)(void*, const void*, unsigned char, bool)>(Ac::GameModeBuildBlock)(
				(void*)gm, &cand[i].clicked, cand[i].face, false);
			g_srRetry.Note(cand[i].key);
		}
		g_srLastPlace = g_acTick;
		g_srStatus = SR_ST_PLACING;
	} else {
		g_srStatus = SR_ST_NO_BLOCKS;
	}
	AcSlotsEnd(lp, ci);
}

#else
// Otros ABIs: no-op con la misma firma.
static void SurroundOnNormalTick(LocalPlayer*, Level*, GameMode*) {}
#endif

// ---------------------------------------------------------------------------
// Overlay: huecos pendientes, y los que se taparon se desvanecen
// ---------------------------------------------------------------------------
struct SrFade {
	vec3_ti cell;
	float alpha;
	bool live;
};
static std::unordered_map<uint64_t, SrFade> g_srFade;

static void RenderSurround(ImDrawList* dl) {
	if (!surround || !surroundRender || !g_viewValid) {
		g_srFade.clear();
		return;
	}
	std::vector<vec3_ti> cells;
	{
		std::lock_guard<std::mutex> lock(g_srCellsMutex);
		cells = g_srCellsShared;
	}
	float dt = ImGui::GetIO().DeltaTime;
	for (auto& kv : g_srFade) kv.second.live = false;
	for (const vec3_ti& c : cells) {
		// misma clave que AcPackCell (que solo existe en arm64)
		uint64_t key = ((uint64_t)(uint32_t)(c.x & 0x1FFFFF)) | ((uint64_t)(uint32_t)(c.z & 0x1FFFFF) << 21) | ((uint64_t)(uint32_t)(c.y & 0x1FFFFF) << 42);
		SrFade& f = g_srFade[key];
		f.cell = c;
		f.live = true;
	}
	for (auto it = g_srFade.begin(); it != g_srFade.end();) {
		SrFade& f = it->second;
		f.alpha = f.live ? ImMin(1.0f, f.alpha + dt * 8.0f) : (surroundFade ? f.alpha - dt * 2.5f : 0.0f);
		if (f.alpha <= 0.0f && !f.live) {
			it = g_srFade.erase(it);
			continue;
		}
		glm::vec3 lo((float)f.cell.x, (float)f.cell.y, (float)f.cell.z);
		ImVec4 fill(surroundFillColor[0], surroundFillColor[1], surroundFillColor[2], surroundFillColor[3] * f.alpha);
		ImVec4 line(surroundLineColor[0], surroundLineColor[1], surroundLineColor[2], surroundLineColor[3] * f.alpha);
		GatyoBox3D(dl, g_view, lo, lo + glm::vec3(1.0f), GatyoU32(line), ImMax(1.0f, 1.3f * scaleGlobal), GatyoU32(fill));
		++it;
	}
}
