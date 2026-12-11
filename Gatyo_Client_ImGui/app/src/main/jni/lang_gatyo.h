#pragma once
#include <cstdarg>
// Textos de Gatyo en español e inglés. Cada entrada lleva sus dos idiomas en
// la misma linea para que no se desincronicen. Ningun control del menu usa
// texto fijo: todo pasa por T(), TL() o los nombres del registro de modulos.
//
// Terminos que se dejan igual en ambos idiomas: ESP, FPS, TPS, HUD, Ping, FOV,
// RGB, Keybind y los nombres propios de modulos (KillAura, MobAura, HitBox,
// Xray, Noclip, Strafe, Derp).

#define GATYO_STRINGS(X) \
	/* paginas */ \
	X(PageMovement,        "Movimiento", "Movement") \
	X(PageCombat,          "Combate", "Combat") \
	X(PageBuilding,        "Construcción", "Building") \
	X(PagePlayers,         "Jugadores", "Players") \
	X(PageVisuals,         "Visuales", "Visuals") \
	X(PageHud,             "HUD", "HUD") \
	X(PageAppearance,      "Apariencia", "Appearance") \
	X(PageKeybinds,        "Keybinds", "Keybinds") \
	X(PageOther,           "Otros", "Other") \
	X(PageConfig,          "Configuración", "Config") \
	X(PageInfo,            "Información", "Info") \
	/* comunes */ \
	X(Search,              "Buscar módulos", "Search modules") \
	X(SearchTitle,         "Buscar módulos", "Search modules") \
	X(SearchResults,       "Resultados para \"%s\"", "Results for \"%s\"") \
	X(NoResults,           "No hay módulos que coincidan.", "No modules match.") \
	X(ClearSearch,         "Limpiar", "Clear") \
	X(Favorites,           "Favoritos", "Favorites") \
	X(FavoritesEdit,       "Editar", "Edit") \
	X(FavoriteAdd,         "Fijar en favoritos", "Pin to favorites") \
	X(FavoriteRemove,      "Quitar de favoritos", "Unpin from favorites") \
	X(GoToPage,            "Ir a %s", "Go to %s") \
	X(Reset,               "Restablecer", "Reset") \
	X(ResetSection,        "Restablecer sección", "Reset section") \
	X(ResetAll,            "Restablecer todo", "Reset everything") \
	X(ResetConfirmSection, "¿Restablecer \"%s\" a sus valores por defecto?", "Reset \"%s\" to its default values?") \
	X(ResetConfirmAll,     "¿Restablecer todos los ajustes?\nSe conservan los amigos, los bots, el idioma y los favoritos.", "Reset every setting?\nFriends, bots, language and favorites are kept.") \
	X(Confirm,             "Confirmar", "Confirm") \
	X(Cancel,              "Cancelar", "Cancel") \
	X(Accept,              "Aceptar", "OK") \
	X(Done,                "Listo", "Done") \
	X(NotifySectionReset,  "Sección restablecida: %s", "Section reset: %s") \
	X(NotifyAllReset,      "Todos los ajustes fueron restablecidos", "All settings were reset") \
	X(BlockedByAntiCheat,  "No disponible: hay un anti-cheat de Bedrock activo.", "Unavailable: a Bedrock anti-cheat is active.") \
	X(NotifyAntiCheat,     "Anti-cheat de Bedrock detectado", "Bedrock anti-cheat detected") \
	X(NotifyModuleOn,      "%s: activado", "%s: on") \
	X(NotifyModuleOff,     "%s: desactivado", "%s: off") \
	X(WelcomeChat,         "§l§b[Shark]§r Good luck and have fun!", "§l§b[Shark]§r Good luck and have fun!") \
	X(Off,                 "Desactivado", "Off") \
	X(Panic,               "Pánico", "Panic") \
	/* movimiento */ \
	X(TabSpeed,            "Velocidad", "Speed") \
	X(TabOther,            "Otros", "Other") \
	X(TabFly,              "Vuelo", "Flight") \
	X(TabAura,        "Aura", "Aura") \
	X(TabChat,             "Chat", "Chat") \
	X(ChatEmpty,           "(vacío)", "(empty)") \
	X(ChatClientName,      "Nombre del cliente", "Client name") \
	X(ChatFakeNameValue,   "Nombre falso", "Fake name") \
	X(ChatTagLength,       "Largo de la etiqueta", "Tag length") \
	X(TabPopCounter,       "PopCounter", "PopCounter") \
	X(PopMessages,         "Mensajes al popear", "Pop messages") \
	X(PopDeathMessages,    "Mensajes al morir", "Death messages") \
	X(PopMessageTitle,     "Mensaje", "Message") \
	X(TipPopMessages,      "Se manda uno de la lista. Palabras clave: !player! (el jugador), !pops! (tótems que usó), !totem! (totem o totems), !clientname! (el nombre del cliente). Usa $ en lugar de § para los colores.", "One message from the list is sent. Keywords: !player! (the player), !pops! (totems used), !totem! (totem or totems), !clientname! (the client name). Use $ instead of § for colors.") \
	X(PopTotem,            "tótem", "totem") \
	X(PopTotems,           "tótems", "totems") \
	X(PopChatPop,          "§6[!] %s%s§f popeó §b%d§f %s.", "§6[!] %s%s§f popped §b%d§f %s.") \
	X(PopChatSelf,         "§6[!] §9Tú§f popeaste §b%d§f %s.", "§6[!] §9You§f popped §b%d§f %s.") \
	X(PopChatDeath,        "%s %s%s§f murió después de popear §b%d§f %s.", "%s %s%s§f died after popping §b%d§f %s.") \
	X(PopChatSelfDeath,    "§c[-] §9Moriste§f después de popear §b%d§f %s.", "§c[-] §9You§f died after popping §b%d§f %s.") \
	X(ListAdd,             "Agregar", "Add") \
	X(ListRemove,          "Quitar", "Remove") \
	X(TabQuickCommands,    "Comandos rápidos", "Quick commands") \
	X(TipQuickCommands,    "Toca Enviar para mandarlo al instante. Si empieza con / se ejecuta como comando; si no, se manda como mensaje al chat. En Keybinds puedes ponerlos como botones en pantalla.", "Tap Send to send it right away. If it starts with / it runs as a command; otherwise it's sent as a chat message. In Keybinds you can add them as on-screen buttons.") \
	X(QuickCommandTitle,   "Comando rápido", "Quick command") \
	X(QuickSend,           "Enviar", "Send") \
	X(ScreenButtonCommands, "Comandos rápidos (un toque)", "Quick commands (one tap)") \
	X(NotifyQuickSent,     "Enviado: %s", "Sent: %s") \
	X(NotifyQuickNoWorld,  "Entra a un mundo para mandarlo", "Join a world to send it") \
	X(SectionScreenButtons, "Botones en pantalla", "On-screen buttons") \
	X(TipScreenButtons,    "Elige un módulo o un comando rápido y agrégalo: aparece un botón en la pantalla del juego. Tócalo para activar o desactivar el módulo (o mandar el comando) y arrástralo para moverlo.", "Pick a module or a quick command and add it: a button appears on the game screen. Tap it to turn the module on or off (or send the command) and drag it to move it.") \
	X(ScreenButtonModule,  "Módulo", "Module") \
	X(ScreenButtonPick,    "Elige un módulo", "Pick a module") \
	X(ScreenButtonAdd,     "Agregar botón", "Add button") \
	X(ScreenButtonActions, "Acciones (mientras se mantienen)", "Actions (while held)") \
	X(ActionFlyUp,         "Subir (vuelo)", "Fly up") \
	X(ActionFlyDown,       "Bajar (vuelo)", "Fly down") \
	X(ScreenButtonRemove,  "Quitar", "Remove") \
	X(ScreenButtonNone,    "Todavía no hay botones.", "No buttons yet.") \
	X(ScreenButtonScale,   "Tamaño de los botones", "Button size") \
	X(ScreenButtonOpacity, "Opacidad de los botones", "Button opacity") \
	X(GaxTargetMode,       "Objetivos", "Targets") \
	X(GaxSingle,           "Uno", "Single") \
	X(GaxMulti,            "Varios", "Multi") \
	X(GaxRange,            "Alcance", "Range") \
	X(GaxInterval,         "Intervalo (ticks)", "Interval (ticks)") \
	X(GaxMultiplier,       "Golpes por objetivo", "Hits per target") \
	X(GaxRotation,         "Rotación", "Rotation") \
	X(GaxRotNone,          "Ninguna", "None") \
	X(GaxHitChance,        "Probabilidad de golpe (%)", "Hit chance (%)") \
	X(GaxVertOffset,       "Desfase vertical", "Vertical offset") \
	X(GaxEclipseLead,      "Adelanto de Eclipse (ticks)", "Eclipse lead (ticks)") \
	X(GaxTvColor,          "Color de la marca", "Marker color") \
	X(TipGaxRotation,      "Los mismos modos que GatoClient. Ninguna y Strafe no giran la cabeza ni lo que recibe el servidor.", "Same modes as GatoClient. None and Strafe don't turn your head or what the server receives.") \
	X(TipGaxKeys,          "En el teléfono, las teclas WASD que usan algunos modos salen del joystick y el espacio del salto.", "On the phone, the WASD keys some modes read come from the joystick, and space from jumping.") \
	X(TipGaxEclipse,       "Shark does not read the ping: Eclipse predicts with this lead only.", "Shark does not read your ping: Eclipse predicts with this lead only.") \
	X(CustomFovValue,      "Campo de visión", "Field of view") \
	X(WalkSpeed,           "Velocidad al caminar", "Walk speed") \
	X(WaterSpeed,          "Velocidad en agua", "Water speed") \
	X(LavaSpeed,           "Velocidad en lava", "Lava speed") \
	X(TipSpeed,            "Multiplicador de velocidad. 1 es la velocidad normal.", "Speed multiplier. 1 is normal speed.") \
	X(JumpBoost,           "Altura de salto", "Jump height") \
	X(Gravity,             "Gravedad", "Gravity") \
	X(TipGravity,          "-0.08 es la gravedad normal. Valores más altos te hacen flotar.", "-0.08 is normal gravity. Higher values make you float.") \
	X(SectionFly,          "Vuelo de GatoClient", "GatoClient flight") \
	X(SectionGatoFly,      "Ajustes de Fly", "Fly settings") \
	X(SectionBypassFly,    "Ajustes de BypassFly", "BypassFly settings") \
	X(TipFlyControls,      "Joystick: dirección. Botón de saltar (o de nadar hacia arriba) para subir. Toca agacharse para bajar y vuelve a tocarlo para parar (o nada hacia abajo). Si activas los dos, manda BypassFly.", "Joystick: direction. Jump (or swim up) to rise. Tap sneak to descend and tap it again to stop (or swim down). If both are on, BypassFly wins.") \
	X(OffhandItem,         "Objeto", "Item") \
	X(OffhandTotem,        "Tótem", "Totem") \
	X(OffhandShield,       "Escudo", "Shield") \
	X(OffhandDelay,        "Espera entre cambios (ticks)", "Delay between swaps (ticks)") \
	X(OffhandSwapTotem,    "Tótem con vida de", "Totem at health") \
	X(OffhandSwapShield,   "Escudo con vida de", "Shield at health") \
	X(TipOffhandSwapTotem, "Con esta vida o menos vuelve a poner el tótem.", "At or below this health it goes back to the totem.") \
	X(TipOffhandSwapShield, "Con esta vida o más pone el escudo, si tienes uno.", "At or above this health it puts on the shield, if you have one.") \
	X(FlyHSpeed,           "Velocidad horizontal", "Horizontal speed") \
	X(FlyVSpeed,           "Velocidad vertical", "Vertical speed") \
	X(FlyGlide,            "Planeo", "Glide") \
	X(FlyHDynamic,         "Horizontal dinámica", "Dynamic horizontal") \
	X(FlyVDynamic,         "Vertical dinámica", "Dynamic vertical") \
	X(FlyKickInterval,     "Ciclo anti-expulsión (s)", "Anti-kick cycle (s)") \
	X(FlyKickAmount,       "Amplitud anti-expulsión", "Anti-kick amplitude") \
	X(BfInitialH,          "Horizontal inicial", "Initial horizontal") \
	X(BfInitialV,          "Vertical inicial", "Initial vertical") \
	X(BfInitBypH,          "Bypass horizontal inicial", "Initial bypass horizontal") \
	X(BfInitBypV,          "Bypass vertical inicial", "Initial bypass vertical") \
	X(BfFinalH,            "Horizontal final", "Final horizontal") \
	X(BfFinalV,            "Vertical final", "Final vertical") \
	X(BfFinalBypH,         "Bypass horizontal final", "Final bypass horizontal") \
	X(BfFinalBypV,         "Bypass vertical final", "Final bypass vertical") \
	X(BfReleaseDelay,      "Duración del bypass (s)", "Bypass hold time (s)") \
	X(BfDescentSpeed,      "Velocidad de bajada", "Descent speed") \
	X(BfDescentHorizontal, "Horizontal al bajar", "Horizontal while descending") \
	X(BfOnlyShift,         "Bajada sin moverte", "Descent while still") \
	X(TipBfBlend,          "Los valores iniciales se usan cerca del origen del mundo y se mezclan con los finales hasta los 5.5 millones de bloques.", "Initial values apply near the world origin and blend into the final ones by 5.5 million blocks.") \
	X(AntiCheatSafe,       "Compatibles con el anti-cheat de predicción de Bedrock", "Compatible with Bedrock's prediction anti-cheat") \
	/* combate */ \
	X(TabTargets,          "Jugadores", "Players") \
	X(TabMobs,             "Criaturas", "Mobs") \
	X(TabMain,             "Principal", "Main") \
	X(TabMobList,          "Lista de criaturas", "Mob list") \
	X(AttackRange,         "Alcance de ataque", "Attack range") \
	X(LockRange,           "Alcance de rotación y fijado", "Rotation and lock range") \
	X(HitDelay,            "Retraso entre golpes", "Hit delay") \
	X(TipDelayTicks,       "En ticks: 20 ticks equivalen a un segundo.", "In ticks: 20 ticks equal one second.") \
	X(HitBoxSize,          "Tamaño de la HitBox", "HitBox size") \
	X(AuraSettings,        "Ajustes del aura", "Aura settings") \
	X(AuraType,            "Tipo de aura", "Aura type") \
	X(TipAuraType,         "Define cómo el aura elige a quién atacar.", "Sets how the aura picks its targets.") \
	X(AuraSingle,          "Un objetivo", "Single") \
	X(AuraNearest,         "El más cercano", "Nearest") \
	X(AuraMulti,           "Varios objetivos", "Multi") \
	X(MobRange,            "Alcance contra criaturas", "Mob attack range") \
	X(MobDelay,            "Retraso contra criaturas", "Mob hit delay") \
	X(MobListHint,         "Criaturas que MobAura no ataca", "Mobs that MobAura will not attack") \
	X(ClickDelay,          "Retraso de clic", "Click delay") \
	/* jugadores */ \
	X(TabAll,              "Todos", "All") \
	X(TabFriends,          "Amigos", "Friends") \
	X(TabBots,             "Bots", "Bots") \
	X(AddFriend,           "Agregar amigo", "Add friend") \
	X(AddBot,              "Marcar como bot", "Mark as bot") \
	X(RemoveFriend,        "Quitar amigo", "Remove friend") \
	X(RemoveBot,           "Quitar bot", "Remove bot") \
	X(EmptyList,           "La lista está vacía.", "The list is empty.") \
	/* visuales */ \
	X(TabXray,             "Xray", "Xray") \
	X(TabRender,           "Renderizado", "Render") \
	X(TabEsp,              "ESP", "ESP") \
	X(TabInterface,        "Interfaz", "Interface") \
	X(TabPalette,          "Paleta", "Palette") \
	X(FogMode,             "Niebla", "Fog") \
	X(FogOff,              "Desactivada", "Off") \
	X(FogClear,            "Despejada", "Clear") \
	X(FogWeather,          "Clima", "Weather") \
	X(FogWater,            "Agua", "Water") \
	X(FogLava,             "Lava", "Lava") \
	X(FogLavaFireRes,      "Lava con resistencia al fuego", "Lava (fire resistance)") \
	X(FogPowderSnow,       "Nieve en polvo", "Powder snow") \
	X(Chams,               "Resaltado de modelos", "Chams") \
	X(ChamsOff,            "Desactivado", "Off") \
	X(ChamsDefault,        "Por defecto", "Default") \
	X(ChamsShading,        "Sombreado", "Shading") \
	X(ChamsWireframe,      "Malla", "Wireframe") \
	X(ChamsOutline,        "Contorno", "Outline") \
	X(ChamsVisOutline,     "Contorno con visibilidad", "Visibility check outline") \
	X(ChamsVisShading,     "Sombreado con visibilidad", "Visibility check shading") \
	X(ChamsVisBoth,        "Sombreado y contorno con visibilidad", "Visibility check shading + outline") \
	X(VisibleColor,        "Color visible", "Visible color") \
	X(WallColor,           "Color detrás de paredes", "Behind walls color") \
	X(Rgb,                 "RGB", "RGB") \
	X(TipChamsRgb,         "Anima el color con la paleta compartida.", "Animates the color with the shared palette.") \
	X(Fov,                 "FOV", "FOV") \
	X(GameFontSize,        "Tamaño del texto del juego", "Game text size") \
	X(SectionElements,     "Elementos", "Elements") \
	X(SectionBox,          "Caja", "Box") \
	X(SectionTracers,      "Líneas", "Tracers") \
	X(SectionDamage,       "Números de daño", "Damage numbers") \
	X(EspBoxStyle,         "Estilo de caja", "Box style") \
	X(BoxFull,             "Completa (3D)", "Full (3D)") \
	X(BoxCorners,          "Esquinas", "Corners") \
	X(BoxSoft,             "Contorno suave", "Soft outline") \
	X(Thickness,           "Grosor", "Thickness") \
	X(Opacity,             "Opacidad", "Opacity") \
	X(TracerOrigin,        "Origen", "Origin") \
	X(OriginCrosshair,     "Mira", "Crosshair") \
	X(OriginBottom,        "Borde inferior", "Screen bottom") \
	X(OriginTop,           "Borde superior", "Screen top") \
	X(DmgSize,             "Tamaño", "Size") \
	X(DmgDuration,         "Duración (s)", "Duration (s)") \
	X(DmgColorMode,        "Color", "Color") \
	X(DmgClassic,          "Clásico (rojo y verde)", "Classic (red and green)") \
	X(DmgPalette,          "Paleta compartida", "Shared palette") \
	X(DmgCustom,           "Personalizado", "Custom") \
	X(PaletteMode,         "Modo", "Mode") \
	X(PaletteStatic,       "Acento fijo", "Fixed accent") \
	X(PaletteFlow,         "Degradado animado", "Animated gradient") \
	X(PaletteRgb,          "RGB", "RGB") \
	X(FlowColorA,          "Color inicial", "Start color") \
	X(FlowColorB,          "Color final", "End color") \
	X(FlowSpeed,           "Velocidad", "Speed") \
	X(TipPalette,          "La usan el ESP, las líneas, los números de daño, la lista de módulos y el RGB de los resaltados.", "Used by the ESP, tracers, damage numbers, the module list and the chams RGB.") \
	X(PalettePreview,      "Vista previa", "Preview") \
	/* HUD */ \
	X(SectionWatermark,    "Marca de agua", "Watermark") \
	X(WatermarkStyle,      "Estilo", "Style") \
	X(StyleCompact,        "Compacto", "Compact") \
	X(StyleExtended,       "Extendido", "Extended") \
	X(StyleText,           "Solo texto", "Text only") \
	X(SectionCoords,       "Coordenadas", "Coordinates") \
	X(OffsetX,             "Posición X", "Position X") \
	X(OffsetY,             "Posición Y", "Position Y") \
	X(SectionNear,         "Jugadores cerca", "Nearby players") \
	X(SectionFps,          "Gráfico de FPS", "FPS graph") \
	X(FpsWindow,           "Segundos visibles", "Visible seconds") \
	X(SectionArrayList,    "Lista de módulos", "Module list") \
	X(SectionEditor,       "Editor de HUD", "HUD editor") \
	X(OpenHudEditor,       "Abrir editor de HUD", "Open HUD editor") \
	X(TipHudEditor,        "Arrastra cada elemento del HUD con el dedo o el mouse.", "Drag each HUD element with your finger or mouse.") \
	X(ResetPositions,      "Restablecer posiciones", "Reset positions") \
	X(NotifyPositionsReset,"Posiciones del HUD restablecidas", "HUD positions reset") \
	X(HudEditorHint,       "Arrastra los elementos. Toca Listo para guardar.", "Drag the elements. Tap Done to save.") \
	X(HudPosition,         "Posición actual: %s", "Current position: %s") \
	X(HudNoPlayers,        "No hay jugadores cerca", "No players around you") \
	X(HudPlayersNear,      "Jugadores cerca: %d", "Players around you: %d") \
	X(HudFriendsNear,      "Amigos cerca: %d", "Friends around you: %d") \
	X(HudFpsStats,         "mín %d · máx %d", "min %d · max %d") \
	X(HudEmptyList,        "Sin módulos activos", "No active modules") \
	/* visuales portados de GatoClient */ \
	X(TabWorld,            "Mundo", "World") \
	X(SectionTarget,       "TargetHUD", "TargetHUD") \
	X(SectionItems,        "Contador de items", "Item counter") \
	X(SectionInfo,         "Información", "Info") \
	X(SectionSession,      "Sesión", "Session") \
	X(SectionTextImage,    "Texto e imagen", "Text and image") \
	X(SectionPearls,       "Perlas", "Pearls") \
	X(SectionLogSpot,      "LogSpot", "LogSpot") \
	X(SectionWaypoints,    "Waypoints", "Waypoints") \
	X(SectionWorldMisc,    "Otros", "Other") \
	X(TargetRange,         "Alcance", "Range") \
	X(TipTargetRange,      "Sin un objetivo atacado, muestra al jugador más cercano dentro de este alcance.", "Without an attacked target, shows the nearest player within this range.") \
	X(TargetWinning,       "Ganando", "Winning") \
	X(TargetLosing,        "Perdiendo", "Losing") \
	X(TargetEven,          "Parejo", "Even") \
	X(TargetPops,          "%d pops", "%d pops") \
	X(TargetNone,          "Sin objetivo", "No target") \
	X(TargetDistance,      "%.1f m", "%.1f m") \
	X(Color,               "Color", "Color") \
	X(LogSpotMinutes,      "Minutos visibles", "Visible minutes") \
	X(LogSpotChat,         "§e%s §7se desconectó en §a%.0f, %.0f, %.0f", "§e%s §7logged out at §a%.0f, %.0f, %.0f") \
	X(LogSpotAgo,          "%s · hace %d:%02d", "%s · %d:%02d ago") \
	X(WaypointName,        "Nombre del punto", "Waypoint name") \
	X(WaypointAdd,         "Guardar aquí", "Save here") \
	X(WaypointEmpty,       "No hay puntos guardados. Toca Guardar aquí para marcar tu posición.", "No saved waypoints. Tap Save here to mark your position.") \
	X(WaypointDefault,     "Punto %d", "Waypoint %d") \
	X(TintColor,           "Color del tinte", "Tint color") \
	X(CustomTextValue,     "Texto", "Text") \
	X(TextSize,            "Tamaño", "Size") \
	X(ImageScale,          "Escala", "Scale") \
	X(TipHudImage,         "Pon hud.png (o hud.jpg) en la Shark folder y toca Recargar imagen.", "Put hud.png (or hud.jpg) in the Shark folder and tap Reload image.") \
	X(InfoFacing,          "Mirando: %s (%.0f°)", "Facing: %s (%.0f°)") \
	X(InfoBps,             "Velocidad: %.2f b/s", "Speed: %.2f b/s") \
	X(DirSouth,            "Sur (+Z)", "South (+Z)") \
	X(DirWest,             "Oeste (-X)", "West (-X)") \
	X(DirNorth,            "Norte (-Z)", "North (-Z)") \
	X(DirEast,             "Este (+X)", "East (+X)") \
	X(SessionTime,         "Tiempo", "Time") \
	X(SessionKills,        "Kills", "Kills") \
	X(SessionDeaths,       "Muertes", "Deaths") \
	X(SessionKd,           "K/D", "K/D") \
	X(SessionPops,         "Pops", "Pops") \
	X(SessionStreak,       "Racha", "Streak") \
	X(SessionBest,         "Mejor racha", "Best streak") \
	X(SessionDistance,     "Distancia", "Distance") \
	X(SessionReset,        "Reiniciar sesión", "Reset session") \
	X(TabFakePlayer,       "Jugador falso", "Fake player") \
	X(TipFakePlayer,       "El juego lo trata como a un jugador de verdad: lo dibuja, lo ves con el ESP y le pegan el toque y las auras. El daño depende de tu arma y de su armadura. Solo existe en tu cliente: el servidor y los demás no lo ven.", "The game treats it like a real player: it draws it, the ESP sees it and taps and auras hit it. Damage depends on your weapon and its armor. It only exists on your client: the server and other players don't see it.") \
	X(FakeVirtualMode,     "Modo virtual: el juego no aceptó al jugador falso, así que se dibuja aparte y solo Aura y el toque le pegan.", "Virtual mode: the game didn't accept the fake player, so it's drawn separately and only Aura and taps can hit it.") \
	X(FakeArmor,           "Armadura", "Armor") \
	X(FakeProtection,      "Protección", "Protection") \
	X(ArmorNone,           "Ninguna", "None") \
	X(ArmorIron,           "Hierro", "Iron") \
	X(ArmorDiamond,        "Diamante", "Diamond") \
	X(ArmorNetherite,      "Netherite", "Netherite") \
	X(FakeBringHere,       "Traer aquí", "Bring here") \
	X(FakeHit,             "Golpear", "Hit") \
	X(FakePearl,           "Tirar perla", "Throw pearl") \
	X(FakeLogout,          "Desconectar", "Log out") \
	X(FakeReconnect,       "Reconectar", "Reconnect") \
	X(FakeTotems,          "Tótems", "Totems") \
	/* apariencia */ \
	X(SectionLanguage,     "Idioma", "Language") \
	X(SectionTheme,        "Tema", "Theme") \
	X(ThemeGatyo,          "Shark", "Shark") \
	X(ThemeDark,           "Oscuro", "Dark") \
	X(ThemeLight,          "Claro", "Light") \
	X(ThemeManual,         "Manual", "Manual") \
	X(ManualBg,            "Fondo", "Background") \
	X(ManualPanel,         "Panel", "Panel") \
	X(ManualBorder,        "Borde", "Border") \
	X(ManualText,          "Texto", "Text") \
	X(ManualMuted,         "Texto secundario", "Muted text") \
	X(ManualSecondary,     "Color secundario", "Secondary color") \
	X(ManualOff,           "Estado apagado", "Off state") \
	X(SectionAccent,       "Color de acento", "Accent color") \
	X(AccentViolet,        "Violeta", "Violet") \
	X(AccentPink,          "Rosa", "Pink") \
	X(AccentLavender,      "Lavanda", "Lavender") \
	X(AccentCyan,          "Cian", "Cyan") \
	X(AccentMint,          "Menta", "Mint") \
	X(AccentAmber,         "Ámbar", "Amber") \
	X(AccentCoral,         "Coral", "Coral") \
	X(SectionGlass,        "Vidrio", "Glass") \
	X(GlassOpacity,        "Opacidad", "Opacity") \
	X(GlassBlur,           "Desenfoque", "Blur") \
	X(TipGlassBlur,        "Desenfoca el juego detrás del menú. Requiere Android 12 o superior.", "Blurs the game behind the menu. Requires Android 12 or newer.") \
	X(BlurUnsupported,     "Este dispositivo no permite desenfoque entre ventanas: solo se aplica la opacidad.", "This device doesn't support cross-window blur: only opacity applies.") \
	X(SectionMenu,         "Menú", "Menu") \
	X(MenuScale,           "Escala", "Scale") \
	X(TipMenuScale,        "Se aplica al soltar el control.", "Applied when you release the slider.") \
	X(AnimSpeed,           "Velocidad de animación", "Animation speed") \
	X(SectionBackground,   "Fondo", "Background") \
	X(DotsDensity,         "Densidad", "Density") \
	X(ImageOpacity,        "Opacidad de la imagen", "Image opacity") \
	X(ImagePath,           "Coloca un PNG o JPG en:", "Put a PNG or JPG at:") \
	X(ReloadImage,         "Recargar imagen", "Reload image") \
	X(ImageMissing,        "No se encontró la imagen.", "Image not found.") \
	X(ImageLoaded,         "Imagen cargada (%dx%d)", "Image loaded (%dx%d)") \
	X(SectionNotifications,"Notificaciones", "Notifications") \
	X(NotifDuration,       "Duración (s)", "Duration (s)") \
	X(NotifPosition,       "Posición", "Position") \
	X(PosBottomRight,      "Abajo a la derecha", "Bottom right") \
	X(PosTopRight,         "Arriba a la derecha", "Top right") \
	/* keybinds */ \
	X(AndroidButtons,      "Botones de Android", "Android buttons") \
	X(KeyboardButtons,     "Teclado físico", "Physical keyboard") \
	X(KeyVolumeUp,         "Subir volumen", "Volume up") \
	X(KeyVolumeDown,       "Bajar volumen", "Volume down") \
	X(KeyBack,             "Atrás", "Back") \
	X(KeyLetter,           "Tecla %c", "Key %c") \
	X(KeyNumpad,           "Teclado numérico %d", "Numpad %d") \
	X(TipKeybinds,         "Asigna un módulo a cada botón. Pánico apaga todo el cliente al instante.", "Assign a module to each button. Panic turns the whole client off instantly.") \
	/* otros */ \
	X(TabTweaks,           "Ajustes del juego", "Game tweaks") \
	X(TabLan,              "LAN", "LAN") \
	X(HostMaxPlayers,      "Máximo de jugadores como anfitrión", "Host max players") \
	X(TipHostMax,          "Requiere volver a entrar al mundo.", "Requires re-entering the world.") \
	/* configuracion */ \
	X(SectionProfiles,     "Perfiles", "Profiles") \
	X(ProfileName,         "Nombre del perfil", "Profile name") \
	X(ProfileNameHint,     "Toca para escribir un nombre", "Tap to type a name") \
	X(Save,                "Guardar", "Save") \
	X(Load,                "Cargar", "Load") \
	X(Delete,              "Borrar", "Delete") \
	X(NoProfiles,          "Todavía no hay perfiles guardados.", "No profiles saved yet.") \
	X(ConfirmDelete,       "¿Borrar el perfil \"%s\"?", "Delete profile \"%s\"?") \
	X(NotifyProfileSaved,  "Perfil guardado: %s", "Profile saved: %s") \
	X(NotifyProfileLoaded, "Perfil cargado: %s", "Profile loaded: %s") \
	X(NotifyProfileDeleted,"Perfil borrado: %s", "Profile deleted: %s") \
	X(NotifyProfileError,  "No se pudo acceder al perfil", "Couldn't access the profile") \
	X(NotifyNameRequired,  "Escribe un nombre para el perfil", "Type a name for the profile") \
	X(SectionFile,         "Archivo de configuración", "Config file") \
	X(Export,              "Exportar", "Export") \
	X(Import,              "Importar", "Import") \
	X(NotifyConfigSaved,   "Configuración guardada", "Config saved") \
	X(NotifyConfigLoaded,  "Configuración cargada", "Config loaded") \
	X(NotifyConfigMissing, "No se encontró el archivo", "File not found") \
	X(SectionReset,        "Restablecer", "Reset") \
	X(ResetWhich,          "Sección", "Section") \
	X(FolderPath,          "Carpeta: %s", "Folder: %s") \
	/* informacion */ \
	X(InfoVersion,         "Versión", "Version") \
	X(InfoBuild,           "Build", "Build") \
	X(InfoGame,            "Juego", "Game") \
	X(InfoArch,            "Arquitectura", "Architecture") \
	X(InfoShowIntro,       "Ver presentación", "Show introduction") \
	X(Credits,             "By vgronz", "By vgronz") \
	/* presentacion */ \
	X(IntroTitle,          "Welcome to Shark", "Welcome to Shark") \
	X(IntroBody,           "Shark is a Minecraft Bedrock client for Android with customizable modules, HUD tools and visual settings.\nChoose a category, enable the features you need, and explore each setting for details.", "Shark is a Minecraft Bedrock client for Android with customizable modules, HUD tools and visual settings.\nChoose a category, enable the features you need, and explore each setting for details.") \
	X(IntroNewTitle,       "Novedades", "What's new") \
	X(IntroNew1,           "Shark interface with a dark background and soft blue accents.", "Shark interface with a dark background and soft blue accents.") \
	X(IntroNew2,           "Module search, favorites and descriptions on every setting.", "Module search, favorites and descriptions on every setting.") \
	X(IntroNew3,           "HUD editor, FPS graph and active module list.", "HUD editor, FPS graph and active module list.") \
	X(IntroNew4,           "Configurable visual tools and display options.", "Configurable visual tools and display options.") \
	X(IntroNew5,           "Configuration profiles and per-section reset.", "Configuration profiles and per-section reset.") \
	X(DontShowAgain,       "No volver a mostrar", "Don't show again") \
	X(GotIt,               "Entendido", "Got it") \
	/* fondos */ \
	X(BgStyle,             "Fondo animado", "Animated background") \
	X(BgNone,              "Ninguno", "None") \
	X(BgDots,              "Puntos", "Dots") \
	X(BgAurora,            "Aurora", "Aurora") \
	X(BgParticles,         "Partículas", "Particles") \
	X(BgGrid,              "Rejilla", "Grid") \
	X(BgWaves,             "Ondas", "Waves") \
	X(BgStars,             "Estrellas", "Stars") \
	X(BgGradient,          "Degradado", "Gradient") \
	X(BgIntensity,         "Intensidad", "Intensity") \
	X(TipBgStyle,          "Se dibuja detrás del menú y del ClickGUI. Puedes combinarlo con tu imagen de fondo.", "Drawn behind the menu and the ClickGUI. You can combine it with your background image.") \
	/* ClickGUI */ \
	X(SectionLayout,       "Diseño del menú", "Menu layout") \
	X(LayoutPanel,         "Panel", "Panel") \
	X(LayoutClickGui,      "ClickGUI", "ClickGUI") \
	X(TipLayout,           "ClickGUI muestra una ventana flotante por categoría que puedes mover y plegar.", "ClickGUI shows one floating window per category that you can move and fold.") \
	X(ClickGuiMode,        "Modo ClickGUI", "ClickGUI mode") \
	X(OpenInPanel,         "Abrir en el panel", "Open in panel") \
	X(Close,               "Cerrar", "Close") \
	X(ArrangeWindows,      "Ordenar ventanas", "Arrange windows") \
	X(NotifyArranged,      "Ventanas ordenadas", "Windows arranged") \
	X(CgWindowWidth,       "Ancho de ventanas", "Window width") \
	X(CgSettings,          "Ajustes", "Settings") \
	X(TipCgHeader,         "Arrastra para mover. Toca para plegar.", "Drag to move. Tap to fold.") \
	X(CgOpenGatyo,         "Open Shark", "Open Shark") \
	X(CgSectionSize,       "Tamaño", "Size") \
	X(CgSectionColors,     "Colores", "Colors") \
	X(CgSectionWindows,    "Ventanas", "Windows") \
	X(CgTextSize,          "Tamaño del texto", "Text size") \
	X(CgRowHeight,         "Alto de filas", "Row height") \
	X(CgHeaderStyle,       "Estilo del encabezado", "Header style") \
	X(CgHeaderGlass,       "Vidrio", "Glass") \
	X(CgHeaderAccent,      "Acento", "Accent") \
	X(CgHeaderGradient,    "Degradado", "Gradient") \
	X(CgBackdropDim,       "Oscurecer el juego", "Dim the game") \
	X(TipCgBackdrop,       "Qué tanto se oscurece el juego detrás de las ventanas.", "How much the game darkens behind the windows.") \
	X(CgResetLook,         "Restablecer tamaño y colores", "Reset size and colors") \
	X(NotifyCgReset,       "Tamaño y colores del ClickGUI restablecidos", "ClickGUI size and colors reset")

