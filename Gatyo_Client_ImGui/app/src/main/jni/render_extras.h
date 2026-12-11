#ifndef GATYO_RENDER_EXTRAS
#define GATYO_RENDER_EXTRAS

#include <map>
#include <string>
#include <vector>
#include <cstdio>
#include <algorithm>
#include "build_info.h"

// ---------------------------------------------------------------------------
// TPS: se calcula con los ticks reales del servidor local, no con el framerate.
// g_tickCount se incrementa en ClientInstance_onTick (main.cpp).
// ---------------------------------------------------------------------------
static float g_tpsValue = 20.0f;
static float g_tpsSampleTime = -1.0f;
static long long g_tpsSampleTicks = 0;

void UpdateTpsSample() {
    float now = ImGui::GetTime();
    if (g_tpsSampleTime < 0.0f) {
        g_tpsSampleTime = now;
        g_tpsSampleTicks = g_tickCount;
        return;
    }
    float elapsed = now - g_tpsSampleTime;
    if (elapsed >= 0.5f) {
        g_tpsValue = (float)(g_tickCount - g_tpsSampleTicks) / elapsed;
        g_tpsSampleTime = now;
        g_tpsSampleTicks = g_tickCount;
    }
}

// Historial de FPS a 10 muestras por segundo, hasta 30 s.
static const int kFpsHistorySize = 300;
static float g_fpsHistory[kFpsHistorySize];
static int g_fpsHistoryHead = 0;
static int g_fpsHistoryCount = 0;
static double g_fpsLastSample = 0.0;

void UpdateFpsHistory() {
    double now = ImGui::GetTime();
    if (now - g_fpsLastSample < 0.1) return;
    g_fpsLastSample = now;
    g_fpsHistory[g_fpsHistoryHead] = ImGui::GetIO().Framerate;
    g_fpsHistoryHead = (g_fpsHistoryHead + 1) % kFpsHistorySize;
    if (g_fpsHistoryCount < kFpsHistorySize) g_fpsHistoryCount++;
}

void DrawOutlinedText(ImDrawList* draw_list, ImVec2 pos, ImU32 color, const char* text, float fontSize, ImU32 outline) {
    draw_list->AddText(nullptr, fontSize, ImVec2(pos.x - 1, pos.y - 1), outline, text);
    draw_list->AddText(nullptr, fontSize, ImVec2(pos.x + 1, pos.y + 1), outline, text);
    draw_list->AddText(nullptr, fontSize, ImVec2(pos.x - 1, pos.y + 1), outline, text);
    draw_list->AddText(nullptr, fontSize, ImVec2(pos.x + 1, pos.y - 1), outline, text);
    draw_list->AddText(nullptr, fontSize, pos, color, text);
}

static float HudTextWidth(const char* text, float fontSize) {
    return ImGui::CalcTextSize(text).x * (fontSize / ImGui::GetFontSize());
}

// ---------------------------------------------------------------------------
// Elementos del HUD. Cada uno guarda su posicion en la config y registra su
// rectangulo en pantalla cada frame para que el editor pueda arrastrarlo.
// ---------------------------------------------------------------------------
enum HudElement {
    HUD_WATERMARK, HUD_COORDS, HUD_NEAR, HUD_FPS, HUD_ARRAYLIST,
    HUD_TARGET, HUD_ITEMS, HUD_INFO, HUD_SESSION, HUD_TEXT, HUD_IMAGE,
    HUD_COUNT
};

// Elementos de visuals_gatyo.h (TargetHUD, items, info, sesion, texto, imagen).
void RenderVisualHud(ImDrawList* draw_list, bool preview);

struct HudRect {
    ImVec2 min;
    ImVec2 max;
    bool visible;
};
static HudRect g_hudRects[HUD_COUNT];

static void HudRegister(int element, ImVec2 min, ImVec2 max) {
    g_hudRects[element].min = min;
    g_hudRects[element].max = max;
    g_hudRects[element].visible = true;
}

