// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Shared A2 NetVars helpers (non-reflected).
#pragma once

#include "CoreMinimal.h"
#include "NetVarRef.h"
#include "NetVarSubscriptionRegistry.h"
#include "UNetVarSystem.h"
#include "UNetVarsManager.h"
#include "U_Interface_NetVarSystem.h"
#include "Engine/World.h"

class UObject;

/** shipping 0x14545b3b0 (callers AVRPawn::EndPlay 0x1454e7f30[22284], AAxGameState::EndPlay, UA2OutOfBoundsComponent::EndPlay,
 *  UPropMovementComponent::EndPlay): Listener's world -> UNetVarsManager (global override first, 0x144794cd0) -> netVarSystem (+0x58);
 *  when there is one, its subscription registry (+0x80) unregisters a copy of Handle for Listener (0x1446f83f0). Handle is passed by value
 *  (the callee frees its FString). Name INFERRED. */
A2_API void A2UnsubscribeNetVar(UObject* Listener, FNetVarSubscriptionHandle Handle);

/** Header template (shipping instances 0x1453d3640[22284] bool / 0x1453d2fe0[22284] number, plus the UPropMovementComponent bindings): Listener's world ->
 *  UNetVarsManager -> netVarSystem root (0x1411a14a0); the leaf config.<Group>.<Key> of type TNode is found or created with the type's default
 *  (0x1453cfec0[22284] -> 0x14542fda0[22284] -> 0x1446a0a80[22284]); a value subscription calling Callback(value) is registered (0x144652bb0[22284]) and the leaf ref is
 *  released. The callback is not run here. Name INFERRED. */
template<typename TNode, typename TValue>
FNetVarSubscriptionHandle A2SubscribeConfigValue(UObject* Listener, const FName& Group, const FName& Key, uint8 ValueTypeId, TFunction<void(const TValue&)> Callback)
{
	UNetVarSystem* NetVarSystem = UNetVarsManager::Get(Listener->GetWorld())->netVarSystem; // +0x58
	static const FName NAME_Config(TEXT("config")); // qword_149C545F0
	const FNetVarRef Leaf = FNetVarRef::FindOrAddLeaf<TNode>(FNetVarRef::FindOrAddObject(NetVarSystem->GetRootRef(), NAME_Config, Group), Key);
	return NetVarSystem->SubscriptionManager->SubscribeValue<TNode, TValue>(Leaf, Listener, ValueTypeId, MoveTemp(Callback)); // system +0x30
}
