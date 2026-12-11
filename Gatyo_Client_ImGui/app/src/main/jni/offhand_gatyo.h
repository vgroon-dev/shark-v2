#pragma once
// Offhand portado de GatoClient: pone un totem (o un escudo) en la segunda mano
// moviendolo desde el inventario con una transaccion normal, igual que el
// original (InventoryTransactionPacket con dos acciones: slot -> offhand y
// offhand -> slot). El inventario local no cambia hasta que el servidor
// confirma, asi que se espera la confirmacion antes de reintentar.
//
// Direcciones de libminecraftpe.so 1.21.111 arm64, encontradas en IDA (el
// binario no tiene simbolos; se ubicaron por RTTI y por las cadenas que usa
// cada funcion). Viven aca y no en offsets.h para no tocar ese archivo.

#if defined(__aarch64__)
namespace GatyoInventory {
	enum : uintptr_t {
		LocalPlayerSendInventoryTransaction = 0x6BF3A80,  // LocalPlayer::sendInventoryTransaction(InventoryTransaction const&)
		InventoryTransactionAddAction = 0xD4566F0,        // InventoryTransaction::addAction(InventoryAction const&)
		InventoryTransactionDestroy = 0x932AD80,          // InventoryTransaction::~InventoryTransaction
		InventoryActionDestroy = 0x58B50C8,               // InventoryAction::~InventoryAction
		NetworkItemStackDescriptorCreate = 0xD3F4DDC,     // NetworkItemStackDescriptor(ItemStack const&)
		ItemStackCopy = 0xD3DFE40,                        // ItemStack(ItemStack const&)
		ActorGetOffhandSlot = 0xC9486C8,                  // Actor::getOffhandSlot() const
		ItemStackIsInstance = 0xD3E11AC,                  // ItemStackBase::isInstance(HashedString const&, bool)
		ItemStackIsNull = 0xD3E3D80,                      // ItemStackBase::isNull()
		ItemStackEmpty = 0x10724D88,                      // ItemStack::EMPTY_ITEM
		NameTotem = 0x10722418,                           // VanillaItemNames::TotemOfUndying
		NameShield = 0x10721D60,                          // VanillaItemNames::Shield
	};
	static const int kPlayerInventory = 1392;    // Player -> PlayerInventory* (constructor de Player)
	static const int kInventoryContainer = 184;  // PlayerInventory -> Inventory* (36 slots)
	static const int kContainerGetItem = 8;      // vtable de Container: getItem(int) const
	static const int kActionSize = 480;          // sizeof(InventoryAction)
	static const int kTransactionSize = 64;      // sizeof(InventoryTransaction)
	static const uint8_t kContainerInventory = 0;
	static const uint8_t kContainerOffhand = 119;
}

static const int kOffhandSlots = 36;
static const int kOffhandPendingTicks = 10;  // ~0.5 s esperando que el servidor confirme
static const int kOffhandMovedTicks = 4;     // el slot ya se vacio: ticks extra para que llegue la segunda mano

static int g_offhandDelayTicks = 0;
static int g_offhandPendingTicks = 0;
static int g_offhandPendingSlot = -1;
static int g_offhandPendingItem = 0;  // 0 totem, 1 escudo
static bool g_offhandShieldLatch = false;

// La base de libminecraftpe.so se resuelve una sola vez. getAbsoluteAddress
// (Includes/Utils.h) no tiene cachear: cada llamada abre y recorre entero
// /proc/self/maps. Antes cada OffhandFn reabria el mapa, y en el peor caso (al
// popear, recorriendo los 36 slots) eran mas de 100 lecturas en un mismo tick,
// lo que congelaba el juego. Ahora es una lectura en toda la vida del proceso
// (y si falla, vuelve a intentarla en la siguiente llamada).
static uintptr_t OffhandBase() {
	static uintptr_t base = 0;
	if (!base) base = getAbsoluteAddress(MineLib, 0);
	return base;
}

