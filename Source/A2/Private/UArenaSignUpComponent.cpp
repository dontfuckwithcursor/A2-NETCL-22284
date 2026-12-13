// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1453e7ca0): cited-game function CHANGED since CL 22284 (0x1446cd5e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14537ee30); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14540df20): owned function CHANGED since CL 22284 (0x145391110); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453980f0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453b3ec0); re-reconstruct from the 31419 binary
// NOTE: Done: GetTicketManager (inlined in thunk 0x145357630). ctor 0x1453e23e0 only sets up ULuauBehavior/ILuauPlugin internals
// NOTE:   and zeroes the native members +0x470/+0x478, so no explicit ctor is declared. BeginPlay (slot 118) is the shared Super thunk.
// NOTE: Left (ULuauBehavior doesn't declare its game virtuals yet, see SandboxEngine/Private/ULuauBehavior.cpp NOTE):
// NOTE:   slot 198 0x1453b3ec0[22284]: Super (empty); ArenaSignUpActor = Cast<AArenaSignUpActor>(GetAttachParent()->GetOwner());
// NOTE:     if set: Slot = Cast<AModuleSlot>(ArenaSignUpActor->GetOwner()); if set: handle(+0x478) =
// NOTE:     Slot->ModuleState->[native multicast at UModuleState +0x6E8, undeclared].AddUFunction(this, FName("GetTicketManager"))
// NOTE:     (0x14537ee30[22284] = TMulticastDelegate::AddUFunction).
// NOTE:   slot 199 0x14540df20: Super thunk.
// NOTE:   slot 200 0x1453980f0[22284]: if Slot && Slot->ModuleState && handle: ModuleState->[+0x6E8].Remove(handle) (0x140ffde10); handle = {};
// NOTE:     then Super (0x1453e7ca0).
#include "UArenaSignUpComponent.h"
#include "AArenaSignUpActor.h"
#include "AModuleSlot.h"
#include "ATicketManager.h"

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

// ctor 0x1453e23e0 (shipping; ULuauBehavior() 0x144748860 first)
UArenaSignUpComponent::UArenaSignUpComponent()
{
	// NOTE: shipping sets no ComponentName here (only the interface subobject pointers and two cleared qwords +0x470 / +0x478).
}
