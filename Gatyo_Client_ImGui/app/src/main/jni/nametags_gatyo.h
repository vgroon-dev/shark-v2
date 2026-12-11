#pragma once
// Nametags portado de GatoClient (NoveraNametags.cpp): un recuadro sobre cada
// jugador con su nombre, los totems que uso (" -N" con el degradado de la
// paleta), el nombre de los amigos en degradado y, arriba, la segunda mano, la
// armadura y el item de la mano con su cantidad.
//
// Igual que el original, el hilo del juego arma la lista (NametagsOnNormalTick)
// y el overlay solo dibuja la ultima copia; aca ademas cada posicion se
// interpola entre ticks, como la tarjeta del TargetHUD, para que el recuadro
// no salte a 20 por segundo.
//
// Los iconos son las texturas del juego (Images/nametag_items_gatyo.h) y se
// eligen por el nombre del item (Item + 0xF0, ver AcItemName). Lo que no tiene
// textura ahi se dibuja como un cuadro con su inicial.
// Fuera del original: la vida junto al nombre y los colores del nombre del
// servidor (opcionales). Los tags de mobs e items tirados no se portaron.

#include "Images/nametag_items_gatyo.h"
#include <unordered_map>

static const int kNtSlots = 6;  // segunda mano, casco, pechera, pantalones, botas, mano

struct NtItem {
	int16_t icon = -1;  // indice en kNtIconSources, -1 = sin textura
	uint8_t count = 0;
	char letter = 0;    // 0 = slot vacio
};

struct NtTag {
	std::string name;     // nombre de la cuenta (amigos)
	std::string nameTag;  // nametag con los colores del servidor
	glm::vec3 eye, prevEye;
	int health = 0, pops = 0;
	bool isFriend = false, self = false;
	NtItem items[kNtSlots];
};

static std::mutex g_ntMutex;
static std::vector<NtTag> g_ntShared;  // la escribe el juego con g_ntMutex
static double g_ntStamp = 0.0;         // cuando se publico (para interpolar)

static int NtIconIndex(const char* name) {
	static std::unordered_map<std::string, int> index;
	if (index.empty()) {
		for (int i = 0; i < (int)IM_ARRAYSIZE(kNtIconSources); i++) index[kNtIconSources[i].name] = i;
	}
	auto it = index.find(name);
	return it != index.end() ? it->second : -1;
}

static NtItem NtItemFromName(const char* name, int count) {
	NtItem out;
	if (!name || !*name) return out;
	out.icon = (int16_t)NtIconIndex(name);
	out.count = (uint8_t)ImClamp(count, 0, 255);
	out.letter = (char)toupper((unsigned char)name[0]);
	return out;
}

#if defined(__aarch64__)
static NtItem NtItemFromStack(void* stack) {
	return NtItemFromName(AcItemName(stack), AcStackCount(stack));
}

static void NtReadItems(Player* p, NtItem* items) {
	items[0] = NtItemFromStack(OffhandFn<void* (*)(void*)>(GatyoInventory::ActorGetOffhandSlot)(p));
	char* equip = OffhandFn<char* (*)(void*)>(Ac::ActorEquipment)((char*)p + 8);
	void* armor = equip ? *(void**)(equip + Ac::kEquipmentArmor) : nullptr;
	for (int slot = 0; slot < 4; slot++) items[1 + slot] = armor ? NtItemFromStack(OffhandSlotItem(armor, slot)) : NtItem();
	// mano: el slot elegido de su inventario (lo actualiza el MobEquipment del servidor)
	int held = AcClientSlot((LocalPlayer*)p);
	void* container = OffhandContainer((LocalPlayer*)p);
	items[5] = container && held >= 0 && held < kAcHotbarSlots ? NtItemFromStack(OffhandSlotItem(container, held)) : NtItem();
}

