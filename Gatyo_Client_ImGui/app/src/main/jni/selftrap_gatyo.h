#pragma once
// SelfTrap: rodea al jugador con obsidiana (o netherite). Portado del SelfTrap
// de GatoClient, pero con el esqueleto del resto de la suite en vez de su
// PlayerUtil/InventoryUtil: el cambio de slot y la colocacion salen por las
// mismas rutas que el terreno de AutoCrystalX (AcSwitchSlot + buildBlock
// apoyado en un bloque vecino).
//
//   Forma: un anillo cuadrado alrededor de la huella del AABB del jugador (1 o
//   2 celdas por eje, asi que funciona aunque estes parado en el borde de un
//   bloque). Altura = capas desde los pies; grosor = anillos hacia afuera;
//   techo opcional sobre la cabeza.
//
//   Rapido y barato: sin asignaciones en el tick (la lista de candidatos es un
//   arreglo fijo), orden de adentro hacia afuera y de abajo hacia arriba para
//   que cada capa se apoye en la anterior, un solo cambio de slot por tick
//   (solo si hay algo que poner), y cuando la jaula esta completa el escaneo
//   se espacia en vez de recorrerla cada tick. Las celdas intentadas esperan
//   unos ticks a que el servidor confirme antes de repetirse.

#if defined(__aarch64__)

static bool g_stWas = false;
static uint32_t g_stIdleUntil = 0;  // sin escanear hasta este tick (jaula completa)

// Forma de la jaula del tick anterior: si cambia (te moviste o tocaste un
// ajuste) se escanea de inmediato aunque estuviera en reposo.
struct StShape {
	int fx0, fz0, fx1, fz1, feetY, height, thickness, roof, corners;
};
static StShape g_stShape = {};

// Intentos recientes: la celda no se repite hasta que pasen kStRetryTicks.
static const int kStRetryTicks = 3;
static const int kStMaxBpt = 10;
struct StAttempt {
	uint64_t key;
	uint32_t tick;  // 0 = hueco libre (el contador de la suite arranca en 1)
};
static StAttempt g_stRecent[64];
static int g_stRecentHead = 0;

struct StCand {
	vec3_ti clicked;
	unsigned char face;
	uint64_t key;
};

// Entidades que estorban dentro de la zona: se llena solo cuando hay algun
// candidato, y el vector se reusa entre ticks.
static std::vector<GaxBox> g_stBlockers;

static bool StRecentlyTried(uint64_t key) {
	for (const StAttempt& a : g_stRecent) {
		if (a.tick != 0 && a.key == key && AcTicksSince(a.tick) < kStRetryTicks) return true;
	}
	return false;
}

static void StNoteAttempt(uint64_t key) {
	g_stRecent[g_stRecentHead] = {key, g_acTick};
	g_stRecentHead = (g_stRecentHead + 1) % (int)(sizeof(g_stRecent) / sizeof(g_stRecent[0]));
}

static void StReset() {
	memset(g_stRecent, 0, sizeof(g_stRecent));
	g_stRecentHead = 0;
	g_stIdleUntil = 0;
	g_stShape = {};
	g_stBlockers.clear();
}

// Cajas de entidades dentro del volumen de la jaula. Los objetos chicos
// (items, orbes, flechas) no impiden colocar, y los cristales se intentan de
// todos modos: si estorban el servidor lo rechaza y el reintento espera.
static void StCollectBlockers(Level* level, float x0, float y0, float z0, float x1, float y1, float z1) {
	g_stBlockers.clear();
	for (Mob* mob : level->getRuntimeActorList()) {
		if (!GaxValid(mob) || AcIsCrystal(mob)) continue;
		const GaxBox& b = GaxAABB(mob);
		if (b.upper.x - b.lower.x < 0.45f && b.upper.y - b.lower.y < 0.45f) continue;
		if (b.lower.x >= x1 || b.upper.x <= x0 || b.lower.y >= y1 || b.upper.y <= y0 ||
			b.lower.z >= z1 || b.upper.z <= z0) continue;
		g_stBlockers.push_back(b);
	}
}

static bool StCellFree(int x, int y, int z) {
	float x0 = (float)x + 0.001f, x1 = (float)x + 0.999f;
	float y0 = (float)y + 0.001f, y1 = (float)y + 0.999f;
	float z0 = (float)z + 0.001f, z1 = (float)z + 0.999f;
	for (const GaxBox& b : g_stBlockers) {
		if (b.lower.x >= x1 || b.upper.x <= x0) continue;
		if (b.lower.y >= y1 || b.upper.y <= y0) continue;
		if (b.lower.z >= z1 || b.upper.z <= z0) continue;
		return false;
	}
	return true;
}