// Posicion de anclaje de cada elemento. Coordenadas y jugadores cerca usan los
// desplazamientos historicos respecto del centro de la pantalla; la lista de
// modulos se ancla por su borde derecho.
ImVec2 HudGetPos(int element) {
    float s = scaleGlobal;
    switch (element) {
        case HUD_WATERMARK:
            // por defecto debajo de los corazones del juego
            return ImVec2(hudWatermarkX < 0 ? 16.0f * s : hudWatermarkX, hudWatermarkY < 0 ? 72.0f * s : hudWatermarkY);
        case HUD_COORDS:
            return ImVec2(screenWidth * 0.5f + offsetTextPosX, screenHeight * 0.5f + offsetTextPosY);
        case HUD_NEAR:
            return ImVec2(screenWidth * 0.5f + offsetTextPlayerNearPosX, screenHeight * 0.5f + offsetTextPlayerNearPosY);
        case HUD_FPS:
            return ImVec2(hudFpsGraphX < 0 ? 16.0f * s : hudFpsGraphX, hudFpsGraphY < 0 ? screenHeight * 0.45f : hudFpsGraphY);
        case HUD_ARRAYLIST:
            return ImVec2(hudArrayListX < 0 ? screenWidth - 16.0f * s : hudArrayListX, hudArrayListY < 0 ? 16.0f * s : hudArrayListY);
        case HUD_TARGET:
            // debajo de la mira
            return ImVec2(hudTargetX < 0 ? screenWidth * 0.5f - 160.0f * s : hudTargetX, hudTargetY < 0 ? screenHeight * 0.5f + 70.0f * s : hudTargetY);
        case HUD_ITEMS:
            return ImVec2(hudItemsX < 0 ? 16.0f * s : hudItemsX, hudItemsY < 0 ? screenHeight * 0.30f : hudItemsY);
        case HUD_INFO:
            return ImVec2(hudInfoX < 0 ? 16.0f * s : hudInfoX, hudInfoY < 0 ? screenHeight * 0.66f : hudInfoY);
        case HUD_SESSION:
            return ImVec2(hudSessionX < 0 ? screenWidth * 0.78f : hudSessionX, hudSessionY < 0 ? screenHeight * 0.42f : hudSessionY);
        case HUD_TEXT:
            return ImVec2(hudTextX < 0 ? screenWidth * 0.42f : hudTextX, hudTextY < 0 ? 16.0f * s : hudTextY);
        case HUD_IMAGE:
            return ImVec2(hudImageX < 0 ? screenWidth * 0.40f : hudImageX, hudImageY < 0 ? screenHeight * 0.12f : hudImageY);
    }
    return ImVec2(0, 0);
}

void HudSetPos(int element, ImVec2 pos) {
    switch (element) {
        case HUD_WATERMARK: hudWatermarkX = pos.x; hudWatermarkY = pos.y; break;
        case HUD_COORDS: offsetTextPosX = pos.x - screenWidth * 0.5f; offsetTextPosY = pos.y - screenHeight * 0.5f; break;
        case HUD_NEAR: offsetTextPlayerNearPosX = pos.x - screenWidth * 0.5f; offsetTextPlayerNearPosY = pos.y - screenHeight * 0.5f; break;
        case HUD_FPS: hudFpsGraphX = pos.x; hudFpsGraphY = pos.y; break;
        case HUD_ARRAYLIST: hudArrayListX = pos.x; hudArrayListY = pos.y; break;
        case HUD_TARGET: hudTargetX = pos.x; hudTargetY = pos.y; break;
        case HUD_ITEMS: hudItemsX = pos.x; hudItemsY = pos.y; break;
        case HUD_INFO: hudInfoX = pos.x; hudInfoY = pos.y; break;
        case HUD_SESSION: hudSessionX = pos.x; hudSessionY = pos.y; break;
        case HUD_TEXT: hudTextX = pos.x; hudTextY = pos.y; break;
        case HUD_IMAGE: hudImageX = pos.x; hudImageY = pos.y; break;
    }
}