// Etiquetas de la suite de cristales. Español primero, inglés después.
#define GATYO_CRYSTAL_STRINGS(X) \
	X(TabAutoCrystal,      "AutoCrystal", "AutoCrystal") \
	X(TabAutoCrystalX,     "AutoCrystalX", "AutoCrystalX") \
	X(acSectBreak,         "Rotura", "Break") \
	X(acSectPlace,         "Colocación", "Place") \
	X(acSectRender,        "Render", "Render") \
	X(acSectOther,         "Otros", "Other") \
	X(AcPriority,          "Prioridad", "Priority") \
	X(AcPrioDamage,        "Daño", "Damage") \
	X(AcPrioDistance,      "Distancia", "Distance") \
	X(AcWhileEating,       "Activo mientras como", "Active while eating") \
	X(AcBreak,             "Romper", "Break") \
	X(AcInhibit,           "Inhibir repetidos", "Inhibit repeats") \
	X(AcBreakDelay,        "Retardo de rotura (ticks)", "Break delay (ticks)") \
	X(AcBreakRange,        "Alcance de rotura", "Break range") \
	X(AcMultitask,         "Multitarea", "Multitask") \
	X(AcBuildSpeed,        "Bloques por tick", "Blocks per tick") \
	X(AcPlace,             "Colocar", "Place") \
	X(AcPlaceDelay,        "Retardo de colocación (ticks)", "Place delay (ticks)") \
	X(AcPlaceRange,        "Alcance de colocación", "Place range") \
	X(AcPacketPlace,       "Paquete Place", "Packet place") \
	X(AcPacketAttack,      "Paquete Attack", "Packet attack") \
	X(AcProximity,         "Proximidad", "Proximity") \
	X(AcEnemyDamage,       "Daño al objetivo", "Enemy damage") \
	X(AcSelfDamage,        "Tope de daño propio", "Self damage cap") \
	X(AcSwitch,            "Cambio de slot", "Slot switching") \
	X(AcSwNone,            "Ninguno", "None") \
	X(AcSwNormal,          "Normal", "Normal") \
	X(AcSwSilent,          "Silencioso", "Silent") \
	X(AcSwPacket,          "Paquete", "Packet") \
	X(AcAlternate,         "Alternado", "Alternate") \
	X(AcMultiPlace,        "Colocaciones por tick", "Places per tick") \
	X(AcIDPredict,         "ID Predict", "ID predict") \
	X(AcIDDelay,           "Retardo del ID Predict (ticks)", "ID predict delay (ticks)") \
	X(AcKASync,            "Sync con KillAura", "KillAura sync") \
	X(AcPostDelay,         "Ventana del postgolpe (ticks)", "Post-hit window (ticks)") \
	X(AcRotate,            "Rotación", "Rotate") \
	X(SelfTrapHeight,      "Altura de la capa", "Layer height") \
	X(SelfTrapThickness,   "Grosor", "Thickness") \
	X(SelfTrapNetherite,   "Netherite", "Netherite") \
	X(SelfTrapRoof,        "Techo", "Roof") \
	X(SelfTrapCorners,     "Esquinas", "Corners") \
	X(SelfTrapBpt,         "Bloques por tick", "Blocks per tick") \
	X(TipSelfTrapHeight,   "Cuántos bloques de alto son las paredes, contados desde tus pies.", "How many blocks tall the walls are, counted from your feet.") \
	X(TipSelfTrapThickness, "Cuántos anillos de bloques rodean tu huella. Cada anillo gasta más bloques.", "How many rings of blocks surround you. Each ring costs more blocks.") \
	X(TipSelfTrapNetherite, "Coloca netherite en vez de obsidiana. Si no tienes netherite en la hotbar, usa obsidiana.", "Places netherite instead of obsidian. With no netherite in the hotbar it uses obsidian.") \
	X(TipSelfTrapRoof,     "Pone también un bloque sobre tu cabeza.", "Also places a block over your head.") \
	X(TipSelfTrapCorners,  "Cierra las diagonales de cada anillo. Cuesta más bloques pero tapa mejor las explosiones.", "Closes the diagonals of each ring. Costs more blocks but covers explosions better.") \
	X(TipSelfTrapBpt,      "Máximo de bloques por tick. Más es más rápido, pero manda más paquetes de golpe.", "Most blocks per tick. Higher is faster but sends more packets at once.") \
	X(AcSelf,              "Objetivo propio", "Target self") \
	X(AcRender,            "Render", "Renders") \
	X(AcDamageText,        "Texto de daño", "Damage text") \
	X(AcFade,              "Fade", "Fade") \
	X(AcFadeDuration,      "Duración del fade (ticks)", "Fade duration (ticks)") \
	X(AcFlat,              "Plano", "Flat") \
	X(AcSlide,             "Deslizar", "Slide") \
	X(AcSlideSpeed,        "Velocidad del deslize", "Slide speed") \
	X(AcFillColor,         "Relleno", "Fill") \
	X(AcLineColor,         "Línea", "Line") \
	X(AcTextColor,         "Texto", "Text") \
	X(acxSectTargets,      "Objetivos", "Targets") \
	X(acxSectBreak,        "Rotura", "Break") \
	X(acxSectPlace,        "Colocación", "Place") \
	X(acxSectTerrain,      "Terreno", "Terrain") \
	X(acxSectDynamic,      "Dinámico", "Dynamic") \
	X(acxSectRender,       "Render", "Render") \
	X(AcxPlace,            "Colocar", "Place") \
	X(AcxPacketPlace,      "Paquete Place", "Packet place") \
	X(AcxBreak,            "Romper", "Break") \
	X(AcxPlaceDelay,       "Retardo de colocación (ticks)", "Place delay (ticks)") \
	X(AcxBreakDelay,       "Retardo de rotura (ticks)", "Break delay (ticks)") \
	X(AcxEatStop,          "Pausa al comer", "Pause while eating") \
	X(AcxSync,             "Sync con KillAura", "KillAura sync") \
	X(AcxSyncDelay,        "Ventana del postgolpe (ticks)", "Post-hit window (ticks)") \
	X(AcxTargetRange,      "Alcance de objetivos", "Target range") \
	X(AcxPlaceRange,       "Alcance de colocación", "Place range") \
	X(AcxBreakRange,       "Alcance de rotura", "Break range") \
	X(AcxProximity,        "Proximidad", "Proximity") \
	X(AcxEnemyDamage,      "Daño al objetivo", "Enemy damage") \
	X(AcxSelfDamage,       "Tope de daño propio", "Self damage cap") \
	X(AcxMinDamage,        "Daño mínimo", "Minimum damage") \
	X(AcxPriority,         "Prioridad", "Priority") \
	X(AcxPrioDamage,       "Daño", "Damage") \
	X(AcxPrioDistance,     "Distancia", "Distance") \
	X(AcxPhase,            "Fase", "Phase") \
	X(AcxMultitask,        "Multitarea", "Multitask") \
	X(AcxJava,             "Modo Java", "Java mode") \
	X(AcxRotate,           "Rotación", "Rotate") \
	X(AcxTerrain,          "Terreno", "Terrain") \
	X(AcxPacketTerrain,    "Paquete Terreno", "Packet terrain") \
	X(AcxAirPlace,         "Colocación en aire", "Air place") \
	X(AcxBlocksPerTick,    "Soportes por tick", "Supports per tick") \
	X(AcxTerrainProx,      "Proximidad del terreno", "Terrain proximity") \
	X(AcxTerrainDelay,     "Retardo del terreno (ticks)", "Terrain delay (ticks)") \
	X(AcxSwitch,           "Cambio de slot", "Slot switching") \
	X(AcxAlternate,        "Alternado", "Alternate") \
	X(TipAcxAlternate,     "Una sola acción por tick: el tick que rompe no coloca. Apagado rompe y coloca a la vez, como el original.", "One action per tick: a tick that breaks doesn't place. Off breaks and places together, like the original.") \
	X(AcxPlaceCount,       "Cristales a la vez", "Crystals at once") \
	X(TipAcxPlaceCount,    "Cuántos cristales pone en cada gesto, cada uno en una base distinta (los mejores primero).", "How many crystals it places per action, each on a different base (best first).") \
	X(AcxSpread,           "Repartir", "Spread") \
	X(TipAcxSpread,        "Ninguno pegado a otro del mismo gesto: quedan repartidos alrededor del objetivo.", "None right next to another from the same action: they end up spread around the target.") \
	X(TipAcxMultitask,     "Sigue rompiendo y colocando mientras comes.", "Keeps breaking and placing while you eat.") \
	X(AcxStatus,           "Estado: %s", "Status: %s") \
	X(AcxStOff,            "colocar apagado", "placing is off") \
	X(AcxStPlacing,        "colocando", "placing") \
	X(AcxStPaused,         "en pausa mientras comes", "paused while eating") \
	X(AcxStNoCrystal,      "no hay cristales en la hotbar", "no crystals in the hotbar") \
	X(AcxStNoTarget,       "sin objetivo en alcance", "no target in range") \
	X(AcxStNoBase,         "sin obsidiana ni bedrock libre cerca del objetivo", "no free obsidian or bedrock near the target") \
	X(AcxStLowDamage,      "%d lugares bajo el daño mínimo (%.1f)", "%d spots under the minimum damage (%.1f)") \
	X(AcxStSelfDamage,     "%d lugares te harían %.1f o más (tope %.1f): ponte armadura o sube el tope", "%d spots would deal you %.1f or more (cap %.1f): wear armor or raise the cap") \
	X(AcxStNoSwitch,       "con Cambio de slot en Ninguno hay que tener el cristal en la mano", "with Slot switching on None the crystal has to be in your hand") \
	X(AcxWasteAmount,      "Waste", "Waste") \
	X(AcxSelf,             "Objetivo propio", "Target self") \
	X(AcxIDPredict,        "ID Predict", "ID predict") \
	X(AcxIDDelay,          "Retardo del ID Predict (ticks)", "ID predict delay (ticks)") \
	X(AcxIDPackets,        "Paquetes", "Packets") \
	X(AcxIDDamage,         "Daño del ID Predict", "ID predict damage") \
	X(TipAcxIDPredict,     "Al colocar, golpea por paquete los IDs que el servidor le va a dar al cristal (el último visto + 1, + 2...): se rompe apenas existe, sin esperar a que llegue a tu cliente.", "When placing, attacks by packet the IDs the server is about to give the crystal (last seen + 1, + 2...): it breaks as soon as it exists, without waiting for it to reach your client.") \
	X(NoteAcxIDPredict,    "Si aparece otra entidad antes, el ID no es el del cristal: más paquetes cubren más IDs. Algunos anticheats marcan golpes a IDs que no existen.", "If another entity spawns first the ID isn't the crystal's: more packets cover more IDs. Some anticheats flag attacks on IDs that don't exist.") \
	X(AcxDynamic,          "Dinámico", "Dynamic") \
	X(AcxPredictTicks,     "Ticks de predicción", "Predict ticks") \
	X(AcxVelWeight,        "Peso de velocidad", "Velocity weight") \
	X(AcxIntercept,        "Intercepto", "Intercept") \
	X(AcxRender,           "Render", "Renders") \
	X(AcxDamageText,       "Texto de daño", "Damage text") \
	X(AcxFade,             "Fade", "Fade") \
	X(AcxFadeDuration,     "Duración del fade (ticks)", "Fade duration (ticks)") \
	X(AcxFlat,             "Plano", "Flat") \
	X(AcxLerp,             "Lerp", "Lerp") \
	X(AcxSpeed,            "Velocidad del lerp", "Lerp speed") \
	X(AcxFillColor,        "Relleno", "Fill") \
	X(AcxLineColor,        "Línea", "Line") \
	X(AcxTextColor,        "Texto", "Text") \
	X(AntiReduceY,         "Bajar el Y", "Lower Y") \
	X(AntiReduceXZ,        "Desplazar el XZ", "Shift XZ") \
	X(AntiHorizontal,      "Horizontal", "Horizontal") \
	X(AntiHorVelocity,     "Contra la velocidad", "Against velocity") \
	X(AntiHorLook,         "Contra la mirada", "Against look yaw") \
	X(AntiMotionSpoof,     "Parada de movida", "Motion spoof") \
	X(AntiFeetOnly,        "Solo en el suelo", "Feet only") \
	X(ChamsRotateSpeed,    "Velocidad de giro", "Rotate speed") \
	X(ChamsBobSpeed,       "Velocidad del balanceo", "Bob speed") \
	X(ChamsBobAmount,      "Alcance del balanceo", "Bob amount") \
	X(ChamsScale,          "Escala", "Scale") \
	X(ChamsFancy,          "Brillo extra", "Extra glow") \
	X(ChamsFade,           "Fade al romperse", "Fade on break") \
	X(ChamsFadeDuration,   "Duración del fade (ticks)", "Fade duration (ticks)") \
	X(ChamsFillColor,      "Relleno", "Fill") \
	X(ChamsLineColor,      "Línea", "Line") \
	X(NotePacketFallback,  "Los paquetes de transacción siguen sin estar verificados en 1.21.111: la acción sale por las llamadas del juego (buildBlock o attack).", "Transaction packets are still unverified on 1.21.111: the action goes through the game's own calls (buildBlock or attack).") \
	X(NoteIDPredict,       "ID Predict depende de paquetes de transacción que todavía no están verificados; por ahora queda inerte.", "ID predict relies on transaction packets that are still unverified; it stays inert for now.") \
	X(NoteAirPlace,        "El soporte de obsidiana se puede poner sin un bloque al lado donde apoyarlo: solo funciona si el servidor lo permite.", "The obsidian support can go where no block is next to it: only works if the server allows it.") \
	X(NoteTerrain,         "Sin base material cerca, coloca soporte de obsidiana anclado y deja madurar la celda un tick.", "With no base material nearby it places an anchored obsidian support and lets the cell settle for a tick.")

