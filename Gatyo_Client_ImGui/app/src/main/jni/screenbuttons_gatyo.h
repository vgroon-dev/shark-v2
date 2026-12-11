#pragma once
// Botones en pantalla: atajos flotantes que activan o desactivan un modulo,
// como un keybind tactil, o que mandan un comando rapido. Se ven en el HUD del juego (no en el chat ni en el
// inventario), se mueven arrastrandolos y se guardan en la config.
//
// Cada boton necesita su propia zona tactil en Java (el resto de la pantalla
// sigue siendo del juego): getExtraRects() le pasa los rectangulos de este
// frame y Platform1 mantiene una vista tactil por boton.

static std::mutex g_extraRectsMutex;
static std::string g_extraRects;  // "x|y|w|h;x|y|w|h;..."
static bool g_screenButtonDragged = false;

// Acciones que no son modulos: funcionan mientras se mantiene el boton.
enum ScreenAction { ACTION_NONE = -1, ACTION_FLY_UP, ACTION_FLY_DOWN, ACTION_COUNT };
static const char* const kScreenActionKeys[ACTION_COUNT] = {"!fly_up", "!fly_down"};
static const StrId kScreenActionNames[ACTION_COUNT] = {S_ActionFlyUp, S_ActionFlyDown};

static int ScreenButtonAction(const std::string& key) {
	for (int i = 0; i < ACTION_COUNT; i++) {
		if (key == kScreenActionKeys[i]) return i;
	}
	return ACTION_NONE;
}

// Comando rapido: la clave es "!cmd " y el texto, que se manda al tocarlo.
static const std::string kScreenCommandPrefix = "!cmd ";

static bool ScreenButtonCommand(const std::string& key, std::string* text) {
	if (key.compare(0, kScreenCommandPrefix.size(), kScreenCommandPrefix) != 0) return false;
	*text = key.substr(kScreenCommandPrefix.size());
	return true;
}

static int ScreenButtonModule(const std::string& key) {
	for (int i = 0; i < MOD_COUNT; i++) {
        if (!SharkModuleVisible(i)) continue;
		if (key == kModules[i].key) return i;
	}
	return -1;
}

static void ScreenButtonToggle(int mod) {
	if (ModuleBlocked(mod)) {
		errorFunctionSound = true;
		Notify(T(S_NotifyAntiCheat), NOTIFY_ERROR);
		return;
	}
	ToggleModuleFromShortcut(mod);
	if (*kModules[mod].value) {
		onFunctionSound = true;
		Notify(TF(S_NotifyModuleOn, ModName(mod)), NOTIFY_ON);
	} else {
		offFunctionSound = true;
		Notify(TF(S_NotifyModuleOff, ModName(mod)), NOTIFY_OFF);
	}
}

void AddScreenButton(const char* key) {
	ScreenButton button;
	button.module = key;
	// los nuevos aparecen a la derecha, uno debajo del otro
	float step = 64.0f * scaleGlobal * screenButtonScale;
	button.x = screenWidth * 0.72f;
	button.y = screenHeight * 0.22f + step * (float)(screenButtons.size() % 8);
	screenButtons.push_back(button);
}

static void PublishExtraRects(const std::vector<ImRect>& rects) {
	std::string out;
	char buffer[64];
	for (const ImRect& r : rects) {
		snprintf(buffer, sizeof(buffer), "%s%d|%d|%d|%d", out.empty() ? "" : ";", (int)r.Min.x, (int)r.Min.y, (int)r.GetWidth(), (int)r.GetHeight());
		out += buffer;
	}
	std::lock_guard<std::mutex> lock(g_extraRectsMutex);
	g_extraRects = out;
}

