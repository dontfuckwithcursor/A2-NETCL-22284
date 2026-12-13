// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AGrabbableActor.generated.h"

class UGrabbableComponent;

// shipping size 0x2B0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AGrabbableActor : public AActor
{
	GENERATED_BODY()

public:
	// ctor 0x14555d730 (default ctor: InternalConstructor 0x145378eb0 does not forward the initializer)
	AGrabbableActor();

	UPROPERTY(Instanced)
	TObjectPtr<UGrabbableComponent> grabbableComp; // 0x02A0

	// Non-reflected. The ctor (0x145495f4d[22284]) stores 0; no reader found in the ctor/vtable. Follows grabbableComp directly (no pad needed).
	bool bUnknown2A0 = false; // shipping +0x2A0
};