// HoleESP y AllESP (worldesp_gatyo.h).
#define GATYO_WORLDESP_STRINGS(X) \
	X(TabAllEsp,           "AllESP", "AllESP") \
	X(SectionHoles,        "Hoyos seguros", "Safe holes") \
	X(HoleRadiusH,         "Radio horizontal", "Horizontal radius") \
	X(HoleRadiusV,         "Radio vertical", "Vertical radius") \
	X(HoleDistance,        "Distancia de dibujo", "Render distance") \
	X(HoleHeight,          "Altura", "Height") \
	X(HoleBedrock,         "Bedrock", "Bedrock") \
	X(HoleObsidian,        "Obsidiana", "Obsidian") \
	X(HoleMixed,           "Mixto", "Mixed") \
	X(TipHoleColors,       "Bedrock: todo el hoyo es de bedrock. Obsidiana: todo de obsidiana. Mixto: de los dos.", "Bedrock: the whole hole is bedrock. Obsidian: all obsidian. Mixed: both.") \
	X(AllEspRender,        "Dibujo", "Render") \
	X(AllEspBox,           "Caja", "Box") \
	X(AllEspTracer,        "Línea", "Tracer") \
	X(AllEspBoth,          "Caja y línea", "Box and tracer") \
	X(AllEspRadius,        "Radio de búsqueda", "Search radius") \
	X(AllEspYRange,        "Altura de búsqueda", "Search height") \
	X(AllEspBudget,        "Bloques por tick", "Blocks per tick") \
	X(TipAllEspBudget,     "Cuántos bloques revisa por tick. Más es más rápido para encontrar todo, pero cuesta más al teléfono.", "How many blocks it checks per tick. More finds everything faster but costs the phone more.") \
	X(AllEspMaxBoxes,      "Máximo de cajas", "Max boxes") \
	X(TipAllEspMaxBoxes,   "Solo se dibujan las más cercanas. Muchas cajas bajan los FPS.", "Only the closest ones are drawn. Many boxes lower FPS.") \
	X(AllEspFound,         "Encontrados: %d", "Found: %d") \
	X(SectionAllEspBlocks, "Bloques", "Blocks") \
	X(SectionAllEspEntities, "Entidades", "Entities") \
	X(AllEspFilter,        "Filtrar la lista", "Filter the list") \
	X(AllEspSelectedCount, "%d tipos elegidos", "%d types selected") \
	X(AllEspClear,         "Quitar todos", "Clear all") \
	X(AllEspCustom,        "Lista propia", "Custom list") \
	X(TipAllEspCustom,     "Nombres separados por coma, como dark_oak, sign. Marca todo bloque cuyo nombre contenga alguno.", "Comma-separated names, like dark_oak, sign. Marks every block whose name contains one of them.") \
	X(CatStorage,          "Almacenamiento", "Storage") \
	X(CatUtility,          "Utilidad", "Utility") \
	X(CatSpawner,          "Generadores", "Spawners") \
	X(CatPortal,           "Portales y obsidiana", "Portals and obsidian") \
	X(CatOre,              "Minerales", "Ores") \
	X(CatValuable,         "Bloques valiosos", "Valuable blocks") \
	X(CatNether,           "Nether", "Nether") \
	X(CatRedstone,         "Redstone", "Redstone") \
	X(CatLight,            "Luz", "Light") \
	X(CatNature,           "Naturaleza", "Nature") \
	X(CatWorld,            "Líquidos", "Fluids")