// Mueve un elemento sin dejar que salga de la pantalla.
void HudMove(int element, ImVec2 delta) {
    HudRect& r = g_hudRects[element];
    ImVec2 size(r.max.x - r.min.x, r.max.y - r.min.y);
    float dx = ImClamp(delta.x, -r.min.x, screenWidth - r.max.x);
    float dy = ImClamp(delta.y, -r.min.y, screenHeight - r.max.y);
    if (size.x <= 0 || size.y <= 0) { dx = delta.x; dy = delta.y; }
    ImVec2 pos = HudGetPos(element);
    HudSetPos(element, ImVec2(pos.x + dx, pos.y + dy));
}

void HudResetPositions() {
    hudWatermarkX = hudWatermarkY = -1;
    hudFpsGraphX = hudFpsGraphY = -1;
    hudArrayListX = hudArrayListY = -1;
    hudTargetX = hudTargetY = hudItemsX = hudItemsY = hudInfoX = hudInfoY = -1;
    hudSessionX = hudSessionY = hudTextX = hudTextY = hudImageX = hudImageY = -1;
    offsetTextPosX = offsetTextPosY = 0;
    offsetTextPlayerNearPosX = offsetTextPlayerNearPosY = 0;
}

static void FormatCoords(char* out, size_t size, float x, float y, float z) {
    if (hudCoordsDecimals) snprintf(out, size, "%.2f, %.2f, %.2f", x, y, z);
    else snprintf(out, size, "%.0f, %.0f, %.0f", x, y, z);
}

static void FormatVersion(char* out, size_t size) {
    snprintf(out, size, "v%s · b%d", GATYO_VERSION, GATYO_BUILD);
}

