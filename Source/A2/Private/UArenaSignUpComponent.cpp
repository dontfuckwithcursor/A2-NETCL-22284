// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1453e7ca0): cited-game function CHANGED since CL 22284 (0x1446cd5e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14537ee30); re-reconstruct from the 31419 binary
// NOTE: Done: GetTicketManager (inlined in thunk 0x145357630). ctor 0x1453e23e0 only sets up ULuauBehavior/ILuauPlugin internals
// NOTE:   and zeroes the native members +0x470/+0x478, so no explicit ctor is declared. BeginPlay (slot 118) is the shared Super thunk.
// NOTE: Done (CL 31419): slot 199 0x14540df20 (bind, CL 22284 slot 198) and slot 201 0x1453ef9b0 (unbind, CL 22284 slot 200).
#include "UArenaSignUpComponent.h"
#include "AArenaSignUpActor.h"
#include "AModuleSlot.h"
#include "ATicketManager.h"
#include "UModuleState.h"

// native thunk 0x145357630 (body inlined)
void UArenaSignUpComponent::GetTicketManager()
{
	if (Slot && Slot->TicketManager)
	{
		Slot->TicketManager->bUsingArenaSignUp = true;
		TicketManager = Slot->TicketManager;
		ArenaSignUpActor->TicketManager = TicketManager;
		TicketManager->GenerateTeamDisplayStrings();
	}
}

// slot 199, 0x14540df20 (CL 22284 slot 198): the owning sign-up actor and its module slot are cached and GetTicketManager is bound to
// the slot state's ticket-manager-spawned event. GetAttachParent() is not null-checked in shipping.
void UArenaSignUpComponent::LuauSlot199_OnPrefabEvent()
{
	Super::LuauSlot199_OnPrefabEvent(); // empty 0x140faad80
	AArenaSignUpActor* SignUpActor = Cast<AArenaSignUpActor>(GetAttachParent()->GetOwner()); // +0xB8 -> +0x98
	if (SignUpActor == nullptr)
	{
		return;
	}
	ArenaSignUpActor = SignUpActor; // +0x490
	AModuleSlot* OwnerSlot = Cast<AModuleSlot>(SignUpActor->GetOwner()); // +0x150
	if (OwnerSlot == nullptr)
	{
		return;
	}
	Slot = OwnerSlot; // +0x480
	TicketManagerSpawnedHandle = OwnerSlot->ModuleState->OnTicketManagerSpawned.AddUFunction(this, FName("GetTicketManager")); // +0x318 -> +0x7C0, 0x1453d56a0
}

// slot 201, 0x1453ef9b0 (CL 22284 slot 200)
void UArenaSignUpComponent::LuauSlot201_UnbindNetVars()
{
	if (Slot != nullptr && Slot->ModuleState != nullptr && TicketManagerSpawnedHandle.IsValid())
	{
		Slot->ModuleState->OnTicketManagerSpawned.Remove(TicketManagerSpawnedHandle); // 0x140ffde10
		TicketManagerSpawnedHandle.Reset();
	}
	Super::LuauSlot201_UnbindNetVars(); // 0x1447534f0
}

// ctor 0x1453e23e0 (shipping; ULuauBehavior() 0x144748860 first)
UArenaSignUpComponent::UArenaSignUpComponent()
{
	// NOTE: shipping sets no ComponentName here (only the interface subobject pointers and two cleared qwords +0x470 / +0x478).
}