// Surround y Platform (surround_gatyo.h, platform_gatyo.h).
#define GATYO_SURROUND_STRINGS(X) \
	X(SurroundFloor,       "Piso", "Floor") \
	X(TipSurroundFloor,    "Pone también el bloque bajo tus pies.", "Also places the block under your feet.") \
	X(SurroundSupport,     "Soporte", "Support") \
	X(TipSurroundSupport,  "Si una pared no tiene dónde apoyarse, primero pone el bloque de abajo.", "If a wall has nothing to rest on, it places the block under it first.") \
	X(SurroundCorners,     "Diagonales", "Diagonals") \
	X(TipSurroundCorners,  "Tapa también las esquinas del anillo.", "Also covers the corners of the ring.") \
	X(SurroundNetherite,   "Netherite si no hay obsidiana", "Netherite if no obsidian") \
	X(SurroundEatStop,     "Pausa al comer", "Pause while eating") \
	X(TipSurroundEatStop,  "Cambiar de slot mientras comes corta la manzana.", "Switching slots while you eat cuts the apple.") \
	X(SurroundJump,        "Apagar al saltar", "Disable on jump") \
	X(SurroundCenter,      "Centrar", "Center") \
	X(TipSurroundCenter,   "Al encenderlo te empuja al centro del bloque, así basta un anillo de 4. Algunos servidores pueden devolverte.", "When turned on it nudges you to the center of the block so a ring of 4 is enough. Some servers may pull you back.") \
	X(SurroundCrystals,    "Romper cristales", "Break crystals") \
	X(TipSurroundCrystals, "Golpea los cristales que ocupan un hueco del surround para poder taparlo.", "Hits crystals that sit in a surround gap so it can be filled.") \
	X(SurroundDelay,       "Retardo (ticks)", "Delay (ticks)") \
	X(SurroundRender,      "Render", "Render") \
	X(SurroundFade,        "Fade", "Fade") \
	X(SurroundFill,        "Relleno", "Fill") \
	X(SurroundLine,        "Línea", "Line") \
	X(SurroundStatus,      "Estado: %s", "Status: %s") \
	X(SurroundStIdle,      "apagado", "off") \
	X(SurroundStDone,      "completo", "complete") \
	X(SurroundStPlacing,   "colocando", "placing") \
	X(SurroundStNoBlocks,  "no hay obsidiana en la hotbar", "no obsidian in the hotbar") \
	X(SurroundStBlocked,   "algo ocupa un hueco (entidad o cristal)", "something sits in a gap (entity or crystal)") \
	X(SurroundStPaused,    "en pausa mientras comes", "paused while eating") \
	X(PlatformRadius,      "Radio", "Radius") \
	X(TipPlatformRadius,   "Cuántos bloques hacia cada lado del que tienes bajo los pies.", "How many blocks to each side of the one under your feet.") \
	X(PlatformSupport,     "Soporte", "Support") \
	X(TipPlatformSupport,  "Si la plataforma no tiene dónde apoyarse, construye un camino desde el bloque sólido más cercano.", "If the platform has nothing to rest on, it builds a path from the closest solid block.") \
	X(PlatformProximity,   "Alcance del soporte", "Support reach") \
	X(PlatformStNoBlock,   "necesitas un bloque en la mano", "you need a block in your hand") \
	X(PlatformStPlacing,   "colocando", "placing") \
	X(PlatformStDone,      "completa", "complete") \
	X(PlatformStNoAnchor,  "nada donde apoyarla (prueba Soporte)", "nothing to rest it on (try Support)")

// PacketMine, AutoTrap, AutoAnchor, AutoBed y AutoCity (explosives_gatyo.h y
// los modulos que cuelgan de el).
#define GATYO_BLAST_STRINGS(X) \
	X(TabBlast,            "Explosivos", "Blasts") \
	X(PmType,              "Tipo", "Type") \
	X(PmTypeNormal,        "Normal", "Normal") \
	X(PmTypeContinue,      "Continuo", "Continue") \
	X(PmTypeInstant,       "Instantáneo", "Instant") \
	X(PmTypeRetry,         "Reintento", "Retry") \
	X(TipPmType,           "Normal rompe el bloque y termina. Continuo se queda en el bloque y lo vuelve a romper cuando reaparece. Instantáneo salta el minado. Reintento revisa si el bloque sigue ahí y repite.", "Normal breaks the block and stops. Continue stays on the block and breaks it again when it reappears. Instant skips the mining time. Retry checks whether the block is still there and repeats.") \
	X(PmSpeed,             "Velocidad", "Speed") \
	X(TipPmSpeed,          "Multiplica el progreso de cada tick. Más de 1 puede hacer que el servidor rechace el golpe.", "Multiplies each tick's progress. Above 1 the server may reject the break.") \
	X(PmRange,             "Alcance", "Range") \
	X(TipPmRange,          "Distancia máxima al bloque; más lejos se pausa.", "Farthest distance to the block; beyond it the mining pauses.") \
	X(PmDelay,             "Retardo del golpe (ticks)", "Break delay (ticks)") \
	X(TipPmDelay,          "Ticks de espera con el progreso completo antes del golpe final.", "Ticks to wait at full progress before the final break.") \
	X(PmContinueReset,     "Reinicio", "Reset") \
	X(TipPmContinueReset,  "Progreso con el que arranca cada vuelta de Continuo y Reintento. 1 rompe al instante.", "Progress each Continue and Retry round starts at. 1 breaks at once.") \
	X(PmContinueDelay,     "Espera (continuo)", "Wait (continue)") \
	X(PmRetryDelay,        "Revisar tras (ticks)", "Check after (ticks)") \
	X(TipPmRetryDelay,     "Ticks que se espera tras el golpe para ver si el bloque se fue.", "Ticks to wait after the break to see whether the block is gone.") \
	X(PmMultitask,         "Multitarea", "Multitask") \
	X(PmMtNormal,          "Normal (pausa al comer)", "Normal (pause while eating)") \
	X(PmMtStrict,          "Estricto (reinicia)", "Strict (resets)") \
	X(PmMtNone,            "Ninguna", "None") \
	X(TipPmMultitask,      "Qué hacer si comes o usas un item mientras se mina.", "What to do if you eat or use an item while mining.") \
	X(PmStIdle,            "sin bloque", "no block") \
	X(PmStMining,          "minando", "mining") \
	X(PmStWaiting,         "esperando", "waiting") \
	X(PmStPaused,          "en pausa mientras comes", "paused while eating") \
	X(PmStRange,           "fuera de alcance", "out of range") \
	X(PmStUnbreakable,     "no se puede romper (bedrock o sin herramienta)", "can't be broken (bedrock or no tool)") \
	X(PmStDone,            "listo", "done") \
	X(AutoTrapRange,       "Rango de objetivos", "Target range") \
	X(AutoTrapTargets,     "Objetivos a la vez", "Targets at once") \
	X(TipAutoTrapTargets,  "A cuántos jugadores encierra al mismo tiempo, los más cercanos primero.", "How many players it traps at once, closest first.") \
	X(TipAutoTrapHeight,   "Cuántas capas de pared ponen alrededor del jugador, desde sus pies.", "How many wall layers go around the player, counted from their feet.") \
	X(TipAutoTrapRoof,     "Cierra la tapa sobre su cabeza (con su anillo de apoyo).", "Closes the lid over their head (with its supporting ring).") \
	X(TipAutoTrapFloor,    "Pone también un bloque bajo sus pies si hay aire.", "Also places a block under their feet if there is air.") \
	X(TipAutoTrapCorners,  "Cierra las diagonales del anillo. Cuesta más bloques.", "Closes the ring's diagonals. Costs more blocks.") \
	X(TipAutoTrapSupport,  "Si una pared no tiene dónde apoyarse, primero pone el bloque de abajo.", "If a wall has nothing to rest on, it places the block below first.") \
	X(AtStNoTarget,        "sin jugadores en alcance", "no players in range") \
	X(BlastTargetRange,    "Rango de objetivos", "Target range") \
	X(BlastPlaceRange,     "Rango de colocación", "Place range") \
	X(BlastProximity,      "Cercanía", "Proximity") \
	X(TipBlastProximity,   "Cuántos bloques alrededor del rival se revisan.", "How many blocks around the target are checked.") \
	X(BlastEnemyDamage,    "Daño mínimo al rival", "Min enemy damage") \
	X(TipBlastEnemyDamage, "No coloca si la explosión le hace menos que esto.", "Won't place if the blast deals less than this.") \
	X(BlastSelfDamage,     "Daño máximo propio", "Max self damage") \
	X(TipBlastSelfDamage,  "No coloca si la explosión te hace más que esto, ni si te mataría.", "Won't place if the blast deals you more than this, or if it would kill you.") \
	X(BlastPriority,       "Prioridad", "Priority") \
	X(BlastPriDamage,      "Daño", "Damage") \
	X(BlastPriDistance,    "Distancia", "Distance") \
	X(BlastColors,         "Color de explosivos", "Blast color") \
	X(TipAutoAnchor,       "Solo explota fuera del Nether. Necesita anchors y glowstone en la hotbar.", "Only explodes outside the Nether. Needs anchors and glowstone in the hotbar.") \
	X(TipAutoBed,          "Solo explota en el Nether y el End. Necesita camas en la hotbar.", "Only explodes in the Nether and the End. Needs beds in the hotbar.") \
	X(TipAbRotate,         "Apunta el yaw un tick antes de colocar para que la cama salga hacia donde toca. Sin esto la cabeza queda donde caiga.", "Aims the yaw one tick before placing so the bed faces the right way. Without it the head lands wherever.") \
	X(AaStNether,          "los anchors no explotan en el Nether", "anchors don't explode in the Nether") \
	X(AaStNoAnchor,        "no hay anchors en la hotbar", "no anchors in the hotbar") \
	X(AaStNoGlowstone,     "no hay glowstone en la hotbar", "no glowstone in the hotbar") \
	X(AaStNoSpot,          "sin lugar válido junto al rival", "no valid spot next to the target") \
	X(AaStSelfDamage,      "%d lugares te harían más de %.1f: ponte armadura o sube el tope", "%d spots would deal you more than %.1f: wear armor or raise the cap") \
	X(AaStWorking,         "trabajando", "working") \
	X(AbStOverworld,       "las camas no explotan en el Overworld", "beds don't explode in the Overworld") \
	X(AbStNoBed,           "no hay camas en la hotbar", "no beds in the hotbar") \
	X(AbStNoSpot,          "sin lugar válido junto al rival", "no valid spot next to the target") \
	X(AbStAiming,          "apuntando el yaw de la cama", "aiming the bed's yaw") \
	X(CtRange,             "Rango del rival", "Target range") \
	X(CtReach,             "Alcance al bloque", "Block reach") \
	X(TipCtReach,          "Distancia máxima al bloque que se rompe.", "Farthest distance to the block it breaks.") \
	X(CtMode,              "Explosivo", "Explosive") \
	X(CtModeAuto,          "Auto", "Auto") \
	X(CtModeCrystal,       "Cristal", "Crystal") \
	X(CtModeAnchor,        "Anchor", "Anchor") \
	X(CtModeBed,           "Cama", "Bed") \
	X(TipCtMode,           "Auto prueba cristal, anchor y cama con lo que haya en la hotbar y lo que explote en la dimensión.", "Auto tries crystal, anchor and bed with what is in the hotbar and what explodes in the dimension.") \
	X(CtEnclosed,          "Solo si está encerrado", "Only when enclosed") \
	X(TipCtEnclosed,       "Actúa solo con rivales rodeados de bloques por los cuatro lados.", "Only acts on targets with a block on all four sides.") \
	X(CtBurrow,            "Romper su burrow", "Break their burrow") \
	X(TipCtBurrow,         "Si el rival está dentro de un bloque, rompe ese bloque primero.", "If the target is inside a block, it breaks that block first.") \
	X(CtPlaceAt,           "Poner el cristal al (%)", "Place crystal at (%)") \
	X(TipCtPlaceAt,        "Progreso del minado al que se pone el cristal sobre el bloque. 0 lo pone al empezar.", "Mining progress at which the crystal goes on top of the block. 0 places it at the start.") \
	X(CtHit,               "Golpear el cristal", "Hit the crystal") \
	X(TipCtHit,            "Golpea el cristal apenas cae el bloque, si el daño pasa el mínimo.", "Hits the crystal as soon as the block falls, if the damage passes the minimum.") \
	X(CtStNotEnclosed,     "el rival no está encerrado", "the target isn't enclosed") \
	X(CtStNoCandidate,     "ningún bloque cumple el daño o el alcance", "no block meets the damage or reach") \
	X(CtStMining,          "minando (%d%%)", "mining (%d%%)") \
	X(CtStExplosive,       "rematando", "finishing") \
	X(CtStDone,            "listo", "done") \
	X(CtStNoItems,         "faltan items en la hotbar (cristal, anchor y glowstone, o cama)", "items missing in the hotbar (crystal, anchor and glowstone, or bed)") \
	X(AaStNoDetonator,     "falta un item que no sea bloque para detonar (espada, herramienta o un slot vacío)", "needs a non-block item to detonate (sword, tool or an empty slot)") \
	X(AaStRejected,        "el servidor no acepta la carga; se prueba en otro lugar", "the server rejects the charge; trying another spot") \
	X(FxStyle,             "Estilo del render", "Render style") \
	X(FxSlide,             "Deslizar", "Slide") \
	X(TipFxSlide,          "La marca se desliza de un lugar al siguiente en vez de saltar.", "The mark glides from one spot to the next instead of jumping.") \
	X(FxSlideSpeed,        "Velocidad del deslizamiento", "Slide speed") \
	X(FxText,              "Texto", "Text") \
	X(TipFxText,           "Muestra el daño al rival, el tuyo, las cargas y el progreso.", "Shows the damage to the target, yours, the charges and the progress.") \
	X(FxTextColor,         "Color del texto", "Text color") \
	X(FxPulse,             "Pulso", "Pulse") \
	X(TipFxPulse,          "El relleno late suavemente; lo que se coloca en este tick late más fuerte.", "The fill pulses softly; whatever is placed this tick pulses harder.") \
	X(FxShaded,            "Sombreado", "Shading") \
	X(TipFxShaded,         "Sombrea las caras como un bloque: arriba claro, abajo oscuro.", "Shades the faces like a block: light on top, dark below.") \
	X(FxShockwave,         "Onda al explotar", "Shockwave") \
	X(TipFxShockwave,      "Un anillo que se abre, un destello y chispas cuando algo explota o se rompe.", "An expanding ring, a flash and sparks when something explodes or breaks.") \
	X(PmColorStart,        "Color al empezar", "Start color") \
	X(PmColorEnd,          "Color al terminar", "End color")