static void SelfTrapOnNormalTick(LocalPlayer* lp, Level* level, GameMode* gm) {
	if (!selfTrap) {
		if (g_stWas) StReset();
		g_stWas = false;
		return;
	}
	g_stWas = true;
	AcAdvanceTick();
	if (panic || inMenu || !lp || !level || !gm || !GaxValid(lp) || lp->getHealth() <= 0) return;
	if (AcEatingActive(lp)) return;  // cambiar de slot cortaria la manzana
	BlockSource* region = lp->getDimensionBlockSource();
	if (!region) return;

	// Huella del jugador en celdas (el AABB puede cruzar el borde de un bloque).
	const GaxBox& me = GaxAABB(lp);
	StShape shape;
	shape.fx0 = (int)floorf(me.lower.x + 0.001f);
	shape.fx1 = ImMax(shape.fx0, (int)floorf(me.upper.x - 0.001f));
	shape.fz0 = (int)floorf(me.lower.z + 0.001f);
	shape.fz1 = ImMax(shape.fz0, (int)floorf(me.upper.z - 0.001f));
	shape.feetY = (int)floorf(me.lower.y + 0.01f);
	shape.height = ImClamp(selfTrapHeight, 1, 6);
	shape.thickness = ImClamp(selfTrapThickness, 1, 3);
	shape.roof = selfTrapRoof ? 1 : 0;
	shape.corners = selfTrapCorners ? 1 : 0;
	bool moved = memcmp(&shape, &g_stShape, sizeof(shape)) != 0;
	g_stShape = shape;
	// jaula completa: se espacia el escaneo mientras nada cambie
	if (!moved && (int32_t)(g_acTick - g_stIdleUntil) < 0) return;

	// Escaneo: de adentro hacia afuera y de abajo hacia arriba. Una celda sirve
	// si esta en aire, no se intento hace poco y tiene un vecino solido donde
	// apoyarla (el piso, un muro ya puesto o el terreno).
	const int budget = ImClamp(selfTrapBlocksPerTick, 1, kStMaxBpt);
	StCand cand[kStMaxBpt];
	int n = 0;
	bool pending = false;     // hay celdas esperando confirmacion del servidor
	bool blockersReady = false;
	const int reach = shape.thickness;
	auto consider = [&](int x, int y, int z) {
		if (n >= budget) return;
		uint64_t key = AcPackCell(x, y, z);
		if (StRecentlyTried(key)) { pending = true; return; }
		if (!AcIsAir(AcBlockAt(region, x, y, z))) return;
		vec3_ti cell{x, y, z};
		vec3_ti clicked = cell;
		unsigned char face = 0;
		if (!AcxAnchor(region, cell, clicked, face)) return;
		if (!blockersReady) {
			StCollectBlockers(level, (float)(shape.fx0 - reach), (float)shape.feetY, (float)(shape.fz0 - reach),
				(float)(shape.fx1 + reach + 1), (float)(shape.feetY + shape.height + 1), (float)(shape.fz1 + reach + 1));
			blockersReady = true;
		}
		if (!StCellFree(x, y, z)) { pending = true; return; }
		cand[n++] = StCand{clicked, face, key};
	};
	for (int r = 1; r <= shape.thickness && n < budget; r++) {
		int x0 = shape.fx0 - r, x1 = shape.fx1 + r, z0 = shape.fz0 - r, z1 = shape.fz1 + r;
		for (int y = shape.feetY; y < shape.feetY + shape.height && n < budget; y++) {
			for (int x = x0; x <= x1 && n < budget; x++) {
				for (int z = z0; z <= z1 && n < budget; z++) {
					bool onX = (x == x0 || x == x1), onZ = (z == z0 || z == z1);
					if (!onX && !onZ) continue;                      // interior del anillo
					if (onX && onZ && !shape.corners) continue;      // esquinas opcionales
					consider(x, y, z);
				}
			}
		}
	}
	if (shape.roof) {
		int ry = shape.feetY + shape.height;
		for (int x = shape.fx0; x <= shape.fx1 && n < budget; x++) {
			for (int z = shape.fz0; z <= shape.fz1 && n < budget; z++) consider(x, ry, z);
		}
	}

	if (n == 0) {
		g_stIdleUntil = pending ? 0 : g_acTick + 4;
		return;
	}

	// Colocacion: un solo cambio de slot para todo el tick. Con Netherite se
	// prefiere ese bloque y, si no hay en la hotbar, se usa obsidiana.
	void* ci = (void*)CI;
	AcSlotsBegin(lp);
	int slot = -1;
	if (selfTrapNetherite) slot = AcSwitchSlot(lp, ci, selfTrapSwitch, Ac::NameNetheriteBlock);
	if (slot < 0) slot = AcSwitchSlot(lp, ci, selfTrapSwitch, Ac::NameObsidian);
	if (slot >= 0) {
		for (int i = 0; i < n; i++) {
			OffhandFn<void (*)(void*, const void*, unsigned char, bool)>(Ac::GameModeBuildBlock)(
				(void*)gm, &cand[i].clicked, cand[i].face, false);
			StNoteAttempt(cand[i].key);
		}
		g_stIdleUntil = 0;
	} else {
		g_stIdleUntil = g_acTick + 10;  // sin bloques en la hotbar: no insistir cada tick
	}
	AcSlotsEnd(lp, ci);
}

#else
// Otros ABIs: no-op con la misma firma.
static void SelfTrapOnNormalTick(LocalPlayer*, Level*, GameMode*) {}
#endif
