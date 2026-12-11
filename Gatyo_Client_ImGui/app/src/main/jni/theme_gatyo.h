#pragma once
// Identidad visual de Gatyo: paleta, temas, estilo de ImGui y colores
// compartidos (flow / RGB) para HUD y modulos visuales. Ningun otro archivo
// define colores de interfaz: todo pasa por GatyoGetPalette().

#include <cmath>

struct GatyoPalette {
	ImVec4 bg;
	ImVec4 panel;
	ImVec4 border;
	ImVec4 text;
	ImVec4 muted;
	ImVec4 accent;
	ImVec4 secondary;
	ImVec4 hover;
	ImVec4 off;
	bool light;
};

static inline ImVec4 GatyoRgb(int r, int g, int b, int a = 255) {
	return ImVec4(r / 255.0f, g / 255.0f, b / 255.0f, a / 255.0f);
}

static inline ImVec4 GatyoRgb(const float* c, float a = 1.0f) {
	return ImVec4(c[0], c[1], c[2], a);
}

static inline ImVec4 GatyoAlpha(ImVec4 c, float a) {
	c.w = a;
	return c;
}

static inline ImVec4 GatyoMix(const ImVec4& a, const ImVec4& b, float t) {
	return ImVec4(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t, a.w + (b.w - a.w) * t);
}

static inline ImU32 GatyoU32(const ImVec4& c) {
	return ImGui::ColorConvertFloat4ToU32(c);
}

// Colores fijos de estado (lista de jugadores, errores, vida en el ESP).
// Ninguno es blanco o negro puro.
namespace GatyoState {
	static const ImVec4 Danger   = GatyoRgb(244, 96, 128);
	static const ImVec4 Friend   = GatyoRgb(125, 211, 252);
	static const ImVec4 Bot      = GatyoRgb(252, 211, 77);
	static const ImVec4 Healthy  = GatyoRgb(110, 231, 160);
	static const ImVec4 Warning  = GatyoRgb(251, 191, 36);
	static const ImVec4 Shadow   = GatyoRgb(10, 6, 16);
}

struct GatyoAccentPreset {
	int r, g, b;
};

// Nombres en la tabla de idioma (S_AccentViolet .. S_AccentCoral), mismo orden.
static const GatyoAccentPreset kAccentPresets[] = {
	{168, 85, 247},   // violeta Gatyo
	{236, 72, 153},   // rosa
	{140, 110, 255},  // lavanda
	{34, 211, 238},   // cian
	{52, 211, 153},   // menta
	{251, 191, 36},   // ambar
	{251, 113, 133},  // coral
};

GatyoPalette GatyoGetPalette() {
    // Shark: pure dark surfaces with a soft, low-glare blue accent.
    // Keep one palette across every menu, regardless of legacy saved theme.
    GatyoPalette p;
    p.bg        = GatyoRgb(5, 8, 13);
    p.panel     = GatyoRgb(12, 19, 27);
    p.border    = GatyoRgb(37, 61, 78);
    p.text      = GatyoRgb(196, 222, 238);
    p.muted     = GatyoRgb(132, 166, 185);
    p.accent    = GatyoRgb(125, 195, 226);
    p.secondary = GatyoRgb(158, 211, 235);
    p.hover     = GatyoAlpha(p.accent, 0.48f);
    p.off       = GatyoRgb(27, 43, 55);
    p.light     = false;
    return p;
}

// ---------------------------------------------------------------------------
// Tiempo de animacion. Con las animaciones apagadas se congela, asi el flow,
// los puntos del fondo y las transiciones quedan quietos.
// ---------------------------------------------------------------------------
float GatyoAnimTime() {
	static float accumulated = 0.0f;
	static int lastFrame = -1;
	int frame = ImGui::GetFrameCount();
	if (frame != lastFrame) {
		lastFrame = frame;
		if (uiAnimations) accumulated += ImGui::GetIO().DeltaTime * uiAnimSpeed;
	}
	return accumulated;
}

// Progreso 0..1 de una transicion que empezo en `start` (tiempo de ImGui).
float GatyoTransition(double start, float duration = 0.22f) {
	if (!uiAnimations) return 1.0f;
	float t = (float)(ImGui::GetTime() - start) / (duration / ImMax(uiAnimSpeed, 0.05f));
	t = ImSaturate(t);
	return 1.0f - (1.0f - t) * (1.0f - t);
}

// ---------------------------------------------------------------------------
// Paleta compartida: flow (A -> B -> A desplazandose) o RGB. La usan el
// watermark, la lista de modulos, el ESP, los tracers y los numeros de dano.
// ---------------------------------------------------------------------------
static float GatyoFlowLength() {
	return 260.0f * ImMax(scaleGlobal, 0.25f);
}