// Charms (charms_gatyo.h).
#define GATYO_CHARMS_STRINGS(X) \
	X(CharmsSelf,          "Incluirte", "Include yourself") \
	X(TipCharmsSelf,       "También tus pops y tu muerte (en primera persona el fantasma queda alrededor de la cámara).", "Your own pops and death too (in first person the ghost surrounds the camera).") \
	X(CharmsFriends,       "Incluir amigos", "Include friends") \
	X(CharmsRainbow,       "Arcoíris", "Rainbow") \
	X(CharmsPop,           "Pop (tótem)", "Pop (totem)") \
	X(TipCharmsPop,        "Cuando alguien usa un tótem queda un fantasma con su forma que sube y se desvanece, como el PopChams de GatoClient.", "When someone pops a totem, a ghost of them rises and fades, like GatoClient's PopChams.") \
	X(CharmsDeath,         "Muerte", "Death") \
	X(TipCharmsDeath,      "Un efecto donde muere un jugador, como el DeathEffect de GatoClient.", "An effect where a player dies, like GatoClient's DeathEffect.") \
	X(CharmsHit,           "Partículas de golpe", "Hit particles") \
	X(TipCharmsHit,        "Partículas que saltan del objetivo hacia ti cuando le pegas (a mano o con las auras).", "Particles that burst from the target toward you when you hit it (by hand or with the auras).") \
	X(CharmsDuration,      "Duración (s)", "Duration (s)") \
	X(CharmsRise,          "Subida (bloques)", "Rise (blocks)") \
	X(CharmsExpand,        "Expansión", "Expand") \
	X(CharmsStyle,         "Estilo", "Style") \
	X(CharmsSoul,          "Alma", "Soul") \
	X(CharmsLightning,     "Rayo", "Lightning") \
	X(CharmsBurst,         "Estallido", "Burst") \
	X(CharmsHelix,         "Hélice", "Helix") \
	X(CharmsNova,          "Nova", "Nova") \
	X(CharmsCubes,         "Cubos", "Cubes") \
	X(CharmsSparks,        "Chispas", "Sparks") \
	X(CharmsRing,          "Anillo", "Ring") \
	X(CharmsSize,          "Tamaño", "Size") \
	X(CharmsCount,         "Cantidad", "Count") \
	X(CharmsSpeed,         "Velocidad", "Speed") \
	X(CharmsDamageOnly,    "Solo golpes con daño", "Only damaging hits") \
	X(TipCharmsDamageOnly, "Ignora los golpes mientras el objetivo sigue invulnerable: las auras pegan más seguido de lo que hacen daño.", "Skips hits while the target is still invulnerable: the auras hit more often than they deal damage.") \
	X(CharmsMobs,          "También criaturas", "Mobs too") \
	X(CharmsTest,          "Probar", "Preview") \
	X(TipCharmsTest,       "Muestra los efectos encendidos delante de ti.", "Shows the enabled effects in front of you.")

// +999 Aura, Switch y tridente de las auras, AutoHotbar, Nametags y las frases
// propias del Chat.
#define GATYO_EXTRA_STRINGS(X) \
	X(TabPlus999,          "+999 Aura", "+999 Aura") \
        X(TabGatoAuraX,        "GatoAuraX", "GatoAuraX") \
	X(TipP9Rotation,       "Silent solo cambia lo que recibe el servidor; desde Strafe también giran tu cabeza y tu cuerpo. AirHvH Pro, Adaptive, Apex, Spectre y Aegis predicen el movimiento del rival.", "Silent only changes what the server receives; from Strafe on your head and body turn too. AirHvH Pro, Adaptive, Apex, Spectre and Aegis predict the target's movement.") \
	X(TipP9VertOffset,     "Solo lo usa AirHvH Pro: sube o baja el punto al que apunta.", "Only AirHvH Pro uses it: raises or lowers the aim point.") \
	X(AuraSwitch,          "Cambio de arma", "Weapon switch") \
	X(AuraSwitchFull,      "Completo", "Full") \
	X(AuraSwitchSilent,    "Silencioso", "Silent") \
	X(TipAuraSwitch,       "Pone la mejor arma de la hotbar antes de pegar. Completo la deja en la mano; Silencioso vuelve al slot que tenías después del golpe.", "Puts the best hotbar weapon in your hand before hitting. Full leaves it there; Silent goes back to your slot after the hit.") \
	X(AuraRainMode,        "Modo lluvia", "Rain mode") \
	X(TipAuraRainMode,     "Si está lloviendo y el rival tiene el cielo abierto encima, pega con el tridente (Empalamiento hace más daño bajo la lluvia). Lee el clima real del mundo.", "If it is raining and the target has open sky above, hits with the trident (Impaling does more damage in the rain). Reads the world's real weather.") \
	X(AuraAutoTrident,     "Tridente en el agua", "Auto trident") \
	X(TipAuraAutoTrident,  "Si el rival está en el agua, pega con el tridente.", "If the target is in water, hits with the trident.") \
	X(AuraMoveCamera,      "Girar la cámara", "Turn the camera") \
	X(AuraHurttime,        "Respetar invulnerabilidad", "Hurttime check") \
	X(AuraNoSwing,         "Sin animación de golpe", "No swing") \
	X(AuraTargetVisualize, "Marcar objetivo", "Target visualize") \
	X(TipP9TargetVisualize, "Un anillo que sube y baja alrededor del objetivo.", "A ring that moves up and down around the target.") \
	X(AhDelay,             "Espera entre cambios (ticks)", "Delay between swaps (ticks)") \
	X(AhSlot,              "Slot", "Slot") \
	X(TipAutoHotbar,       "Marca los items que quieres y en qué slot de la hotbar van. Si dos piden el mismo slot gana el de más arriba.", "Pick the items you want and which hotbar slot they go to. If two ask for the same slot, the higher one wins.") \
	X(AhSword,             "Espada", "Sword") \
	X(AhPickaxe,           "Pico", "Pickaxe") \
	X(AhObsidian,          "Obsidiana", "Obsidian") \
	X(AhCrystal,           "Cristales", "Crystals") \
	X(AhPotion,            "Pociones de fuerza", "Strength potions") \
	X(AhHarming,           "Pociones de daño", "Harming potions") \
	X(AhBed,               "Camas", "Beds") \
	X(AhAnvil,             "Yunques", "Anvils") \
	X(AhTnt,               "TNT", "TNT") \
	X(AhGapple,            "Manzanas doradas", "Golden apples") \
	X(AhNetherite,         "Bloques de netherite", "Netherite blocks") \
	X(AhPiston,            "Pistones", "Pistons") \
	X(AhRedstone,          "Bloques de redstone", "Redstone blocks") \
	X(AhGlowstone,         "Glowstone", "Glowstone") \
	X(AhAnchor,            "Respawn anchors", "Respawn anchors") \
	X(AhPearl,             "Perlas", "Pearls") \
	X(AhTotem,             "Tótems", "Totems") \
	X(AhXp,                "Botellas de experiencia", "XP bottles") \
	X(NtMode,              "Estilo", "Style") \
	X(NtModeNone,          "Solo fondo", "Background only") \
	X(NtModeUnderline,     "Subrayado", "Underline") \
	X(NtModeOutline,       "Contorno", "Outline") \
	X(NtOpacity,           "Opacidad del fondo", "Background opacity") \
	X(NtTextSize,          "Tamaño del texto", "Text size") \
	X(NtArmor,             "Armadura e items", "Armor and items") \
	X(TipNtArmor,          "Arriba del nombre: segunda mano, armadura y el item de la mano, con su cantidad.", "Above the name: offhand, armor and the held item, with its count.") \
	X(NtSelf,              "El tuyo", "Yours") \
	X(TipNtSelf,           "Tu propio nametag, solo en tercera persona.", "Your own nametag, only in third person.") \
	X(NtDynamic,           "Tamaño por distancia", "Dynamic size") \
	X(TipNtDynamic,        "Más grande de cerca y más chico de lejos.", "Bigger up close, smaller far away.") \
	X(NtHealth,            "Mostrar vida", "Show health") \
	X(NtColoredNames,      "Colores del servidor", "Server colors") \
	X(TipNtColoredNames,   "El nombre con los colores que le pone el servidor en lugar de blanco.", "The name with the server's colors instead of white.") \
	X(NtRectColor,         "Color del borde", "Border color") \
	X(ChatBeforeTitle,     "Frases antes del mensaje", "Phrases before the message") \
	X(ChatAfterTitle,      "Frases después del mensaje", "Phrases after the message") \
	X(ChatCustomRandom,    "Frase al azar", "Random phrase") \
	X(TipChatCustomRandom, "Elige una frase al azar de cada lista. Apagado, las usa en orden: una distinta en cada mensaje.", "Picks a random phrase from each list. When off they're used in order: a different one each message.") \
	X(ChatSymbols,         "Toca un símbolo para agregarlo a la lista:", "Tap a symbol to add it to the list:") \
	X(VmMainHand,          "Mano principal", "Main hand") \
	X(VmOffHand,           "Segunda mano", "Offhand") \
	X(VmPosition,          "Posición X/Y/Z", "Position X/Y/Z") \
	X(TipVmPosition,       "X: derecha e izquierda. Y: arriba y abajo. Z: hacia la cámara o lejos de ella.", "X: right and left. Y: up and down. Z: toward or away from the camera.") \
	X(VmRotation,          "Giro X/Y/Z (grados)", "Rotation X/Y/Z (degrees)") \
	X(VmScale,             "Tamaño X/Y/Z", "Scale X/Y/Z") \
	X(TipVmScale,          "1 es el tamaño normal; un valor negativo lo espeja.", "1 is the normal size; a negative value mirrors it.") \
	X(VmReset,             "Restablecer", "Reset") \
	X(VmCopyToOff,         "Copiar a la segunda mano", "Copy to offhand") \
	X(SwingTicks,          "Duración del golpe (ticks)", "Swing duration (ticks)") \
	X(TipSwingTicks,       "Cuántos ticks dura la animación al pegar o picar. 6 es la normal: más alto es más lento, más bajo más rápido.", "How many ticks the hit or mining animation lasts. 6 is normal: higher is slower, lower is faster.")

enum StrId {
#define GATYO_STR_ENUM(id, es, en) S_##id,
	GATYO_STRINGS(GATYO_STR_ENUM)
	GATYO_CRYSTAL_STRINGS(GATYO_STR_ENUM)
	GATYO_WORLDESP_STRINGS(GATYO_STR_ENUM)
	GATYO_SURROUND_STRINGS(GATYO_STR_ENUM)
	GATYO_BLAST_STRINGS(GATYO_STR_ENUM)
	GATYO_CHARMS_STRINGS(GATYO_STR_ENUM)
	GATYO_EXTRA_STRINGS(GATYO_STR_ENUM)
#undef GATYO_STR_ENUM
	S_COUNT
};

static const char* const kStringsEs[S_COUNT] = {
#define GATYO_STR_ES(id, es, en) es,
	GATYO_STRINGS(GATYO_STR_ES)
	GATYO_CRYSTAL_STRINGS(GATYO_STR_ES)
	GATYO_WORLDESP_STRINGS(GATYO_STR_ES)
	GATYO_SURROUND_STRINGS(GATYO_STR_ES)
	GATYO_BLAST_STRINGS(GATYO_STR_ES)
	GATYO_CHARMS_STRINGS(GATYO_STR_ES)
	GATYO_EXTRA_STRINGS(GATYO_STR_ES)
#undef GATYO_STR_ES
};

static const char* const kStringsEn[S_COUNT] = {
#define GATYO_STR_EN(id, es, en) en,
	GATYO_STRINGS(GATYO_STR_EN)
	GATYO_CRYSTAL_STRINGS(GATYO_STR_EN)
	GATYO_WORLDESP_STRINGS(GATYO_STR_EN)
	GATYO_SURROUND_STRINGS(GATYO_STR_EN)
	GATYO_BLAST_STRINGS(GATYO_STR_EN)
	GATYO_CHARMS_STRINGS(GATYO_STR_EN)
	GATYO_EXTRA_STRINGS(GATYO_STR_EN)
#undef GATYO_STR_EN
};

inline const char* T(StrId id) {
    return kStringsEn[id];
}

// Etiqueta para widgets: texto traducido con un ID estable ("texto###sN"),
// asi cambiar de idioma no reinicia el estado de pestañas y combos.
const char* TL(StrId id) {
	static char ring[64][192];
	static int slot = 0;
	char* buf = ring[slot];
	slot = (slot + 1) % 64;
	snprintf(buf, sizeof(ring[0]), "%s###s%d", T(id), (int)id);
	return buf;
}

// Formatea una cadena traducida con argumentos (para notificaciones y textos).
// Recibe int y no StrId: va_start no admite un parametro que se promociona.
std::string TF(int id, ...) {
	char buf[256];
	va_list args;
	va_start(args, id);
	vsnprintf(buf, sizeof(buf), T((StrId)id), args);
	va_end(args);
	return buf;
}

// ---------------------------------------------------------------------------
// Registro de modulos: cada interruptor del cliente con su variable, pagina,
// nombre y descripcion. Alimenta el menu, el buscador, los favoritos, los
// keybinds y la lista de modulos activos. La clave de config es el nombre de
// la variable.
// ---------------------------------------------------------------------------
enum ModuleFlags {
	MF_NONE  = 0,
	MF_NOLAN = 1 << 0,  // se oculta cuando hay anti-cheat (isLANGame)
	MF_XRAY  = 1 << 1,  // al cambiar hay que reconstruir los chunks
	MF_LIST  = 1 << 2,  // aparece en la lista de modulos activos del HUD
};

