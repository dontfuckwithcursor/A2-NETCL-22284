// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UHUDIndicatorManagerComponent.generated.h"

class UHUDIndicatorComponent;

// shipping size 0xB8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UHUDIndicatorManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TArray<TObjectPtr<UHUDIndicatorComponent>> Components; // 0x00A8

	UHUDIndicatorManagerComponent(); // 0x145466830 (ICF-shared with UReactiveHitManagerComponent)

	virtual void BeginPlay() override; // slot 118, 0x144752a70 (folded jmp Super)
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121, 0x14548c0b0
};