// El jugador falso virtual no tiene actor: lleva el equipo del ajuste.
static void NtFakeItems(NtItem* items) {
	int set = ImClamp(fakePlayerArmor, 0, 3);
	auto bare = [](const char* full) { return full ? strchr(full, ':') + 1 : nullptr; };
	items[0] = FakePlayerHoldsTotem() ? NtItemFromName("totem_of_undying", 1) : NtItem();
	for (int slot = 0; slot < 4; slot++) items[1 + slot] = NtItemFromName(bare(kNpcGear[set][slot]), 1);
	items[5] = NtItemFromName(bare(kNpcGear[set][4]), 1);
}
#endif

// Desde NormalTick, despues de armar nearPlayerList (y del jugador falso).
static void NametagsOnNormalTick(LocalPlayer* lp, const std::vector<Player*>& players) {
	static std::unordered_map<std::string, glm::vec3> lastEye;
	if (!nametags || !lp) {
		std::lock_guard<std::mutex> lock(g_ntMutex);
		g_ntShared.clear();
		lastEye.clear();
		return;
	}
	std::vector<NtTag> tags;
	auto push = [&](NtTag& tag) {
		auto it = lastEye.find(tag.name);
		// un salto grande (teleport, reaparecer) no se interpola
		tag.prevEye = it != lastEye.end() && glm::length(it->second - tag.eye) < 6.0f ? it->second : tag.eye;
		tags.push_back(std::move(tag));
	};
	for (const PlayerStruct& p : nearPlayerList) {
		if (p.isBot) continue;
		NtTag tag;
		tag.name = p.nickname;
		tag.nameTag = p.nameTag.empty() ? p.nickname : p.nameTag;
		tag.eye = glm::vec3(p.position.x, p.position.y, p.position.z);
		tag.health = p.health;
		tag.pops = p.pops;
		tag.isFriend = p.isFriend;
#if defined(__aarch64__)
		if (ntArmor) {
			Player* actor = nullptr;
			for (Player* a : players) {
				if ((Actor*)a != (Actor*)lp && a->getName() == p.nickname) { actor = a; break; }
			}
			if (actor) NtReadItems(actor, tag.items);
			else if (p.nickname == kFakePlayerName) NtFakeItems(tag.items);
		}
#endif
		push(tag);
	}
	if (ntSelf) {
		NtTag tag;
		tag.name = lp->getName();
		tag.nameTag = lp->getNameTag();
		if (tag.nameTag.empty()) tag.nameTag = tag.name;
		const vec3_t* pos = lp->getPosition();
		tag.eye = glm::vec3(pos->x, pos->y, pos->z);
		tag.health = lp->getHealth();
		auto pops = g_popCounts.find(tag.name);
		if (pops != g_popCounts.end()) tag.pops = pops->second;
		tag.self = true;
#if defined(__aarch64__)
		if (ntArmor) NtReadItems((Player*)lp, tag.items);
#endif
		push(tag);
	}
	lastEye.clear();
	for (const NtTag& t : tags) lastEye[t.name] = t.eye;
	std::lock_guard<std::mutex> lock(g_ntMutex);
	g_ntShared.swap(tags);
	g_ntStamp = GatyoNow();
}

static void NametagsReset() {
	std::lock_guard<std::mutex> lock(g_ntMutex);
	g_ntShared.clear();
}

// ---------------------------------------------------------------------------
// Render
// ---------------------------------------------------------------------------
static GLuint NtTexture(int icon) {
	static GLuint textures[IM_ARRAYSIZE(kNtIconSources)] = {};
	if (icon < 0 || icon >= (int)IM_ARRAYSIZE(kNtIconSources)) return 0;
	if (!textures[icon]) {
		textures[icon] = CreateTextureFromMemoryPNG(kNtIconSources[icon].png, (int)kNtIconSources[icon].size);
		if (textures[icon]) {
			// pixel art de 16x16: sin suavizado al agrandarlo
			glBindTexture(GL_TEXTURE_2D, textures[icon]);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		}
	}
	return textures[icon];
}

static void NtOutlinedText(ImDrawList* dl, float size, ImVec2 pos, ImU32 color, const char* text, float alpha) {
	ImU32 shadow = GatyoU32(ImVec4(0, 0, 0, 0.8f * alpha));
	dl->AddText(nullptr, size, ImVec2(pos.x + 1, pos.y + 1), shadow, text);
	dl->AddText(nullptr, size, pos, color, text);
}