#define GATYO_MODULES(X) \
	X(alwaysSprinting,    PAGE_MOVEMENT, MF_NOLAN | MF_LIST, "Correr siempre", "Always sprint", "Mantiene el sprint activo sin tocar el botón de correr.", "Keeps you sprinting without holding the sprint button.") \
	X(noSlowDown,         PAGE_MOVEMENT, MF_NOLAN | MF_LIST, "Sin ralentización", "No slowdown", "Comer, usar el escudo o tensar el arco ya no te frena.", "Eating, blocking or drawing a bow no longer slows you down.") \
	X(offSlowdownTrigger, PAGE_MOVEMENT, MF_NOLAN | MF_LIST, "Sin telarañas", "No cobweb", "Las telarañas y bloques parecidos ya no te frenan.", "Cobwebs and similar blocks no longer slow you down.") \
	X(noJumpDelay,        PAGE_MOVEMENT, MF_NOLAN | MF_LIST, "Salto sin espera", "No jump delay", "Quita la pausa entre saltos seguidos.", "Removes the pause between consecutive jumps.") \
	X(fastFall,           PAGE_MOVEMENT, MF_NOLAN | MF_LIST, "Caída rápida", "Fast fall", "Caes más rápido al dejar un borde.", "You fall faster after leaving a ledge.") \
	X(step,               PAGE_MOVEMENT, MF_NOLAN | MF_LIST, "Subir bloques", "Step", "Subes bloques completos caminando, sin saltar.", "Walk up full blocks without jumping.") \
	X(ladderFly,          PAGE_MOVEMENT, MF_NOLAN | MF_LIST, "Vuelo en escaleras", "Ladder fly", "Subes escaleras y enredaderas a gran velocidad.", "Climb ladders and vines at high speed.") \
	X(noclip,             PAGE_MOVEMENT, MF_NOLAN | MF_LIST, "Noclip", "Noclip", "Atraviesas bloques. Combínalo con vuelo para no caer.", "Move through blocks. Combine it with flight to avoid falling.") \
	X(creativeFly,        PAGE_MOVEMENT, MF_NOLAN | MF_LIST, "Vuelo creativo", "Creative fly", "Te permite volar como en modo creativo.", "Lets you fly like in creative mode.") \
	X(forceCreativeFly,   PAGE_MOVEMENT, MF_NOLAN | MF_LIST, "Forzar vuelo creativo", "Force creative fly", "Mantiene el vuelo aunque el servidor intente quitarlo.", "Keeps flight on even if the server tries to remove it.") \
	X(offWaterTrigger,    PAGE_MOVEMENT, MF_NOLAN | MF_LIST, "Sin agua", "No water", "El agua deja de frenarte y de empujarte.", "Water no longer slows or pushes you.") \
	X(strafe,             PAGE_MOVEMENT, MF_NOLAN | MF_LIST, "Strafe", "Strafe", "Cambias de dirección en el aire sin perder impulso.", "Change direction mid-air without losing momentum.") \
	X(offDrown,           PAGE_MOVEMENT, MF_LIST,            "Sin ahogo", "No drowning", "Evita el daño por ahogo en agua y lava.", "Prevents drowning damage in water and lava.") \
	X(damageFly,          PAGE_MOVEMENT, MF_LIST,            "Vuelo por daño", "Damage fly", "Te impulsa al recibir daño. Corre para controlarlo.", "Boosts you when you take damage. Sprint to control it.") \
	X(gatoFly,            PAGE_MOVEMENT, MF_NOLAN | MF_LIST, "Fly", "Fly", "Vuelo de GatoClient. El joystick te mueve; salta para subir y toca agacharse para bajar (otro toque lo para).", "GatoClient flight. The joystick moves you; jump to rise and tap sneak to descend (tap again to stop).") \
	X(bypassFly,          PAGE_MOVEMENT, MF_NOLAN | MF_LIST, "BypassFly", "BypassFly", "Vuelo de GatoClient con fase de bypass al subir mientras te mueves. Mismos controles que Fly.", "GatoClient flight with a bypass phase while rising and moving. Same controls as Fly.") \
	X(flyLookControl,     PAGE_MOVEMENT, MF_NONE,            "Subir y bajar mirando", "Rise and descend by looking", "Además de los botones, mirar hacia arriba o abajo sube o baja. Sin conexión a un servidor siempre está activo.", "Besides the buttons, looking up or down rises or descends. Always on when not connected to a server.") \
	X(flyDynamic,         PAGE_MOVEMENT, MF_NONE,            "Velocidad dinámica", "Dynamic speed", "Al subir usa las velocidades dinámicas en lugar de las normales.", "Uses the dynamic speeds instead of the normal ones while rising.") \
	X(flyAntiKick,        PAGE_MOVEMENT, MF_NONE,            "Anti-expulsión", "Anti-kick", "Oscila un poco en el aire cuando estás quieto para que el servidor no te expulse por volar.", "Bobs slightly in the air while idle so the server doesn't kick you for flying.") \
	X(killAura,           PAGE_COMBAT,   MF_LIST,            "KillAura", "KillAura", "Ataca automáticamente a los jugadores dentro del alcance.", "Automatically attacks players within range.") \
	X(gatoAuraX,          PAGE_COMBAT,   MF_LIST,            "Aura", "Aura", "Aura module with configurable rotation modes for nearby targets.", "Aura module with configurable rotation modes for nearby targets.") \
	X(gaxHurttime,        PAGE_COMBAT,   MF_NONE,            "Respetar invulnerabilidad", "Hurttime check", "No golpea mientras el objetivo sigue invulnerable por el golpe anterior.", "Doesn't hit while the target is still invulnerable from the last hit.") \
	X(gaxAttackMobs,      PAGE_COMBAT,   MF_NONE,            "Atacar mobs", "Attack mobs", "También ataca a los mobs dentro del alcance.", "Also attacks mobs within range.") \
	X(gaxRandomizeHit,    PAGE_COMBAT,   MF_NONE,            "Golpes aleatorios", "Randomize hit", "Usa la probabilidad de golpe para saltarse algunos ataques.", "Uses the hit chance to skip some attacks.") \
	X(gaxTargetVisualize, PAGE_COMBAT,   MF_NONE,            "Marcar objetivo", "Target visualize", "Dibuja la caja del objetivo actual.", "Draws the current target's box.") \
	X(gaxNoSwing,         PAGE_COMBAT,   MF_NONE,            "Sin animación de golpe", "No swing", "Ataca sin mover el brazo.", "Attacks without swinging the arm.") \
	X(gaxMoveCamera,      PAGE_COMBAT,   MF_NONE,            "Girar la cámara", "Turn the camera", "Además de la cabeza y de lo que recibe el servidor, gira tu cámara hacia el objetivo, como en GatoClient.", "Besides your head and what the server receives, turns your camera toward the target, like GatoClient.") \
	X(offhand,            PAGE_COMBAT,   MF_LIST,            "Offhand", "Offhand", "Mantiene un tótem o un escudo en la segunda mano, moviéndolo desde el inventario.", "Keeps a totem or a shield in your offhand, moving it from your inventory.") \
	X(offhandSmart,       PAGE_COMBAT,   MF_NONE,            "Modo inteligente", "Smart mode", "Escudo con vida alta y tótem con vida baja.", "Shield at high health, totem at low health.") \
	X(offhandSurroundOnly, PAGE_COMBAT,  MF_NONE,            "Escudo solo rodeado", "Shield only when surrounded", "Solo pone el escudo si los cuatro bloques alrededor de tus pies son sólidos.", "Only uses the shield if the four blocks around your feet are solid.") \
	X(popCounter,         PAGE_COMBAT,   MF_LIST,            "PopCounter", "PopCounter", "Cuenta los tótems que usa cada jugador y lo avisa en tu chat, como el PopCounter de GatoClient. También avisa cuántos usó al morir.", "Counts the totems each player uses and tells you in your chat, like GatoClient's PopCounter. It also tells you how many they used when they die.") \
	X(popCountSelf,       PAGE_COMBAT,   MF_NONE,            "Contar los tuyos", "Track self", "También avisa cuando tú usas un tótem.", "Also tells you when you use a totem.") \
	X(popCountFriends,    PAGE_COMBAT,   MF_NONE,            "Contar amigos", "Track friends", "También avisa cuando un amigo usa un tótem.", "Also tells you when a friend uses a totem.") \
	X(popSendPop,         PAGE_COMBAT,   MF_NONE,            "Mensaje al popear", "Send pop message", "Escribe en el chat del servidor cuando un enemigo usa un tótem, con uno de tus mensajes.", "Writes in the server chat when an enemy uses a totem, with one of your messages.") \
	X(popSendDeath,       PAGE_COMBAT,   MF_NONE,            "Mensaje al morir", "Send death message", "Escribe en el chat del servidor cuántos tótems usó un enemigo al morir.", "Writes in the server chat how many totems an enemy used when they die.") \
	X(popRandomMessage,   PAGE_COMBAT,   MF_NONE,            "Mensajes al azar", "Random messages", "Elige un mensaje al azar de la lista. Apagado, los usa en orden.", "Picks a random message from the list. When off, they're used in order.") \
	X(useGeyserCooldown,  PAGE_COMBAT,   MF_NONE,           "Espera de Geyser", "Geyser cooldown", "Sincroniza los golpes con la recarga de ataque de los servidores Geyser.", "Syncs hits with the attack cooldown used by Geyser servers.") \
	X(hitBox,             PAGE_COMBAT,   MF_LIST,            "HitBox", "HitBox", "Agranda la caja de impacto de los jugadores para acertar más fácil.", "Enlarges players' hitboxes so they are easier to hit.") \
	X(swing,              PAGE_COMBAT,   MF_NONE,            "Animación de golpe", "Swing", "Muestra la animación del brazo al atacar.", "Plays the arm swing animation when attacking.") \
	X(rotations,          PAGE_COMBAT,   MF_NONE,            "Rotaciones", "Rotations", "Gira la cabeza y el cuerpo hacia el objetivo.", "Turns your head and body toward the target.") \
	X(targetLock,         PAGE_COMBAT,   MF_NONE,            "Fijar objetivo", "Target lock", "Mueve tu cámara para seguir al objetivo.", "Moves your camera to follow the target.") \
	X(hurtCheck,          PAGE_COMBAT,   MF_NONE,            "Respetar invulnerabilidad", "Hurt check", "No ataca mientras el objetivo sigue invulnerable por el golpe anterior.", "Skips attacks while the target is still invulnerable from the last hit.") \
	X(emulateNativeAttack,PAGE_COMBAT,   MF_NONE,            "Simular ataque nativo", "Simulate native attack", "Ataca como si tocaras la pantalla. Se recomienda activar el toque dividido.", "Attacks as if you tapped the screen. Split touch is recommended.") \
	X(mobAura,            PAGE_COMBAT,   MF_LIST,            "MobAura", "MobAura", "Ataca automáticamente a las criaturas cercanas.", "Automatically attacks nearby mobs.") \
	X(killItems,          PAGE_COMBAT,   MF_LIST,            "Destruir objetos cercanos", "Kill nearby items", "Golpea los objetos tirados en el suelo a tu alrededor.", "Hits dropped items lying around you.") \
	X(antiFireball,       PAGE_COMBAT,   MF_LIST,            "Anti bola de fuego", "Anti fireball", "Devuelve las bolas de fuego que se acercan.", "Deflects incoming fireballs.") \
	X(autoClicker,        PAGE_COMBAT,   MF_LIST,            "Autoclic", "Auto clicker", "Ataca o rompe una y otra vez con el retraso elegido.", "Attacks or breaks repeatedly with the chosen delay.") \
	X(antiKnockback,      PAGE_COMBAT,   MF_NOLAN | MF_LIST, "Anti empuje", "Anti knockback", "Anula el retroceso al recibir golpes.", "Cancels knockback when you get hit.") \
	X(clickAutoMine,      PAGE_BUILDING, MF_LIST,            "Minado con un toque", "One-tap auto mine", "Mina el bloque completo con un solo toque.", "Mines the whole block with a single tap.") \
	X(fastBridge,         PAGE_BUILDING, MF_LIST,            "Construcción automática", "Auto build", "Coloca bloques sin parar mientras mantienes el botón de construir.", "Keeps placing blocks while you hold the build button.") \
	X(blockReach,         PAGE_BUILDING, MF_LIST,            "Alcance creativo", "Creative block reach", "Usa el alcance de colocación del modo creativo.", "Uses creative mode block placement reach.") \
	X(antiBot,            PAGE_PLAYERS,  MF_NONE,            "Anti bot", "Anti bot", "Detecta jugadores falsos del servidor y los ignora en la lista, el ESP y el aura.", "Detects fake server players and ignores them in the list, the ESP and the aura.") \
	X(fakePlayer,         PAGE_PLAYERS,  MF_LIST,            "Jugador falso", "Fake player", "Agrega un jugador de prueba con física, vida, armadura y tótems que solo existe en tu cliente, como el FakePlayer de GatoClient.", "Adds a test player with physics, health, armor and totems that only exists on your client, like GatoClient's FakePlayer.") \
	X(fakePlayerGapples,  PAGE_PLAYERS,  MF_NONE,            "Come manzanas doradas", "Eats golden apples", "Con poca vida come una manzana dorada: absorción y regeneración, como un jugador.", "At low health it eats a golden apple: absorption and regeneration, like a player.") \
	X(fakePlayerMove,     PAGE_PLAYERS,  MF_NONE,            "Caminar en círculo", "Walk in circles", "El jugador falso da vueltas alrededor de donde apareció.", "The fake player walks around where it appeared.") \
	X(fakePlayerCombat,   PAGE_PLAYERS,  MF_NONE,            "Pelea simulada", "Simulated fight", "Recibe golpes tuyos cada poco, con el arma que tengas en la mano: usa sus tótems, muere y reaparece.", "Takes hits from you every so often, with the weapon in your hand: uses its totems, dies and respawns.") \
	X(fakePlayerNoKnockback, PAGE_PLAYERS, MF_NONE,          "Sin empuje", "No knockback", "Los golpes y las explosiones no lo mueven, como el FakePlayer de GatoClient: se queda en su sitio para probar cristales y auras.", "Hits and explosions don't move it, like GatoClient's FakePlayer: it stays put to test crystals and auras.") \
	X(fakePlayerInfinite, PAGE_PLAYERS,  MF_NONE,            "Vida infinita", "Infinite health", "Nunca muere: cada golpe mortal le hace usar un tótem que no se gasta y vuelve con la vida llena, como en GatoClient. El contador de pops los cuenta igual.", "Never dies: every lethal hit pops a totem that never runs out and it comes back at full health, like in GatoClient. The pop counter still counts them.") \
	X(xrayDefault,        PAGE_VISUALS,  MF_XRAY | MF_LIST,  "Xray", "Xray", "Muestra los minerales elegidos a través de los bloques.", "Shows the selected ores through blocks.") \
	X(xrayCaves,          PAGE_VISUALS,  MF_LIST,            "Xray de cuevas", "Xray caves", "Deja ver las cuevas a través del terreno.", "Lets you see caves through terrain.") \
	X(xrayCam,            PAGE_VISUALS,  MF_LIST,            "Cámara Xray", "Xray camera", "En tercera persona, la cámara atraviesa los bloques.", "In third person, the camera passes through blocks.") \
	X(enableFov,          PAGE_VISUALS,  MF_LIST,            "FOV personalizado", "Custom FOV", "Cambia el campo de visión con el control deslizante.", "Changes the field of view with the slider.") \
	X(customFov,          PAGE_VISUALS,  MF_LIST,            "FOV sin límite", "Unlimited FOV", "Reemplaza el campo de visión por un valor fijo de 1 a 359, como el CustomFov de GatoClient.", "Replaces the field of view with a fixed value from 1 to 359, like GatoClient's CustomFov.") \
	X(fullBright,         PAGE_VISUALS,  MF_LIST,            "Brillo total", "Full bright", "Ilumina todo como si fuera de día.", "Lights everything up as if it were daytime.") \
	X(osmtBoost,          PAGE_VISUALS,  MF_LIST,            "Optimización OSMT", "OSMT boost", "Simplifica el renderizado para ganar FPS.", "Simplifies rendering to gain FPS.") \
	X(look360,            PAGE_VISUALS,  MF_LIST,            "Vista libre", "Freelook", "Mueve la cámara sin girar a tu personaje.", "Move the camera without turning your character.") \
	X(noHurtCam,          PAGE_VISUALS,  MF_LIST,            "Sin sacudida por daño", "No hurt cam", "Quita el temblor de cámara al recibir daño.", "Removes the camera shake when you take damage.") \
	X(noCamDist,          PAGE_VISUALS,  MF_LIST,            "Sin distorsión de cámara", "No camera distortion", "Quita la distorsión de las náuseas y los portales.", "Removes nausea and portal distortion.") \
	X(noBoatRotation,     PAGE_VISUALS,  MF_LIST,            "Giro libre en bote", "No boat rotation limit", "Te deja mirar en cualquier dirección desde un bote.", "Look in any direction while in a boat.") \
	X(noCamSleep,         PAGE_VISUALS,  MF_LIST,            "Sin viñeta al dormir", "No sleep vignette", "Quita el oscurecimiento al acostarte.", "Removes the darkening when you lie in bed.") \
	X(placeCam,           PAGE_VISUALS,  MF_LIST,            "Fijar cámara", "Place camera", "En tercera persona, deja la cámara fija en un punto.", "In third person, keeps the camera fixed in place.") \
	X(antiInvis,          PAGE_VISUALS,  MF_LIST,            "Ver invisibles", "Anti invisibility", "Muestra a los jugadores con invisibilidad.", "Reveals players under the invisibility effect.") \
	X(derp,               PAGE_VISUALS,  MF_NOLAN | MF_LIST, "Derp", "Derp", "Tu cabeza gira sin parar para los demás jugadores.", "Your head spins constantly for other players.") \
	X(noBlur,             PAGE_VISUALS,  MF_LIST,            "Sin desenfoque", "No blur", "Quita el desenfoque detrás de los menús del juego.", "Removes the blur behind game menus.") \
	X(antiBlind,          PAGE_VISUALS,  MF_LIST,            "Anti ceguera", "Anti blindness", "Anula la ceguera y la oscuridad, y activa la niebla despejada.", "Cancels blindness and darkness, and turns on clear fog.") \
	X(showPaperdoll,      PAGE_VISUALS,  MF_NONE,            "Mostrar siempre el muñeco", "Always show paperdoll", "Deja visible el modelo del jugador en la esquina de la pantalla.", "Keeps the player model visible in the corner of the screen.") \
	X(noCaveVignette,     PAGE_VISUALS,  MF_NONE,            "Sin viñeta de cueva", "No cave vignette", "Quita el borde oscuro dentro de las cuevas.", "Removes the dark border inside caves.") \
	X(deathPosition,      PAGE_VISUALS,  MF_NONE,            "Posición de muerte", "Death position", "Marca en el mundo el lugar de tu última muerte.", "Marks the place of your last death in the world.") \
	X(esp,                PAGE_VISUALS,  MF_LIST,            "ESP", "ESP", "Dibuja información de los jugadores a través de las paredes.", "Draws player information through walls.") \
	X(espBox,             PAGE_VISUALS,  MF_NONE,            "Caja", "Box", "Dibuja una caja alrededor de cada jugador.", "Draws a box around each player.") \
	X(espLine,            PAGE_VISUALS,  MF_NONE,            "Líneas", "Tracers", "Traza una línea desde el origen elegido hasta cada jugador.", "Draws a line from the chosen origin to each player.") \
	X(espDistance,        PAGE_VISUALS,  MF_NONE,            "Distancia", "Distance", "Muestra a cuántos bloques está cada jugador.", "Shows how many blocks away each player is.") \
	X(espNametag,         PAGE_VISUALS,  MF_NONE,            "Nombre", "Nametag", "Muestra el nombre del jugador con sus colores.", "Shows the player's name with its colors.") \
	X(espHealth,          PAGE_VISUALS,  MF_NONE,            "Vida", "Health", "Muestra la vida en números junto a un corazón.", "Shows health as a number next to a heart.") \
	X(espPlatform,        PAGE_VISUALS,  MF_NONE,            "Plataforma", "Platform", "Muestra el dispositivo desde el que juega cada jugador.", "Shows the device each player is playing on.") \
	X(espHealthBar,       PAGE_VISUALS,  MF_NONE,            "Barra de vida", "Health bar", "Dibuja una barra de vida al costado de cada jugador.", "Draws a health bar beside each player.") \
	X(espHealthColor,     PAGE_VISUALS,  MF_NONE,            "Color por vida", "Health color", "Colorea la caja y las líneas según la vida restante.", "Colors the box and tracers by remaining health.") \
	X(espHealthGradient,  PAGE_VISUALS,  MF_NONE,            "Degradado de vida", "Health gradient", "Usa un degradado suave de rojo a verde en lugar de tres colores fijos.", "Uses a smooth red-to-green gradient instead of three fixed colors.") \
	X(espDistanceScale,   PAGE_VISUALS,  MF_NONE,            "Escalar por distancia", "Scale by distance", "Engrosa las líneas de los jugadores cercanos y afina las de los lejanos.", "Thicker lines for close players, thinner for distant ones.") \
	X(espPaletteColor,    PAGE_VISUALS,  MF_NONE,            "Usar la paleta compartida", "Use shared palette", "Pinta a los jugadores con la paleta en lugar de un color fijo.", "Colors players with the palette instead of a fixed color.") \
	X(tracerGradient,     PAGE_VISUALS,  MF_NONE,            "Líneas con degradado", "Gradient tracers", "La línea pasa del color secundario al color del jugador.", "The line blends from the secondary color to the player's color.") \
	X(damageIndicators,   PAGE_VISUALS,  MF_LIST,            "Números de daño", "Damage numbers", "Muestra el daño y la curación sobre los jugadores.", "Shows damage and healing above players.") \
	X(espPops,            PAGE_VISUALS,  MF_NONE,            "Tótems usados", "Totem pops", "Muestra junto al nombre cuántos tótems usó el jugador desde su última muerte.", "Shows next to the name how many totems the player used since their last death.") \
	X(pearlTracker,       PAGE_VISUALS,  MF_LIST,            "PearlTracker", "PearlTracker", "Dibuja el recorrido de las perlas de ender en el aire, como el PearlTracker de GatoClient.", "Draws the path of ender pearls in flight, like GatoClient's PearlTracker.") \
	X(pearlPredict,       PAGE_VISUALS,  MF_NONE,            "Predecir caída", "Predict landing", "Sigue la trayectoria de cada perla y marca dónde va a caer.", "Follows each pearl's trajectory and marks where it will land.") \
	X(pearlOwner,         PAGE_VISUALS,  MF_NONE,            "Mostrar quién la tiró", "Show thrower", "Escribe el nombre del jugador más cercano al punto de lanzamiento.", "Shows the name of the player closest to where it was thrown.") \
	X(logSpot,            PAGE_VISUALS,  MF_LIST,            "LogSpot", "LogSpot", "Marca con una caja el lugar donde un jugador cercano se desconectó.", "Marks with a box where a nearby player logged out.") \
	X(logSpotNotify,      PAGE_VISUALS,  MF_NONE,            "Avisar en el chat", "Notify in chat", "Escribe en tu chat quién se desconectó y dónde.", "Writes in your chat who logged out and where.") \
	X(waypoints,          PAGE_VISUALS,  MF_LIST,            "Waypoints", "Waypoints", "Muestra en el mundo los puntos que guardaste, con su nombre.", "Shows the points you saved in the world, with their names.") \
	X(waypointDistance,   PAGE_VISUALS,  MF_NONE,            "Mostrar distancia", "Show distance", "Agrega a cuántos bloques está cada punto.", "Adds how many blocks away each point is.") \
	X(chunkBorders,       PAGE_VISUALS,  MF_LIST,            "Bordes de chunk", "Chunk borders", "Dibuja los límites del chunk donde estás y las esquinas de los vecinos.", "Draws the edges of the chunk you're in and the corners of its neighbors.") \
	X(screenTint,         PAGE_VISUALS,  MF_LIST,            "Tinte de pantalla", "Screen tint", "Cubre la pantalla del juego con un color translúcido.", "Covers the game screen with a translucent color.") \
	X(holeEsp,            PAGE_VISUALS,  MF_LIST,            "HoleESP", "HoleESP", "Marca los hoyos de bedrock y obsidiana donde los cristales no te alcanzan, como el HoleESP de GatoClient.", "Marks the bedrock and obsidian holes where crystals can't reach you, like GatoClient's HoleESP.") \
	X(holeEspFill,        PAGE_VISUALS,  MF_NONE,            "Relleno degradado", "Gradient fill", "Rellena cada hoyo con un degradado que se desvanece hacia arriba.", "Fills each hole with a gradient that fades upward.") \
	X(holeEspOutline,     PAGE_VISUALS,  MF_NONE,            "Contorno", "Outline", "Dibuja el borde del suelo de cada hoyo.", "Draws the edge of each hole's floor.") \
	X(allEsp,             PAGE_VISUALS,  MF_LIST,            "AllESP", "AllESP", "Resalta los bloques y las entidades que elijas, a través de las paredes, como el AllESP de GatoClient.", "Highlights the blocks and entities you choose, through walls, like GatoClient's AllESP.") \
	X(allEspPlayers,      PAGE_VISUALS,  MF_NONE,            "Jugadores", "Players", "Caja en cada jugador.", "A box on every player.") \
	X(allEspMobs,         PAGE_VISUALS,  MF_NONE,            "Mobs", "Mobs", "Caja en cada animal o monstruo.", "A box on every animal or monster.") \
	X(allEspItems,        PAGE_VISUALS,  MF_NONE,            "Items tirados", "Dropped items", "Caja en los items que hay en el suelo.", "A box on items lying on the ground.") \
	X(allEspXp,           PAGE_VISUALS,  MF_NONE,            "Orbes de experiencia", "XP orbs", "Caja en cada orbe de experiencia.", "A box on every experience orb.") \
	X(allEspCrystals,     PAGE_VISUALS,  MF_NONE,            "Cristales del End", "End crystals", "Caja en cada cristal del End.", "A box on every end crystal.") \
	X(allEspTnt,          PAGE_VISUALS,  MF_NONE,            "TNT encendida", "Lit TNT", "Caja en la TNT a punto de explotar.", "A box on TNT about to explode.") \
	X(allEspBoats,        PAGE_VISUALS,  MF_NONE,            "Botes", "Boats", "Caja en cada bote.", "A box on every boat.") \
	X(allEspMinecarts,    PAGE_VISUALS,  MF_NONE,            "Vagonetas", "Minecarts", "Caja en cada vagoneta.", "A box on every minecart.") \
	X(noRender,           PAGE_VISUALS,  MF_LIST,            "NoRender", "NoRender", "Deja de dibujar lo que elijas para ganar FPS o ver mejor, como el NoRender de GatoClient. Solo cambia lo que ves tú.", "Stops drawing what you choose to gain FPS or see better, like GatoClient's NoRender. Only changes what you see.") \
	X(noRenderEntities,   PAGE_VISUALS,  MF_NONE,            "Entidades", "Entities", "Oculta jugadores, mobs, items y demás entidades.", "Hides players, mobs, items and other entities.") \
	X(noRenderBlockEntities, PAGE_VISUALS, MF_NONE,          "Bloques con entidad", "Block entities", "Oculta cofres, carteles, cabezas, estandartes y bloques parecidos.", "Hides chests, signs, heads, banners and similar blocks.") \
	X(noRenderParticles,  PAGE_VISUALS,  MF_NONE,            "Partículas", "Particles", "Oculta las partículas: explosiones, golpes, pociones y demás.", "Hides particles: explosions, hits, potions and the rest.") \
	X(noRenderWeather,    PAGE_VISUALS,  MF_NONE,            "Clima", "Weather", "Oculta la lluvia y la nieve.", "Hides rain and snow.") \
	X(watermark,          PAGE_HUD,      MF_NONE,            "Marca de agua", "Watermark", "Muestra el nombre del cliente y datos de la partida.", "Shows the client name and game stats.") \
	X(watermarkFps,       PAGE_HUD,      MF_NONE,            "Mostrar FPS", "Show FPS", "Agrega los FPS actuales a la marca de agua.", "Adds the current FPS to the watermark.") \
	X(watermarkTps,       PAGE_HUD,      MF_NONE,            "Mostrar TPS", "Show TPS", "Agrega los ticks por segundo del mundo.", "Adds the world's ticks per second.") \
	X(watermarkCoords,    PAGE_HUD,      MF_NONE,            "Mostrar coordenadas", "Show coordinates", "Agrega tu posición a la marca de agua.", "Adds your position to the watermark.") \
	X(watermarkVersion,   PAGE_HUD,      MF_NONE,            "Mostrar versión", "Show version", "Agrega la versión y el número de build de Gatyo.", "Adds Shark's version and build number.") \
	X(showPosition,       PAGE_HUD,      MF_NONE,            "Panel de posición", "Position panel", "Muestra tus coordenadas en un panel que puedes mover.", "Shows your coordinates in a panel you can move.") \
	X(hudCoordsDecimals,  PAGE_HUD,      MF_NONE,            "Coordenadas con decimales", "Coordinates with decimals", "Muestra dos decimales en lugar de números enteros.", "Shows two decimals instead of whole numbers.") \
	X(playerNear,         PAGE_HUD,      MF_NONE,            "Contador de jugadores", "Player counter", "Cuenta los jugadores y amigos que hay cerca.", "Counts nearby players and friends.") \
	X(hudFpsGraph,        PAGE_HUD,      MF_NONE,            "Gráfico de FPS", "FPS graph", "Dibuja los FPS de los últimos segundos.", "Plots FPS over the last few seconds.") \
	X(hudArrayList,       PAGE_HUD,      MF_NONE,            "Lista de módulos activos", "Active module list", "Muestra en pantalla los módulos encendidos.", "Shows the modules you have turned on.") \
	X(targetHud,          PAGE_HUD,      MF_NONE,            "TargetHUD", "TargetHUD", "Tarjeta con la vida, la distancia y los tótems del jugador que atacas o del más cercano.", "Card with the health, distance and totems of the player you attack or the nearest one.") \
	X(targetHudCompare,   PAGE_HUD,      MF_NONE,            "Comparar vida", "Compare health", "Indica si vas ganando según tu vida y la del objetivo.", "Shows whether you're winning based on your health and the target's.") \
	X(targetHudFollow,    PAGE_HUD,      MF_NONE,            "Sobre el objetivo", "Above the target", "La tarjeta sigue al jugador y se dibuja encima de su cabeza. Si no está en pantalla, vuelve a su lugar del HUD.", "The card follows the player and is drawn above their head. When they're off screen it goes back to its HUD spot.") \
	X(targetHudTotems,    PAGE_HUD,      MF_NONE,            "Tótems del objetivo", "Target totems", "Indica si tiene un tótem en la segunda mano y cuántos usó.", "Shows whether they hold a totem in their offhand and how many they used.") \
	X(itemCounter,        PAGE_HUD,      MF_NONE,            "Contador de items", "Item counter", "Muestra cuántos tótems, manzanas doradas, cristales, perlas y botellas de experiencia llevas.", "Shows how many totems, golden apples, crystals, pearls and experience bottles you carry.") \
	X(itemCounterVertical, PAGE_HUD,     MF_NONE,            "En columna", "Vertical", "Pone los items uno debajo del otro.", "Stacks the items one below the other.") \
	X(itemCounterHideZero, PAGE_HUD,     MF_NONE,            "Ocultar los que no tienes", "Hide empty", "No muestra los items de los que no llevas ninguno.", "Hides the items you carry none of.") \
	X(hudInfo,            PAGE_HUD,      MF_NONE,            "Panel de información", "Info panel", "Muestra hacia dónde miras y tu velocidad.", "Shows where you're facing and your speed.") \
	X(hudInfoDirection,   PAGE_HUD,      MF_NONE,            "Dirección", "Direction", "Agrega el punto cardinal y el ángulo.", "Adds the cardinal direction and the angle.") \
	X(hudInfoBps,         PAGE_HUD,      MF_NONE,            "Velocidad", "Speed", "Agrega los bloques por segundo.", "Adds blocks per second.") \
	X(sessionHud,         PAGE_HUD,      MF_NONE,            "Sesión", "Session", "Cuenta el tiempo, las kills, las muertes, los tótems que hiciste usar y la distancia desde que entraste al mundo.", "Counts time, kills, deaths, totems you popped and distance since you joined the world.") \
	X(customText,         PAGE_HUD,      MF_NONE,            "Texto propio", "Custom text", "Muestra un texto tuyo con el color de la paleta.", "Shows your own text with the palette color.") \
	X(hudImage,           PAGE_HUD,      MF_NONE,            "Imagen en el HUD", "HUD image", "Muestra una imagen tuya (hud.png en la Shark folder) en la pantalla.", "Shows your own image (hud.png in the Shark folder) on screen.") \
	X(uiAnimations,       PAGE_APPEARANCE, MF_NONE,          "Animaciones", "Animations", "Activa las transiciones del menú, el fondo animado y el degradado.", "Enables menu transitions, the animated background and the gradient.") \
	X(uiTooltips,         PAGE_APPEARANCE, MF_NONE,          "Descripciones emergentes", "Tooltips", "Muestra qué hace cada ajuste al dejar el cursor o el dedo encima.", "Shows what each setting does when you hover or hold over it.") \
	X(uiBgImage,          PAGE_APPEARANCE, MF_NONE,          "Imagen de fondo", "Background image", "Usa tu propia imagen como fondo del menú.", "Uses your own image as the menu background.") \
	X(notifEnabled,       PAGE_APPEARANCE, MF_NONE,          "Notificaciones", "Notifications", "Muestra avisos al usar keybinds, guardar o restablecer.", "Shows alerts for keybinds, saving and resets.") \
	X(screenButtonsLocked, PAGE_KEYBINDS, MF_NONE,           "Bloquear botones", "Lock buttons", "Los botones en pantalla dejan de moverse al arrastrarlos.", "On-screen buttons stop moving when dragged.") \
	X(unlockMarket,       PAGE_OTHER,    MF_NONE,            "Desbloquear el Marketplace", "Unlock Marketplace items", "Habilita los objetos del Marketplace en el juego.", "Enables Marketplace items in the game.") \
	X(fastDrop,           PAGE_OTHER,    MF_LIST,            "Soltar objetos rápido", "Fast item drop", "Suelta pilas de objetos sin esperar.", "Drops item stacks without waiting.") \
	X(noEmoteCooldown,    PAGE_OTHER,    MF_LIST,            "Gestos sin espera", "No emote cooldown", "Quita la espera entre gestos.", "Removes the cooldown between emotes.") \
	X(chatModule,         PAGE_OTHER,    MF_LIST,            "Chat", "Chat", "Cambia los mensajes que mandas al chat, como el módulo Chat de GatoClient. No toca los comandos.", "Changes the chat messages you send, like GatoClient's Chat module. Commands are left alone.") \
	X(chatGreenText,      PAGE_OTHER,    MF_NONE,            "Texto verde", "Green text", "Agrega \"> \" al principio del mensaje.", "Adds \"> \" at the start of the message.") \
	X(chatFancy,          PAGE_OTHER,    MF_NONE,            "Letras pequeñas", "Small caps", "Escribe el mensaje con letras versalitas (ᴀʙᴄ) y números pequeños.", "Writes the message in small caps (ᴀʙᴄ) and small digits.") \
	X(chatClientSuffix,   PAGE_OTHER,    MF_NONE,            "Nombre del cliente al final", "Client name suffix", "Agrega \" | Shark\" (o tu nombre) al final del mensaje.", "Adds \" | Shark\" (or your own name) at the end of the message.") \
	X(chatPrefixTag,      PAGE_OTHER,    MF_NONE,            "Etiqueta antes", "Tag before", "Agrega letras al azar antes del mensaje.", "Adds random characters before the message.") \
	X(chatPrefixUpper,    PAGE_OTHER,    MF_NONE,            "Mayúsculas (antes)", "Uppercase (before)", "La etiqueta de antes usa mayúsculas.", "The tag before uses uppercase letters.") \
	X(chatPrefixLower,    PAGE_OTHER,    MF_NONE,            "Minúsculas (antes)", "Lowercase (before)", "La etiqueta de antes usa minúsculas.", "The tag before uses lowercase letters.") \
	X(chatPrefixNums,     PAGE_OTHER,    MF_NONE,            "Números (antes)", "Numbers (before)", "La etiqueta de antes usa números.", "The tag before uses numbers.") \
	X(chatSuffixTag,      PAGE_OTHER,    MF_NONE,            "Etiqueta después", "Tag after", "Agrega letras al azar después del mensaje.", "Adds random characters after the message.") \
	X(chatSuffixUpper,    PAGE_OTHER,    MF_NONE,            "Mayúsculas (después)", "Uppercase (after)", "La etiqueta de después usa mayúsculas.", "The tag after uses uppercase letters.") \
	X(chatSuffixLower,    PAGE_OTHER,    MF_NONE,            "Minúsculas (después)", "Lowercase (after)", "La etiqueta de después usa minúsculas.", "The tag after uses lowercase letters.") \
	X(chatSuffixNums,     PAGE_OTHER,    MF_NONE,            "Números (después)", "Numbers (after)", "La etiqueta de después usa números.", "The tag after uses numbers.") \
	X(autoCrystal,        PAGE_COMBAT,   MF_LIST,            "AutoCrystal", "AutoCrystal", "Coloca cristales sobre los bloques que más daño harán y rompe los cercanos, como el AutoCrystal de GatoClient.", "Places crystals on the blocks that would deal the most damage and breaks nearby ones, like GatoClient's AutoCrystal.") \
	X(autoCrystalX,       PAGE_COMBAT,   MF_LIST,            "AutoCrystalX", "AutoCrystalX", "La versión dinámica del cristal: estima el movimiento del objetivo, puede armar terreno de obsidiana y ajusta cada golpe.", "The dynamic version: estimates target movement, can build obsidian terrain and tunes every hit.") \
	X(crystalPlacer,      PAGE_COMBAT,   MF_LIST,            "CrystalPlacer", "CrystalPlacer", "Al tocar obsidiana con obsidiana en la mano deja listo el cristal de encima, como el CrystalPlacer de GatoClient.", "When you tap obsidian while holding obsidian it lines up the crystal on top, like GatoClient's CrystalPlacer.") \
	X(crystalHelper,      PAGE_COMBAT,   MF_LIST,            "CrystalHelper", "CrystalHelper", "Con un cristal en la mano, cualquier toque activa un rastreo corto que golpea el cristal más cercano.", "Holding a crystal, any tap starts a short scan that hits the closest crystal.") \
	X(selfTrap,           PAGE_COMBAT,   MF_LIST,            "SelfTrap", "SelfTrap", "Rodea tu posición con obsidiana (o netherite): elige la altura y el grosor de las paredes. Coloca rápido y solo cuando falta algún bloque, como el SelfTrap de GatoClient.", "Surrounds you with obsidian (or netherite): pick the walls' height and thickness. Places fast and only when a block is missing, like GatoClient's SelfTrap.") \
	X(surround,           PAGE_COMBAT,   MF_LIST,            "Surround", "Surround", "Rodea tus pies con obsidiana y pone el bloque de abajo, para que los cristales no te alcancen. Como el Surround de GatoClient.", "Surrounds your feet with obsidian and places the block below you so crystals can't reach you. Like GatoClient's Surround.") \
	X(packetMine,         PAGE_BUILDING, MF_LIST,            "PacketMine", "PacketMine", "Termina de minar el bloque aunque sueltes el dedo: lleva su propio progreso con la mejor herramienta y manda el golpe final. Como el PacketMine de GatoClient.", "Finishes mining the block even if you let go: it tracks its own progress with the best tool and sends the final break. Like GatoClient's PacketMine.") \
	X(autoTrap,           PAGE_COMBAT,   MF_LIST,            "AutoTrap", "AutoTrap", "Encierra a los otros jugadores con obsidiana (o netherite): paredes, tapa y piso opcional. Como el SelfTrap pero con el rival, igual que el AutoTrap de GatoClient.", "Traps other players with obsidian (or netherite): walls, lid and an optional floor. Like SelfTrap but on the target, as GatoClient's AutoTrap.") \
	X(autoAnchor,         PAGE_COMBAT,   MF_LIST,            "AutoAnchor", "AutoAnchor", "Coloca respawn anchors junto al rival, los carga con glowstone y los detona cuando el daño vale la pena. No explotan en el Nether.", "Places respawn anchors next to the target, charges them with glowstone and detonates them when the damage is worth it. They don't explode in the Nether.") \
	X(autoBed,            PAGE_COMBAT,   MF_LIST,            "AutoBed", "AutoBed", "Pone camas junto al rival y las hace explotar. Solo funciona en el Nether y el End; orienta la cama con el yaw.", "Places beds next to the target and makes them explode. Only works in the Nether and the End; orients the bed with the yaw.") \
	X(autoCity,           PAGE_COMBAT,   MF_LIST,            "AutoCity", "AutoCity", "Cuando el rival se encierra, rompe el bloque junto a él con el motor de PacketMine y remata con cristal, anchor o cama.", "When the target is holed up, breaks the block next to it with the PacketMine engine and finishes with a crystal, anchor or bed.") \
	X(platform,           PAGE_BUILDING, MF_LIST,            "Plataforma", "Platform", "Pone el bloque que tienes en la mano debajo de ti y alrededor, como el Platform de GatoClient.", "Places the block in your hand under you and around you, like GatoClient's Platform.") \
	X(antiCrystal,        PAGE_COMBAT,   MF_NONE,           "AntiCrystal", "AntiCrystal", "Mueve tu posición dentro del paquete de movimiento para desplazar el punto de contacto de los cristales enemigos.", "Moves your position inside the motion packet to shift where enemy crystals hit you.") \
	X(crystalChams,       PAGE_VISUALS,  MF_LIST,            "CrystalChams", "CrystalChams", "Cristales rellenos con la profundidad del mundo, con giro, balanceo y colores propios.", "Solid crystals rendered with world depth, with rotation, bobbing and your own colors.") \
	X(chatFakeName,       PAGE_OTHER,    MF_NONE,            "Nombre falso", "Fake name", "Manda tus mensajes con otro nombre de autor. El servidor puede ignorarlo.", "Sends your messages with another author name. The server may ignore it.") \
	X(charms,             PAGE_VISUALS,  MF_LIST,            "Charms", "Charms", "Efectos de pelea: un fantasma cuando alguien usa un tótem, un efecto cuando muere y partículas al golpear.", "Combat effects: a ghost when someone pops a totem, an effect when they die and particles when you hit.") \
	X(plus999Aura,        PAGE_COMBAT,   MF_LIST,            "+999 Aura", "+999 Aura", "El Killaura +999 de GatoClient: 12 modos de rotación (5 con predicción propia), cambio de arma y tridente con lluvia o agua.", "GatoClient's +999 Killaura: 12 rotation modes (5 with their own prediction), weapon switch and trident in rain or water.") \
	X(autoHotbar,         PAGE_COMBAT,   MF_LIST,            "AutoHotbar", "AutoHotbar", "Pone solos en la hotbar los items que elijas, cada uno en su slot, trayéndolos del inventario. Como el AutoHotbar de GatoClient.", "Puts the items you choose in the hotbar by itself, each in its slot, pulling them from the inventory. Like GatoClient's AutoHotbar.") \
	X(nametags,           PAGE_VISUALS,  MF_LIST,            "Nametags", "Nametags", "Nombres en un recuadro con los tótems usados, los amigos en degradado y la armadura arriba, como los NoveraNametags de GatoClient.", "Names in a box with the totems used, friends in a gradient and their armor above, like GatoClient's NoveraNametags.") \
	X(viewModel,          PAGE_VISUALS,  MF_LIST,            "ViewModel", "ViewModel", "Mueve, gira y cambia el tamaño del item o la mano que ves en pantalla, por separado para cada mano. Como el ViewModel de GatoClient.", "Moves, rotates and resizes the item or hand you see on screen, separately for each hand. Like GatoClient's ViewModel.") \
	X(swingSpeed,         PAGE_VISUALS,  MF_LIST,            "SwingSpeed", "SwingSpeed", "Cambia la velocidad de la animación de la mano al pegar o picar. Solo la ves tú.", "Changes how fast your hand animates when hitting or mining. Only you see it.") \
	X(chatCustomBefore,   PAGE_OTHER,    MF_NONE,            "Frase antes", "Phrase before", "Pone una frase o símbolo tuyo antes de cada mensaje.", "Puts your own phrase or symbol before every message.") \
	X(chatCustomAfter,    PAGE_OTHER,    MF_NONE,            "Frase después", "Phrase after", "Pone una frase o símbolo tuyo después de cada mensaje.", "Puts your own phrase or symbol after every message.")