ImVec4 GatyoFlowAt(float x, float y, float alpha = 1.0f) {
    float phase = (x + y * 0.35f) / GatyoFlowLength() + GatyoAnimTime() * flowSpeed * 0.35f;
    float t = fmodf(phase, 2.0f);
    if (t < 0.0f) t += 2.0f;
    if (t > 1.0f) t = 2.0f - t;
    t = t * t * (3.0f - 2.0f * t);
    GatyoPalette p = GatyoGetPalette();
    return GatyoAlpha(GatyoMix(p.accent, p.secondary, t * 0.35f), alpha);
}

ImVec4 GatyoRainbowAt(float x, float y, float alpha = 1.0f) {
	float hue = fmodf(GatyoAnimTime() * 0.12f * flowSpeed + (x + y * 0.35f) / (GatyoFlowLength() * 4.0f), 1.0f);
	if (hue < 0.0f) hue += 1.0f;
	ImVec4 c(0, 0, 0, alpha);
	ImGui::ColorConvertHSVtoRGB(hue, 0.62f, 1.0f, c.x, c.y, c.z);
	return c;
}

// Color de la paleta compartida en un punto de la pantalla.
ImVec4 GatyoVisualColor(ImVec2 pos, float alpha = 1.0f) {
	switch (visualColorMode) {
		case 1: return GatyoFlowAt(pos.x, pos.y, alpha);
		case 2: return GatyoRainbowAt(pos.x, pos.y, alpha);
		default: return GatyoAlpha(GatyoRgb(uiAccent), alpha);
	}
}

// Recolorea los vertices [start, end) segun su posicion, conservando el alpha
// de cada vertice. Sirve para texto y rectangulos con degradado vivo.
void GatyoShadeVerts(ImDrawList* draw_list, int start, int end, bool usePalette) {
	ImDrawVert* verts = draw_list->VtxBuffer.Data;
	for (int i = start; i < end; i++) {
		ImDrawVert& v = verts[i];
		float alpha = ((v.col >> IM_COL32_A_SHIFT) & 0xFF) / 255.0f;
		ImVec4 c = usePalette ? GatyoVisualColor(v.pos, alpha) : GatyoFlowAt(v.pos.x, v.pos.y, alpha);
		v.col = GatyoU32(c);
	}
}

// Texto con el degradado de marca (siempre flow, independiente del modo de la
// paleta de modulos). `shadow` dibuja una sombra suave debajo.
void GatyoFlowText(ImDrawList* draw_list, ImVec2 pos, const char* text, float fontSize, float alpha = 1.0f, bool shadow = true) {
	if (shadow) {
		ImVec4 s = GatyoAlpha(GatyoState::Shadow, 0.55f * alpha);
		draw_list->AddText(nullptr, fontSize, ImVec2(pos.x + 1.5f, pos.y + 1.5f), GatyoU32(s), text);
	}
	int start = draw_list->VtxBuffer.Size;
	draw_list->AddText(nullptr, fontSize, pos, GatyoU32(ImVec4(1, 1, 1, alpha)), text);
	GatyoShadeVerts(draw_list, start, draw_list->VtxBuffer.Size, false);
}

// Animated RGB text used by the Shark credit label.
void SharkRainbowText(ImDrawList* draw_list, ImVec2 pos, const char* text, float fontSize, float alpha = 1.0f, bool shadow = true) {
    if (shadow) {
        ImVec4 sh = GatyoAlpha(GatyoState::Shadow, 0.62f * alpha);
        draw_list->AddText(nullptr, fontSize, ImVec2(pos.x + 1.4f, pos.y + 1.4f), GatyoU32(sh), text);
    }
    int start = draw_list->VtxBuffer.Size;
    draw_list->AddText(nullptr, fontSize, pos, GatyoU32(ImVec4(1, 1, 1, alpha)), text);
    ImDrawVert* verts = draw_list->VtxBuffer.Data;
    for (int i = start; i < draw_list->VtxBuffer.Size; ++i) {
        ImDrawVert& v = verts[i];
        float a = ((v.col >> IM_COL32_A_SHIFT) & 0xFF) / 255.0f;
        float hue = fmodf((float)ImGui::GetTime() * 0.16f + v.pos.x / 900.0f, 1.0f);
        ImVec4 rgb(0, 0, 0, a);
        ImGui::ColorConvertHSVtoRGB(hue, 0.58f, 1.0f, rgb.x, rgb.y, rgb.z);
        v.col = GatyoU32(rgb);
    }
}