// Una vez por frame, despues del menu.
void DrawScreenButtons() {
	std::vector<ImRect> rects;
	bool holdUp = false, holdDown = false;
	if (panic || !inHudScreen || g_hudEditor || screenButtons.empty()) {
		g_flyHoldUp = g_flyHoldDown = false;
		PublishExtraRects(rects);
		return;
	}
	if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) g_screenButtonDragged = false;

	GatyoPalette p = GatyoGetPalette();
	ImGuiIO& io = ImGui::GetIO();
	float height = 52.0f * scaleGlobal * screenButtonScale;
	float fontSize = ImGui::GetFontSize() * 0.82f * screenButtonScale;
	float pad = 12.0f * scaleGlobal * screenButtonScale;
	float alpha = ImClamp(screenButtonOpacity, 0.2f, 1.0f);

	for (size_t i = 0; i < screenButtons.size(); i++) {
		ScreenButton& button = screenButtons[i];
		int mod = ScreenButtonModule(button.module);
		int action = ScreenButtonAction(button.module);
		std::string command;
		bool isCommand = ScreenButtonCommand(button.module, &command);
		if (mod < 0 && action == ACTION_NONE && !isCommand) continue;
		const char* label = mod >= 0 ? ModName(mod) : isCommand ? command.c_str() : T(kScreenActionNames[action]);
		float textWidth = ImGui::GetFont()->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, label).x;
		float width = ImClamp(textWidth + pad * 2.0f, height * 1.2f, height * 4.5f);
		button.x = ImClamp(button.x, 0.0f, screenWidth - width);
		button.y = ImClamp(button.y, 0.0f, screenHeight - height);
		ImVec2 pos(button.x, button.y), max(pos.x + width, pos.y + height);

		char name[32];
		snprintf(name, sizeof(name), "##screenbtn_%d", (int)i);
		ImGui::SetNextWindowPos(pos, ImGuiCond_Always);
		ImGui::SetNextWindowSize(ImVec2(width, height), ImGuiCond_Always);
		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
		ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBackground |
		                         ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav |
		                         ImGuiWindowFlags_NoScrollWithMouse;
		if (ImGui::Begin(name, NULL, flags)) {
			ImDrawList* dl = ImGui::GetWindowDrawList();
			ImGui::SetCursorScreenPos(pos);
			ImGui::InvisibleButton("##hit", ImVec2(width, height));
			bool held = ImGui::IsItemActive();
			if (held && !ImGui::IsMouseClicked(ImGuiMouseButton_Left) && !screenButtonsLocked) {
				// las acciones se mantienen con el pulgar, que se corre un poco: umbral mas grande
				float threshold = (action != ACTION_NONE ? 48.0f : 14.0f) * scaleGlobal;
				if (ImGui::IsMouseDragging(ImGuiMouseButton_Left, threshold)) g_screenButtonDragged = true;
				if (g_screenButtonDragged) {
					button.x += io.MouseDelta.x;
					button.y += io.MouseDelta.y;
				}
			}
			bool on;
			if (mod >= 0 || isCommand) {
				if (ImGui::IsItemDeactivated() && !g_screenButtonDragged && ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenBlockedByActiveItem)) {
					if (isCommand) SendQuickCommand(command);
					else ScreenButtonToggle(mod);
				}
				// un comando no queda encendido: se ilumina mientras se toca
				on = isCommand ? held && !g_screenButtonDragged : *kModules[mod].value;
			} else {
				// accion: activa mientras se mantiene, aunque el dedo se corra del boton
				on = held && !g_screenButtonDragged;
				if (on && action == ACTION_FLY_UP) holdUp = true;
				if (on && action == ACTION_FLY_DOWN) holdDown = true;
			}
			dl->AddRectFilled(pos, max, GatyoU32(GatyoAlpha(p.bg, alpha * 0.85f)));
			if (on) dl->AddRectFilled(pos, max, GatyoU32(GatyoAlpha(p.accent, alpha * 0.55f)));
			if (held) dl->AddRectFilled(pos, max, GatyoU32(GatyoAlpha(p.hover, 0.35f)));
			float border = ImMax(1.5f, 2.0f * scaleGlobal * screenButtonScale);
			if (on) {
				int start = dl->VtxBuffer.Size;
				dl->AddRect(pos, max, GatyoU32(ImVec4(1, 1, 1, alpha)), 0.0f, 0, border);
				GatyoShadeVerts(dl, start, dl->VtxBuffer.Size, false);
			} else {
				dl->AddRect(pos, max, GatyoU32(GatyoAlpha(p.border, alpha)), 0.0f, 0, border);
			}
			ImVec4 textColor = on ? p.text : p.muted;
			textColor.w *= ImMax(alpha, 0.6f);
			float textX = pos.x + ImMax(pad, (width - textWidth) * 0.5f);
			float textY = pos.y + (height - fontSize) * 0.5f;
			dl->PushClipRect(ImVec2(pos.x + pad * 0.5f, pos.y), ImVec2(max.x - pad * 0.5f, max.y), true);
			dl->AddText(NULL, fontSize, ImVec2(textX, textY), GatyoU32(textColor), label);
			dl->PopClipRect();
		}
		ImGui::End();
		ImGui::PopStyleVar();
		rects.push_back(ImRect(pos, max));
	}
	g_flyHoldUp = holdUp;
	g_flyHoldDown = holdDown;
	PublishExtraRects(rects);
}