enum ModId {
#define GATYO_MOD_ENUM(var, page, flags, es, en, des, den) MOD_##var,
	GATYO_MODULES(GATYO_MOD_ENUM)
#undef GATYO_MOD_ENUM
	MOD_COUNT
};

struct ModuleInfo {
	const char* key;
	bool* value;
	int page;
	int flags;
	const char* name[2];
	const char* desc[2];
};

static const ModuleInfo kModules[MOD_COUNT] = {
#define GATYO_MOD_INFO(var, page, flags, es, en, des, den) {#var, &var, page, flags, {es, en}, {des, den}},
	GATYO_MODULES(GATYO_MOD_INFO)
#undef GATYO_MOD_INFO
};

// Shark presentation filter: these modules remain compiled and functional;
// only their entries are omitted from module-selection interfaces.
inline bool SharkModuleVisible(int id) {
    if (id < 0 || id >= MOD_COUNT) return false;
    if (kModules[id].page == PAGE_BUILDING) return false;
    switch (id) {
        case MOD_alwaysSprinting:
        case MOD_offSlowdownTrigger:
        case MOD_noJumpDelay:
        case MOD_fastFall:
        case MOD_step:
        case MOD_ladderFly:
        case MOD_creativeFly:
        case MOD_forceCreativeFly:
        case MOD_offWaterTrigger:
        case MOD_offDrown:
        case MOD_damageFly:
        case MOD_mobAura:
        case MOD_killItems:
        case MOD_antiFireball:
        case MOD_autoClicker:
        case MOD_autoBed:
        case MOD_autoHotbar:
        case MOD_unlockMarket:
        case MOD_fastDrop:
        case MOD_noEmoteCooldown:
        case MOD_uiBgImage:
            return false;
        default:
            return true;
    }
}