// Linea con degradado entre dos colores: ImGui solo pinta lineas de un color,
// asi que se parte en tramos.
void GatyoGradientLine(ImDrawList* draw_list, ImVec2 a, ImVec2 b, ImVec4 colA, ImVec4 colB, float thickness, int segments = 12) {
	for (int i = 0; i < segments; i++) {
		float t0 = (float)i / segments;
		float t1 = (float)(i + 1) / segments;
		ImVec2 p0(a.x + (b.x - a.x) * t0, a.y + (b.y - a.y) * t0);
		ImVec2 p1(a.x + (b.x - a.x) * t1, a.y + (b.y - a.y) * t1);
		draw_list->AddLine(p0, p1, GatyoU32(GatyoMix(colA, colB, (t0 + t1) * 0.5f)), thickness);
	}
}

// Panel de vidrio rectangular: fondo translucido, borde y filo de acento.
void GatyoGlassPanel(ImDrawList* draw_list, ImVec2 min, ImVec2 max, float alpha = 1.0f, bool accentEdge = true) {
	GatyoPalette p = GatyoGetPalette();
	draw_list->AddRectFilled(min, max, GatyoU32(GatyoAlpha(p.bg, uiGlassOpacity * 0.85f * alpha)));
	draw_list->AddRect(min, max, GatyoU32(GatyoAlpha(p.border, 0.75f * alpha)), 0.0f, 0, 1.0f);
	if (accentEdge) {
		int start = draw_list->VtxBuffer.Size;
		draw_list->AddRectFilled(min, ImVec2(max.x, min.y + 2.0f * ImMax(scaleGlobal, 0.5f)), GatyoU32(ImVec4(1, 1, 1, alpha)));
		GatyoShadeVerts(draw_list, start, draw_list->VtxBuffer.Size, false);
	}
}

// ---------------------------------------------------------------------------
// Estilo de ImGui. El tamano base se fija una vez (escala de pantalla) y la
// escala del menu se aplica encima cuando cambia.
// ---------------------------------------------------------------------------
static ImGuiStyle g_baseStyle;
static bool g_baseStyleReady = false;
static float g_appliedScale = -1.0f;

void GatyoInitStyle() {
	ImGuiStyle& style = ImGui::GetStyle();
	style.WindowPadding    = ImVec2(8.0f, 8.0f);
	style.FramePadding     = ImVec2(5.0f, 2.0f);
	style.CellPadding      = ImVec2(6.0f, 6.0f);
	style.ItemSpacing      = ImVec2(6.0f, 6.0f);
	style.ItemInnerSpacing = ImVec2(6.0f, 6.0f);
	style.IndentSpacing    = 25.0f;
	style.ScrollbarSize    = 10.0f;
	style.GrabMinSize      = 10.0f;
	style.TabBarBorderSize = 0.0f;
	style.WindowTitleAlign = ImVec2(0.5f, 0.5f);
	style.ButtonTextAlign  = ImVec2(0.5f, 0.5f);
	style.WindowRounding = style.ChildRounding = style.FrameRounding = 0.0f;
	style.PopupRounding = style.ScrollbarRounding = style.GrabRounding = style.TabRounding = 0.0f;
	style.HoverDelayShort = 0.35f;
}

// Llamar despues de escalar el estilo a la pantalla (resize).
void GatyoCaptureBaseStyle() {
	g_baseStyle = ImGui::GetStyle();
	g_baseStyleReady = true;
	g_appliedScale = -1.0f;
}