// ---------------------------------------------------------------------------
// Watermark: compacto (una fila), extendido (caja con filas) o solo texto.
// ---------------------------------------------------------------------------
void RenderWatermark(ImDrawList* draw_list) {
    UpdateTpsSample();
    UpdateFpsHistory();
    if (!watermark) return;

    GatyoPalette palette = GatyoGetPalette();
    float s = scaleGlobal;
    ImVec2 origin = HudGetPos(HUD_WATERMARK);
    ImU32 textColor = GatyoU32(palette.text);
    ImU32 mutedColor = GatyoU32(palette.muted);
    ImU32 shadow = GatyoU32(GatyoAlpha(GatyoState::Shadow, 0.6f));

    char fps[32], tps[32], xyz[96], version[48];
    snprintf(fps, sizeof(fps), "%d", (int)(ImGui::GetIO().Framerate + 0.5f));
    snprintf(tps, sizeof(tps), "%.1f", g_tpsValue);
    FormatCoords(xyz, sizeof(xyz), CameraPos.x, CameraPos.y, CameraPos.z);
    FormatVersion(version, sizeof(version));

    struct Stat { const char* label; const char* value; };
    std::vector<Stat> stats;
    if (watermarkFps) stats.push_back({"fps", fps});
    if (watermarkTps) stats.push_back({"tps", tps});
    if (watermarkCoords) stats.push_back({"xyz", xyz});

    if (watermarkStyle == 0) {
        // compacto: "gatyo · 60 fps · 20.0 tps · ..." en una barra
        float fontSize = 22.0f * s;
        float brandSize = 24.0f * s;
        float pad = 10.0f * s;
        float gap = 8.0f * s;
        float height = brandSize + pad * 1.4f;

        float width = pad * 2.0f + HudTextWidth("Shark", brandSize);
        std::vector<std::string> parts;
        for (const Stat& st : stats) parts.push_back(std::string(st.value) + " " + st.label);
        if (watermarkVersion) parts.push_back(version);
        for (const std::string& part : parts) width += gap * 2.0f + HudTextWidth("·", fontSize) + HudTextWidth(part.c_str(), fontSize);

        ImVec2 max(origin.x + width, origin.y + height);
        GatyoGlassPanel(draw_list, origin, max);
        float x = origin.x + pad;
        float baseY = origin.y + (height - brandSize) * 0.5f;
        GatyoFlowText(draw_list, ImVec2(x, baseY), "Shark", brandSize);
        x += HudTextWidth("Shark", brandSize);
        float textY = origin.y + (height - fontSize) * 0.5f;
        for (const std::string& part : parts) {
            x += gap;
            draw_list->AddText(nullptr, fontSize, ImVec2(x, textY), mutedColor, "·");
            x += HudTextWidth("·", fontSize) + gap;
            draw_list->AddText(nullptr, fontSize, ImVec2(x, textY), textColor, part.c_str());
            x += HudTextWidth(part.c_str(), fontSize);
        }
        HudRegister(HUD_WATERMARK, origin, max);
        return;
    }

    if (watermarkStyle == 2) {
        // solo texto: marca grande con sombra y datos debajo, sin caja
        float brandSize = 36.0f * s;
        float fontSize = 20.0f * s;
        float line = 24.0f * s;
        GatyoFlowText(draw_list, origin, "Shark", brandSize);
        float width = HudTextWidth("Shark", brandSize);
        float y = origin.y + brandSize + 2.0f * s;
        if (watermarkVersion) {
            DrawOutlinedText(draw_list, ImVec2(origin.x, y), mutedColor, version, fontSize, shadow);
            width = ImMax(width, HudTextWidth(version, fontSize));
            y += line;
        }
        for (const Stat& st : stats) {
            std::string row = std::string(st.label) + "  " + st.value;
            DrawOutlinedText(draw_list, ImVec2(origin.x, y), textColor, row.c_str(), fontSize, shadow);
            width = ImMax(width, HudTextWidth(row.c_str(), fontSize));
            y += line;
        }
        HudRegister(HUD_WATERMARK, origin, ImVec2(origin.x + width, y));
        return;
    }

    // extendido: caja con marca, version y una fila por dato
    float pad = 12.0f * s;
    float brandSize = 30.0f * s;
    float fontSize = 21.0f * s;
    float line = 26.0f * s;
    float labelWidth = HudTextWidth("xyz", fontSize) + 12.0f * s;

    float width = HudTextWidth("Shark", brandSize);
    if (watermarkVersion) width += 14.0f * s + HudTextWidth(version, fontSize * 0.85f);
    for (const Stat& st : stats) width = ImMax(width, labelWidth + HudTextWidth(st.value, fontSize));
    float height = pad + brandSize + (stats.empty() ? 0.0f : 6.0f * s + line * stats.size()) + pad * 0.6f;

    ImVec2 max(origin.x + width + pad * 2.0f, origin.y + height);
    GatyoGlassPanel(draw_list, origin, max);
    GatyoFlowText(draw_list, ImVec2(origin.x + pad, origin.y + pad * 0.7f), "Shark", brandSize);
    if (watermarkVersion) {
        float vSize = fontSize * 0.85f;
        float vx = max.x - pad - HudTextWidth(version, vSize);
        draw_list->AddText(nullptr, vSize, ImVec2(vx, origin.y + pad * 0.7f + (brandSize - vSize) * 0.6f), mutedColor, version);
    }
    float y = origin.y + pad * 0.7f + brandSize + 6.0f * s;
    for (const Stat& st : stats) {
        draw_list->AddText(nullptr, fontSize, ImVec2(origin.x + pad, y), mutedColor, st.label);
        draw_list->AddText(nullptr, fontSize, ImVec2(origin.x + pad + labelWidth, y), textColor, st.value);
        y += line;
    }
    HudRegister(HUD_WATERMARK, origin, max);
}