inline const char* ModName(int id) { return kModules[id].name[1]; }
inline const char* ModDesc(int id) { return kModules[id].desc[1]; }

int FindModuleByKey(const std::string& key) {
	for (int i = 0; i < MOD_COUNT; i++) {
		if (key == kModules[i].key) return i;
	}
	return -1;
}

// Nombres de las paginas, en el orden de GatyoPage.
static const StrId kPageNames[PAGE_COUNT] = {
	S_PageMovement, S_PageCombat, S_PageBuilding, S_PagePlayers, S_PageVisuals, S_PageHud,
	S_PageAppearance, S_PageKeybinds, S_PageOther, S_PageConfig, S_PageInfo,
};

// Opciones de cada keybind, en el orden historico de los indices guardados en
// la config (0 apagado, 1 panico, 2.. modulos). No reordenar.
static const int kHotkeyModules[] = {
	-1, -1, MOD_alwaysSprinting, MOD_noSlowDown, MOD_fastFall, MOD_offDrown, MOD_step,
	MOD_ladderFly, MOD_noclip, MOD_offWaterTrigger, MOD_offSlowdownTrigger, MOD_forceCreativeFly,
	MOD_killAura, MOD_hitBox, MOD_swing, MOD_rotations, MOD_targetLock, MOD_mobAura, MOD_killItems,
	MOD_antiFireball, MOD_fastBridge, MOD_enableFov, MOD_placeCam, MOD_xrayCam, MOD_xrayCaves,
	MOD_look360, MOD_damageFly, MOD_strafe, MOD_autoClicker, MOD_xrayDefault,
};
static const int kHotkeyCount = IM_ARRAYSIZE(kHotkeyModules);

const char* HotkeyName(int index) {
	if (index == 0) return T(S_Off);
	if (index == 1) return T(S_Panic);
	return ModName(kHotkeyModules[index]);
}
