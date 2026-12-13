// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UA2GamemodeOptimizerComponent.generated.h"

class AActor;
class AModuleSlot;
class UA2GamemodeOptimizerManagerComponent;

// shipping size 0xC0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2GamemodeOptimizerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<AActor> OwningActor; // 0x00A8
	UPROPERTY()
	TObjectPtr<AModuleSlot> OwningSlot; // 0x00B0
	UPROPERTY(Instanced)
	TObjectPtr<UA2GamemodeOptimizerManagerComponent> Manager; // 0x00B8
};