// Texto con el degradado de la paleta, letra por letra.
static void NtGradientText(ImDrawList* dl, ImFont* font, float size, ImVec2 pos, const std::string& text, float alpha) {
	ImU32 shadow = GatyoU32(ImVec4(0, 0, 0, 0.8f * alpha));
	const char* s = text.c_str();
	const char* end = s + text.size();
	while (s < end) {
		unsigned int c = 0;
		int len = ImTextCharFromUtf8(&c, s, end);
		if (len <= 0) break;
		std::string glyph(s, len);
		float w = font->CalcTextSizeA(size, FLT_MAX, 0.0f, glyph.c_str()).x;
		ImU32 color = GatyoU32(GatyoVisualColor(ImVec2(pos.x + w * 0.5f, pos.y), alpha));
		dl->AddText(font, size, ImVec2(pos.x + 1, pos.y + 1), shadow, glyph.c_str());
		dl->AddText(font, size, pos, color, glyph.c_str());
		pos.x += w;
		s += len;
	}
}

static void NtDrawItem(ImDrawList* dl, const NtItem& item, ImVec2 min, float size, float fontSize, float alpha) {
	ImVec2 max(min.x + size, min.y + size);
	GLuint tex = NtTexture(item.icon);
	if (tex) {
		dl->AddImage((ImTextureID)(intptr_t)tex, min, max, ImVec2(0, 0), ImVec2(1, 1), GatyoU32(ImVec4(1, 1, 1, alpha)));
	} else {
		// sin textura: un cuadro con la inicial del item
		dl->AddRectFilled(min, max, GatyoU32(ImVec4(0.1f, 0.1f, 0.12f, 0.7f * alpha)), size * 0.18f);
		dl->AddRect(min, max, GatyoU32(ImVec4(1, 1, 1, 0.35f * alpha)), size * 0.18f);
		char letter[2] = {item.letter, 0};
		ImVec2 ts = ImGui::GetFont()->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, letter);
		dl->AddText(nullptr, fontSize, ImVec2(min.x + (size - ts.x) * 0.5f, min.y + (size - ts.y) * 0.5f), GatyoU32(ImVec4(1, 1, 1, alpha)), letter);
	}
	if (item.count > 1) {
		char count[8];
		snprintf(count, sizeof(count), "%d", item.count);
		float countSize = fontSize * 0.8f;
		ImVec2 ts = ImGui::GetFont()->CalcTextSizeA(countSize, FLT_MAX, 0.0f, count);
		NtOutlinedText(dl, countSize, ImVec2(max.x - ts.x + size * 0.08f, max.y - ts.y + size * 0.12f), GatyoU32(ImVec4(1, 1, 1, alpha)), count, alpha);
	}
}