// Panel de texto movible (posicion y jugadores cerca).
static void HudTextPanel(ImDrawList* draw_list, int element, const std::vector<std::pair<std::string, ImVec4>>& rows) {
    float s = scaleGlobal;
    float pad = 8.0f * s;
    float fontSize = ImGui::GetFontSize();
    float line = fontSize + 4.0f * s;
    float width = 0.0f;
    for (auto& row : rows) width = ImMax(width, ImGui::CalcTextSize(row.first.c_str()).x);

    ImVec2 origin = HudGetPos(element);
    ImVec2 max(origin.x + width + pad * 2.0f, origin.y + line * rows.size() + pad * 1.5f);
    GatyoGlassPanel(draw_list, origin, max, 1.0f, false);
    float y = origin.y + pad;
    for (auto& row : rows) {
        draw_list->AddText(ImVec2(origin.x + pad, y), GatyoU32(row.second), row.first.c_str());
        y += line;
    }
    HudRegister(element, origin, max);
}

void RenderCoordsPanel(ImDrawList* draw_list) {
    char coords[96];
    FormatCoords(coords, sizeof(coords), playerPosX, playerPosY, playerPosZ);
    HudTextPanel(draw_list, HUD_COORDS, {{TF(S_HudPosition, coords), GatyoGetPalette().text}});
}

void RenderNearPanel(ImDrawList* draw_list) {
    GatyoPalette palette = GatyoGetPalette();
    std::vector<std::pair<std::string, ImVec4>> rows;
    if (g_world.nearCount == 0) rows.push_back({T(S_HudNoPlayers), GatyoState::Danger});
    else rows.push_back({TF(S_HudPlayersNear, g_world.nearCount), palette.text});
    if (g_world.friendCount > 0) rows.push_back({TF(S_HudFriendsNear, g_world.friendCount), GatyoState::Friend});
    HudTextPanel(draw_list, HUD_NEAR, rows);
}

// Grafico de linea de los FPS de los ultimos segundos.
void RenderFpsGraph(ImDrawList* draw_list) {
    GatyoPalette palette = GatyoGetPalette();
    float s = scaleGlobal;
    ImVec2 origin = HudGetPos(HUD_FPS);
    ImVec2 size(240.0f * s, 96.0f * s);
    ImVec2 max(origin.x + size.x, origin.y + size.y);
    float pad = 8.0f * s;
    float fontSize = 19.0f * s;

    int samples = ImClamp(hudFpsGraphSeconds, 5, 30) * 10;
    int count = ImMin(samples, g_fpsHistoryCount);
    float minFps = 9999.0f, maxFps = 0.0f;
    for (int i = 0; i < count; i++) {
        float v = g_fpsHistory[(g_fpsHistoryHead - 1 - i + kFpsHistorySize) % kFpsHistorySize];
        minFps = ImMin(minFps, v);
        maxFps = ImMax(maxFps, v);
    }
    if (count == 0) minFps = maxFps = ImGui::GetIO().Framerate;

    GatyoGlassPanel(draw_list, origin, max);
    char title[32], stats[64];
    snprintf(title, sizeof(title), "FPS %d", (int)(ImGui::GetIO().Framerate + 0.5f));
    snprintf(stats, sizeof(stats), T(S_HudFpsStats), (int)minFps, (int)maxFps);
    draw_list->AddText(nullptr, fontSize, ImVec2(origin.x + pad, origin.y + pad * 0.6f), GatyoU32(palette.text), title);
    draw_list->AddText(nullptr, fontSize * 0.85f, ImVec2(max.x - pad - HudTextWidth(stats, fontSize * 0.85f), origin.y + pad * 0.8f), GatyoU32(palette.muted), stats);

    ImVec2 plotMin(origin.x + pad, origin.y + fontSize + pad * 1.4f);
    ImVec2 plotMax(max.x - pad, max.y - pad);
    float top = ImMax(maxFps * 1.1f, 30.0f);
    draw_list->AddLine(ImVec2(plotMin.x, plotMax.y), plotMax, GatyoU32(GatyoAlpha(palette.border, 0.6f)));

    if (count >= 2) {
        std::vector<ImVec2> line;
        line.reserve(count);
        for (int i = count - 1; i >= 0; i--) {
            float v = g_fpsHistory[(g_fpsHistoryHead - 1 - i + kFpsHistorySize) % kFpsHistorySize];
            float x = plotMin.x + (plotMax.x - plotMin.x) * (1.0f - (float)i / (samples - 1));
            float y = plotMax.y - (plotMax.y - plotMin.y) * ImSaturate(v / top);
            line.push_back(ImVec2(x, y));
        }
        // relleno tenue bajo la curva
        ImU32 fill = GatyoU32(GatyoAlpha(palette.accent, 0.14f));
        for (size_t i = 1; i < line.size(); i++) {
            draw_list->AddQuadFilled(line[i - 1], line[i], ImVec2(line[i].x, plotMax.y), ImVec2(line[i - 1].x, plotMax.y), fill);
        }
        int start = draw_list->VtxBuffer.Size;
        draw_list->AddPolyline(line.data(), (int)line.size(), GatyoU32(ImVec4(1, 1, 1, 1)), 0, 2.0f * s);
        GatyoShadeVerts(draw_list, start, draw_list->VtxBuffer.Size, true);
    }
    HudRegister(HUD_FPS, origin, max);
}