template <typename T>
static T OffhandFn(uintptr_t offset) {
	return (T)(OffhandBase() + offset);
}

static void* OffhandItemName(int item) {
	return (void*)(OffhandBase() + (item == 1 ? GatyoInventory::NameShield : GatyoInventory::NameTotem));
}

static void* OffhandContainer(LocalPlayer* player) {
	char* playerInventory = *(char**)((char*)player + GatyoInventory::kPlayerInventory);
	return playerInventory ? *(void**)(playerInventory + GatyoInventory::kInventoryContainer) : nullptr;
}

static void* OffhandSlotItem(void* container, int slot) {
	typedef void* (*GetItem)(void*, int);
	return (*(GetItem**)container)[GatyoInventory::kContainerGetItem](container, slot);
}

static void* OffhandCurrent(LocalPlayer* player) {
	return OffhandFn<void* (*)(void*)>(GatyoInventory::ActorGetOffhandSlot)(player);
}

static bool OffhandIs(void* stack, int item) {
	if (!stack) return false;
	if (OffhandFn<bool (*)(void*)>(GatyoInventory::ItemStackIsNull)(stack)) return false;
	return OffhandFn<bool (*)(void*, void*, bool)>(GatyoInventory::ItemStackIsInstance)(stack, OffhandItemName(item), false);
}

static int OffhandFindSlot(void* container, int item) {
	for (int i = 0; i < kOffhandSlots; i++) {
		if (OffhandIs(OffhandSlotItem(container, i), item)) return i;
	}
	return -1;
}

// Igual que la accion que arma el propio juego: InventorySource {tipo
// ContainerInventory, contenedor, sin banderas}, slot, descriptores de red y
// copias de los dos ItemStack.
static void OffhandBuildAction(uint8_t* action, uint8_t containerId, uint32_t slot, void* from, void* to) {
	memset(action, 0, GatyoInventory::kActionSize);
	*(int32_t*)(action + 0) = 0;
	*(uint8_t*)(action + 4) = containerId;
	*(uint32_t*)(action + 8) = 0;
	*(uint32_t*)(action + 12) = slot;
	auto descriptor = OffhandFn<void* (*)(void*, void*)>(GatyoInventory::NetworkItemStackDescriptorCreate);
	auto copy = OffhandFn<void* (*)(void*, void*)>(GatyoInventory::ItemStackCopy);
	descriptor(action + 16, from);
	descriptor(action + 96, to);
	copy(action + 176, from);
	copy(action + 328, to);
}

// Cambia el item del slot con el de la segunda mano.
static void OffhandSwap(LocalPlayer* player, void* container, int slot) {
	void* stack = OffhandSlotItem(container, slot);
	void* offhand = OffhandCurrent(player);
	if (!offhand || OffhandFn<bool (*)(void*)>(GatyoInventory::ItemStackIsNull)(offhand)) {
		offhand = (void*)(OffhandBase() + GatyoInventory::ItemStackEmpty);
	}

	alignas(16) uint8_t fromInventory[GatyoInventory::kActionSize];
	alignas(16) uint8_t toOffhand[GatyoInventory::kActionSize];
	alignas(16) uint8_t transaction[GatyoInventory::kTransactionSize];
	OffhandBuildAction(fromInventory, GatyoInventory::kContainerInventory, slot, stack, offhand);
	OffhandBuildAction(toOffhand, GatyoInventory::kContainerOffhand, 0, offhand, stack);

	// InventoryTransaction vacio: unordered_map (max_load_factor 1.0) + vector
	memset(transaction, 0, sizeof(transaction));
	*(float*)(transaction + 32) = 1.0f;
	auto addAction = OffhandFn<void (*)(void*, void*)>(GatyoInventory::InventoryTransactionAddAction);
	addAction(transaction, fromInventory);
	addAction(transaction, toOffhand);
	OffhandFn<void (*)(void*, void*)>(GatyoInventory::LocalPlayerSendInventoryTransaction)(player, transaction);

	auto destroyAction = OffhandFn<void (*)(void*)>(GatyoInventory::InventoryActionDestroy);
	destroyAction(fromInventory);
	destroyAction(toOffhand);
	OffhandFn<void (*)(void*)>(GatyoInventory::InventoryTransactionDestroy)(transaction);
}