// Desde el bloque de overlays del mundo (menu.h), con g_view armada.
static void RenderNametags(ImDrawList* dl) {
	if (!nametags) return;
	std::vector<NtTag> tags;
	double stamp;
	{
		std::lock_guard<std::mutex> lock(g_ntMutex);
		tags = g_ntShared;
		stamp = g_ntStamp;
	}
	if (tags.empty()) return;
	float t = ImSaturate((float)((GatyoNow() - stamp) / 0.05));
	ImFont* font = ImGui::GetFont();
	float baseFont = ImGui::GetFontSize() * 0.62f;
	float alpha = 1.0f;

	// los lejanos primero, asi los cercanos quedan encima
	for (NtTag& tag : tags) tag.prevEye = tag.prevEye + (tag.eye - tag.prevEye) * t;
	std::sort(tags.begin(), tags.end(), [](const NtTag& a, const NtTag& b) {
		return glm::length(a.prevEye - g_view.cam) > glm::length(b.prevEye - g_view.cam);
	});

	for (const NtTag& tag : tags) {
		glm::vec3 eye = tag.prevEye;  // ya interpolada
		float dist = glm::length(eye - g_view.cam);
		// el propio solo en tercera persona (la camara lejos de los ojos)
		if (tag.self && dist < 1.0f) continue;
		ImVec2 anchor;
		if (!GatyoWorldToScreen(g_view, eye + glm::vec3(0.0f, 0.75f, 0.0f), anchor)) continue;
		float scale = ntDynamic ? fmaxf(0.5f, fminf(2.0f, 3.0f / ImMax(dist, 0.1f))) * ntTextSize : ntTextSize;
		float fontSize = baseFont * scale;
		float padX = 3.0f * scale * scaleGlobal, padY = 1.0f * scale * scaleGlobal;

		// partes del texto: nombre (con o sin colores), vida y " -N"
		std::vector<ColoredText> parts = convertMinecraftColorsToImGui(tag.nameTag, ImVec4(1, 1, 1, 1));
		std::string plain;
		for (const auto& p : parts) plain += p.text;
		for (char& c : plain) if (c == '\n') c = ' ';
		for (auto& p : parts) for (char& c : p.text) if (c == '\n') c = ' ';
		std::string health = ntHealth ? " " + std::to_string(tag.health) : "";
		std::string pops = tag.pops > 0 ? " -" + std::to_string(tag.pops) : "";
		float nameW = font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, plain.c_str()).x;
		float healthW = health.empty() ? 0.0f : font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, health.c_str()).x;
		float popsW = pops.empty() ? 0.0f : font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, pops.c_str()).x;
		float textW = nameW + healthW + popsW;
		float textH = fontSize;

		ImVec2 rmin(anchor.x - textW * 0.5f - padX, anchor.y - textH * 0.5f - padY);
		ImVec2 rmax(anchor.x + textW * 0.5f + padX, anchor.y + textH * 0.5f + padY);
		dl->AddRectFilled(rmin, rmax, GatyoU32(ImVec4(0, 0, 0, ntOpacity / 255.0f)));
		ImU32 rect = GatyoU32(ImVec4(ntRectColor[0], ntRectColor[1], ntRectColor[2], ntRectColor[3]));
		if (ntMode == 1) dl->AddRectFilled(ImVec2(rmin.x, rmax.y), ImVec2(rmax.x, rmax.y + 1.5f * scale * scaleGlobal), rect);
		else if (ntMode == 2) dl->AddRect(rmin, rmax, rect, 0.0f, 0, ImMax(1.0f, 1.0f * scale * scaleGlobal));

		ImVec2 pos(rmin.x + padX, rmin.y + padY);
		if (tag.isFriend) {
			NtGradientText(dl, font, fontSize, pos, plain, alpha);
		} else if (ntColoredNames) {
			ImVec2 at = pos;
			for (const auto& p : parts) {
				NtOutlinedText(dl, fontSize, at, GatyoU32(ImVec4(p.color.x, p.color.y, p.color.z, alpha)), p.text.c_str(), alpha);
				at.x += font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, p.text.c_str()).x;
			}
		} else {
			NtOutlinedText(dl, fontSize, pos, GatyoU32(ImVec4(1, 1, 1, alpha)), plain.c_str(), alpha);
		}
		pos.x += nameW;
		if (!health.empty()) {
			ImVec4 hc = tag.health > 10 ? GatyoState::Healthy : (tag.health > 5 ? GatyoState::Warning : GatyoState::Danger);
			hc.w = alpha;
			NtOutlinedText(dl, fontSize, pos, GatyoU32(hc), health.c_str(), alpha);
			pos.x += healthW;
		}
		if (!pops.empty()) NtGradientText(dl, font, fontSize, pos, pops, alpha);

		if (!ntArmor) continue;
		int count = 0;
		for (const NtItem& it : tag.items) if (it.letter) count++;
		if (count == 0) continue;
		float icon = fontSize * 1.25f;
		float spacing = icon * 1.08f;
		float x = anchor.x - spacing * count * 0.5f + (spacing - icon) * 0.5f;
		float y = rmin.y - icon - 2.0f * scale * scaleGlobal;
		for (const NtItem& it : tag.items) {
			if (!it.letter) continue;
			NtDrawItem(dl, it, ImVec2(x, y), icon, fontSize * 0.7f, alpha);
			x += spacing;
		}
	}
}