// Lista de modulos activos, alineada a la derecha y ordenada por ancho.
void RenderArrayList(ImDrawList* draw_list, bool preview) {
    float s = scaleGlobal;
    float fontSize = 22.0f * s;
    float padX = 9.0f * s;
    float rowHeight = fontSize + 6.0f * s;
    float edge = 3.0f * s;

    std::vector<const char*> names;
    for (int i = 0; i < MOD_COUNT; i++) {
        const ModuleInfo& m = kModules[i];
        if (!SharkModuleVisible(i)) continue;
        if (!(m.flags & MF_LIST) || !*m.value) continue;
        if ((m.flags & MF_NOLAN) && isLANGame) continue;
        names.push_back(ModName(i));
    }
    if (names.empty()) {
        if (!preview) {
            g_hudRects[HUD_ARRAYLIST].visible = false;
            return;
        }
        names.push_back(T(S_HudEmptyList));
    }
    std::sort(names.begin(), names.end(), [&](const char* a, const char* b) {
        return HudTextWidth(a, fontSize) > HudTextWidth(b, fontSize);
    });

    GatyoPalette palette = GatyoGetPalette();
    ImVec2 anchor = HudGetPos(HUD_ARRAYLIST);
    float widest = HudTextWidth(names[0], fontSize) + padX * 2.0f + edge;
    float y = anchor.y;
    for (const char* name : names) {
        float w = HudTextWidth(name, fontSize) + padX * 2.0f;
        ImVec2 rowMin(anchor.x - w - edge, y);
        ImVec2 rowMax(anchor.x, y + rowHeight);
        draw_list->AddRectFilled(rowMin, rowMax, GatyoU32(GatyoAlpha(palette.bg, uiGlassOpacity * 0.8f)));
        int start = draw_list->VtxBuffer.Size;
        draw_list->AddRectFilled(ImVec2(anchor.x - edge, y), rowMax, GatyoU32(ImVec4(1, 1, 1, 1)));
        draw_list->AddText(nullptr, fontSize, ImVec2(rowMin.x + padX, y + (rowHeight - fontSize) * 0.5f), GatyoU32(ImVec4(1, 1, 1, 1)), name);
        GatyoShadeVerts(draw_list, start, draw_list->VtxBuffer.Size, true);
        y += rowHeight;
    }
    HudRegister(HUD_ARRAYLIST, ImVec2(anchor.x - widest, anchor.y), ImVec2(anchor.x, y));
}

// Dibuja todo el HUD fijo. `preview` fuerza los elementos que solo se ven en
// partida (para posicionarlos desde el editor).
void RenderHud(ImDrawList* draw_list, bool preview) {
    for (HudRect& r : g_hudRects) r.visible = false;
    RenderWatermark(draw_list);
    bool inGame = !inMenu;
    if (showPosition && (inGame || preview)) RenderCoordsPanel(draw_list);
    if (playerNear && (inGame || preview)) RenderNearPanel(draw_list);
    if (hudFpsGraph) RenderFpsGraph(draw_list);
    if (hudArrayList) RenderArrayList(draw_list, preview);
    RenderVisualHud(draw_list, preview);
}

