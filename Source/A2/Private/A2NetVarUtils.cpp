// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1446f83f0): cited-game function CHANGED since CL 22284 (0x14467c280); re-reconstruct from the 31419 binary
#include "A2NetVarUtils.h"
#include "NetVarSubscriptionRegistry.h"
#include "UNetVarSystem.h"
#include "UNetVarsManager.h"
#include "Engine/World.h"

// 0x14545b3b0
void A2UnsubscribeNetVar(UObject* Listener, FNetVarSubscriptionHandle Handle)
{
	UNetVarSystem* NetVarSystem = UNetVarsManager::Get(Listener->GetWorld())->netVarSystem; // vtable +0x188 GetWorld, manager +0x58
	if (NetVarSystem != nullptr)
	{
		NetVarSystem->SubscriptionRegistry->Unregister(Listener, Handle); // +0x80, 0x1446f83f0
	}
}