// Seccion de la pagina Keybinds para agregar y quitar botones.
void DrawScreenButtonsSettings(float width) {
	SectionTitle(S_SectionScreenButtons);
	MutedText(T(S_TipScreenButtons));
	static int picked = -1;
	static std::string pickedCommand;
	ImGui::PushItemWidth(width);
	// picked: 0..MOD_COUNT-1 modulos, MOD_COUNT + accion para las acciones y
	// kPickedCommand para el comando rapido de pickedCommand
	const int kPickedCommand = MOD_COUNT + ACTION_COUNT;
	const char* preview = picked < 0 ? T(S_ScreenButtonPick) : picked < MOD_COUNT ? ModName(picked) :
	                      picked == kPickedCommand ? pickedCommand.c_str() : T(kScreenActionNames[picked - MOD_COUNT]);
	if (ImGui::BeginCombo(TL(S_ScreenButtonModule), preview)) {
		ImGui::PushStyleColor(ImGuiCol_Text, GatyoGetPalette().accent);
		ImGui::TextUnformatted(T(S_ScreenButtonActions));
		ImGui::PopStyleColor();
		for (int a = 0; a < ACTION_COUNT; a++) {
			ImGui::PushID(1000 + a);
			if (ImGui::Selectable(T(kScreenActionNames[a]), picked == MOD_COUNT + a)) picked = MOD_COUNT + a;
			ImGui::PopID();
		}
		bool commandHeader = false;
		for (size_t c = 0; c < quickCommands.size(); c++) {
			if (quickCommands[c].empty()) continue;
			if (!commandHeader) {
				ImGui::PushStyleColor(ImGuiCol_Text, GatyoGetPalette().accent);
				ImGui::TextUnformatted(T(S_ScreenButtonCommands));
				ImGui::PopStyleColor();
				commandHeader = true;
			}
			ImGui::PushID(2000 + (int)c);
			if (ImGui::Selectable(quickCommands[c].c_str(), picked == kPickedCommand && pickedCommand == quickCommands[c])) {
				picked = kPickedCommand;
				pickedCommand = quickCommands[c];
			}
			ImGui::PopID();
		}
		for (int page = 0; page < PAGE_COUNT; page++) {
			bool header = false;
			for (int i = 0; i < MOD_COUNT; i++) {
                if (!SharkModuleVisible(i)) continue;
				if (kModules[i].page != page) continue;
				if (!header) {
					ImGui::PushStyleColor(ImGuiCol_Text, GatyoGetPalette().accent);
					ImGui::TextUnformatted(T(kPageNames[page]));
					ImGui::PopStyleColor();
					header = true;
				}
				ImGui::PushID(i);
				if (ImGui::Selectable(ModName(i), picked == i)) picked = i;
				ImGui::PopID();
			}
		}
		ImGui::EndCombo();
	}
	ImGui::PopItemWidth();
	ImGui::SameLine();
	ImGui::BeginDisabled(picked < 0);
	if (AccentButton(TL(S_ScreenButtonAdd))) {
		if (picked == kPickedCommand) AddScreenButton((kScreenCommandPrefix + pickedCommand).c_str());
		else AddScreenButton(picked < MOD_COUNT ? kModules[picked].key : kScreenActionKeys[picked - MOD_COUNT]);
	}
	ImGui::EndDisabled();

	if (screenButtons.empty()) {
		MutedText(T(S_ScreenButtonNone));
	} else {
		int remove = -1;
		for (size_t i = 0; i < screenButtons.size(); i++) {
			int mod = ScreenButtonModule(screenButtons[i].module);
			int action = ScreenButtonAction(screenButtons[i].module);
			std::string command;
			bool isCommand = ScreenButtonCommand(screenButtons[i].module, &command);
			ImGui::PushID((int)i);
			if (ImGui::Button(TL(S_ScreenButtonRemove))) remove = (int)i;
			ImGui::SameLine();
			ImGui::AlignTextToFramePadding();
			ImGui::TextUnformatted(mod >= 0 ? ModName(mod) : action != ACTION_NONE ? T(kScreenActionNames[action]) :
			                       isCommand ? command.c_str() : screenButtons[i].module.c_str());
			ImGui::PopID();
		}
		if (remove >= 0) screenButtons.erase(screenButtons.begin() + remove);
	}

	ImGui::PushItemWidth(width);
	ImGui::SliderFloat(TL(S_ScreenButtonScale), &screenButtonScale, 0.6f, 2.0f, "%.2fx");
	ImGui::SliderFloat(TL(S_ScreenButtonOpacity), &screenButtonOpacity, 0.2f, 1.0f, "%.2f");
	ImGui::PopItemWidth();
	ModToggle(MOD_screenButtonsLocked);
}

extern "C" {
	// Rectangulos de los botones en pantalla para las vistas tactiles de Java.
	JNIEXPORT jstring JNICALL Java_com_mojang_minecraftpe_platforms_Platform2_getExtraRects(JNIEnv* env, jclass) {
		std::lock_guard<std::mutex> lock(g_extraRectsMutex);
		return env->NewStringUTF(panic ? "" : g_extraRects.c_str());
	}
}