// Revisa si los 4 bloques alrededor de los pies son solidos (SurroundOnly).
static bool OffhandSurrounded(LocalPlayer* player) {
	BlockSource* region = player->getDimensionBlockSource();
	if (!region) return false;
	const vec3_t* pos = player->getPosition();
	int x = (int)floorf(pos->x), y = (int)floorf(pos->y - 1.62f + 0.5f), z = (int)floorf(pos->z);
	const int sides[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
	for (const auto& side : sides) {
		vec3_ti blockPos = {x + side[0], y, z + side[1]};
		Block* block = region->getBlock(blockPos);
		if (!block || block->isAir()) return false;
	}
	return true;
}

static void OffhandReset() {
	g_offhandDelayTicks = 0;
	g_offhandPendingTicks = 0;
	g_offhandPendingSlot = -1;
}

// Desde normalTick.
static void OffhandOnNormalTick(LocalPlayer* player) {
	static bool wasEnabled = false;
	if (!offhand) {
		if (wasEnabled) OffhandReset();
		wasEnabled = false;
		return;
	}
	if (!wasEnabled) {
		OffhandReset();
		wasEnabled = true;
	}
	void* container = OffhandContainer(player);
	if (!container) return;
	void* current = OffhandCurrent(player);

	// cambio en vuelo: no reenviar hasta que el servidor lo aplique (la segunda
	// mano ya tiene el item o el slot de origen cambio) o venza la espera
	if (g_offhandPendingTicks > 0) {
		// el servidor actualiza primero el slot de origen y despues la segunda
		// mano: si el slot ya se vacio, se espera unos ticks mas en vez de
		// mandar otro cambio que el servidor rechazaria. Solo se mira el slot
		// si el item todavia no llego.
		if (OffhandIs(current, g_offhandPendingItem)) g_offhandPendingTicks = 0;
		else {
			if (!OffhandIs(OffhandSlotItem(container, g_offhandPendingSlot), g_offhandPendingItem))
				g_offhandPendingTicks = ImMin(g_offhandPendingTicks, kOffhandMovedTicks);
			if (--g_offhandPendingTicks > 0) return;
		}
	}

	int want = offhandItem;
	if (offhandSmart) {
		// escudo con vida alta, totem con vida baja (con histeresis, como el original)
		float health = (float)player->getHealth();
		if (health >= offhandSwapShield) g_offhandShieldLatch = true;
		if (health <= offhandSwapTotem) g_offhandShieldLatch = false;
		// El escudo y los bloques solo se miran si el latch lo pide: con vida
		// baja (lo normal en combate) el totem vale sin comprobar nada mas, y
		// antes se recorrian los 36 slots y 4 bloques en cada tick de todas formas.
		want = 0;
		if (g_offhandShieldLatch &&
			(!offhandSurroundOnly || OffhandSurrounded(player)) &&
			(OffhandIs(current, 1) || OffhandFindSlot(container, 1) >= 0))
			want = 1;
	}
	if (OffhandIs(current, want)) return;

	if (g_offhandDelayTicks < offhandDelay) {
		g_offhandDelayTicks++;
		return;
	}
	g_offhandDelayTicks = 0;

	int slot = OffhandFindSlot(container, want);
	if (slot < 0) return;
	OffhandSwap(player, container, slot);
	g_offhandPendingTicks = kOffhandPendingTicks;
	g_offhandPendingSlot = slot;
	g_offhandPendingItem = want;
}
#else
static void OffhandOnNormalTick(LocalPlayer*) {}
#endif