// ---------------------------------------------------------------------------
// Damage indicators: numeros flotantes cuando la vida de un jugador cambia.
// Se guarda la ultima vida conocida por nickname; el popup vive dmgDuration s.
// ---------------------------------------------------------------------------
struct DamagePopup {
    ImVec2 position;
    int amount;
    bool heal;
    float life;
};

static std::vector<DamagePopup> g_damagePopups;
static std::map<std::string, int> g_lastHealth;
static std::map<std::string, float> g_lastSeen;

void UpdateDamageIndicators(ImDrawList* draw_list, vec3_t cameraPos, glm::vec2 axisFov, glm::mat4 viewMatrix) {
    if (!damageIndicators) {
        g_damagePopups.clear();
        g_lastHealth.clear();
        g_lastSeen.clear();
        return;
    }

    glm::vec2 displaySize = glm::vec2(screenWidth, screenHeight);
    glm::vec3 camPos = glm::vec3(cameraPos.x, cameraPos.y, cameraPos.z);
    float now = ImGui::GetTime();
    float fontSize = 26.0f * scaleGlobal * ImClamp(dmgSize, 0.5f, 2.5f);

    for (PlayerStruct& player : g_world.players) {
        g_lastSeen[player.nickname] = now;

        auto previous = g_lastHealth.find(player.nickname);
        if (previous == g_lastHealth.end()) {
            g_lastHealth[player.nickname] = player.health;
            continue;
        }
        if (previous->second == player.health) continue;

        int delta = previous->second - player.health;
        previous->second = player.health;
        if (delta == 0) continue;

        glm::vec2 screenPos;
        float correctedPosY = player.position.y - 1.62f + player.hitBox.y + 0.4f;
        if (!OWorldToScreen(camPos, glm::vec3(player.position.x, correctedPosY, player.position.z), screenPos, axisFov, displaySize, viewMatrix)) {
            continue;
        }

        DamagePopup popup;
        popup.position = ImVec2(screenPos.x, screenPos.y);
        popup.amount = delta > 0 ? delta : -delta;
        popup.heal = delta < 0;
        popup.life = 0.0f;
        g_damagePopups.push_back(popup);
    }

    // limpia jugadores que desaparecieron del mundo
    for (auto it = g_lastSeen.begin(); it != g_lastSeen.end();) {
        if (now - it->second > 3.0f) {
            g_lastHealth.erase(it->first);
            it = g_lastSeen.erase(it);
        } else {
            ++it;
        }
    }

    float deltaTime = ImGui::GetIO().DeltaTime;
    const float lifetime = ImClamp(dmgDuration, 0.3f, 4.0f);

    for (auto it = g_damagePopups.begin(); it != g_damagePopups.end();) {
        it->life += deltaTime;
        if (it->life >= lifetime) {
            it = g_damagePopups.erase(it);
            continue;
        }

        float progress = it->life / lifetime;
        float alpha = 1.0f - progress;
        float rise = 60.0f * scaleGlobal * progress;

        char text[16];
        snprintf(text, sizeof(text), it->heal ? "+%d" : "-%d", it->amount);

        ImVec2 pos(it->position.x, it->position.y - rise);
        pos.x -= HudTextWidth(text, fontSize) * 0.5f;

        ImVec4 color;
        if (it->heal) color = GatyoState::Healthy;
        else if (dmgColorMode == 1) color = GatyoVisualColor(pos);
        else if (dmgColorMode == 2) color = GatyoRgb(dmgColor);
        else color = GatyoState::Danger;
        color.w = alpha;
        ImU32 outline = GatyoU32(GatyoAlpha(GatyoState::Shadow, 0.9f * alpha));

        DrawOutlinedText(draw_list, pos, GatyoU32(color), text, fontSize, outline);
        ++it;
    }
}

#endif