void GatyoApplyTheme() {
	ImGuiStyle& style = ImGui::GetStyle();
	ImGuiIO& io = ImGui::GetIO();

	if (g_baseStyleReady && uiScale != g_appliedScale) {
		style = g_baseStyle;
		style.ScaleAllSizes(uiScale);
		float border = ImMax(1.0f, scaleGlobal * 1.5f);
		style.WindowBorderSize = style.ChildBorderSize = style.PopupBorderSize = border;
		style.FrameBorderSize = ImMax(1.0f, scaleGlobal);
		style.TabBorderSize = 0.0f;
		io.FontGlobalScale = scaleGlobal * uiScale;
		g_appliedScale = uiScale;
	}

	GatyoPalette p = GatyoGetPalette();
	float glass = 1.0f;
	ImVec4* c = style.Colors;

	c[ImGuiCol_Text]                  = p.text;
	c[ImGuiCol_TextDisabled]          = GatyoAlpha(p.muted, 0.7f);
	c[ImGuiCol_WindowBg]              = GatyoAlpha(p.bg, glass);
	c[ImGuiCol_ChildBg]               = GatyoAlpha(p.panel, glass * 0.25f);
	c[ImGuiCol_PopupBg]               = GatyoAlpha(p.panel, 0.97f);
	c[ImGuiCol_Border]                = GatyoAlpha(p.border, 0.95f);
	c[ImGuiCol_BorderShadow]          = ImVec4(0, 0, 0, 0);
	ImVec4 frame = GatyoMix(p.panel, p.border, p.light ? 0.15f : 0.22f);
	c[ImGuiCol_FrameBg]               = GatyoAlpha(frame, 0.95f);
	c[ImGuiCol_FrameBgHovered]        = p.hover;
	c[ImGuiCol_FrameBgActive]         = GatyoAlpha(p.accent, 0.55f);
	c[ImGuiCol_TitleBg]               = GatyoAlpha(p.bg, ImMin(1.0f, glass + 0.1f));
	c[ImGuiCol_TitleBgActive]         = GatyoAlpha(p.panel, ImMin(1.0f, glass + 0.1f));
	c[ImGuiCol_TitleBgCollapsed]      = GatyoAlpha(p.bg, glass * 0.6f);
	c[ImGuiCol_MenuBarBg]             = GatyoAlpha(p.panel, glass);
	c[ImGuiCol_ScrollbarBg]           = GatyoAlpha(p.bg, 0.25f);
	c[ImGuiCol_ScrollbarGrab]         = GatyoAlpha(p.off, 0.9f);
	c[ImGuiCol_ScrollbarGrabHovered]  = p.hover;
	c[ImGuiCol_ScrollbarGrabActive]   = p.accent;
	c[ImGuiCol_CheckMark]             = p.accent;
	c[ImGuiCol_SliderGrab]            = p.accent;
	c[ImGuiCol_SliderGrabActive]      = p.secondary;
	c[ImGuiCol_Button]                = GatyoAlpha(frame, 0.95f);
	c[ImGuiCol_ButtonHovered]         = p.hover;
	c[ImGuiCol_ButtonActive]          = GatyoAlpha(p.accent, 0.85f);
	c[ImGuiCol_Header]                = GatyoAlpha(p.accent, 0.35f);
	c[ImGuiCol_HeaderHovered]         = p.hover;
	c[ImGuiCol_HeaderActive]          = GatyoAlpha(p.accent, 0.70f);
	c[ImGuiCol_Separator]             = GatyoAlpha(p.border, 0.9f);
	c[ImGuiCol_SeparatorHovered]      = p.hover;
	c[ImGuiCol_SeparatorActive]       = p.accent;
	c[ImGuiCol_ResizeGrip]            = GatyoAlpha(p.accent, 0.25f);
	c[ImGuiCol_ResizeGripHovered]     = p.hover;
	c[ImGuiCol_ResizeGripActive]      = p.accent;
	c[ImGuiCol_Tab]                   = GatyoAlpha(frame, 0.75f);
	c[ImGuiCol_TabHovered]            = p.hover;
	c[ImGuiCol_TabActive]             = GatyoAlpha(p.accent, 0.80f);
	c[ImGuiCol_TabUnfocused]          = GatyoAlpha(p.panel, 0.45f);
	c[ImGuiCol_TabUnfocusedActive]    = GatyoAlpha(p.accent, 0.55f);
	c[ImGuiCol_PlotLines]             = p.accent;
	c[ImGuiCol_PlotLinesHovered]      = p.secondary;
	c[ImGuiCol_PlotHistogram]         = p.accent;
	c[ImGuiCol_PlotHistogramHovered]  = p.secondary;
	c[ImGuiCol_TableHeaderBg]         = GatyoAlpha(p.panel, 0.9f);
	c[ImGuiCol_TableBorderStrong]     = GatyoAlpha(p.border, 0.9f);
	c[ImGuiCol_TableBorderLight]      = GatyoAlpha(p.border, 0.45f);
	c[ImGuiCol_TableRowBg]            = ImVec4(0, 0, 0, 0);
	c[ImGuiCol_TableRowBgAlt]         = GatyoAlpha(p.panel, 0.25f);
	c[ImGuiCol_TextSelectedBg]        = GatyoAlpha(p.accent, 0.35f);
	c[ImGuiCol_DragDropTarget]        = p.secondary;
	c[ImGuiCol_NavHighlight]          = p.accent;
	c[ImGuiCol_NavWindowingHighlight] = GatyoAlpha(p.accent, 0.7f);
	c[ImGuiCol_NavWindowingDimBg]     = GatyoAlpha(p.bg, 0.4f);
	c[ImGuiCol_ModalWindowDimBg]      = GatyoAlpha(p.bg, 0.55f);
}
