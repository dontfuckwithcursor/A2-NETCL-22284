// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UServerSwitcherComponent.generated.h"


// shipping size 0xB0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UServerSwitcherComponent : public UActorComponent
{
	GENERATED_BODY()

public:

	UFUNCTION(Server, Reliable, WithValidation)
	void RequestServerTravel(const FString& map); // thunk 0x145397cb0

	virtual void BeginPlay() override;                                       // slot 118, 0x1453ed5b0
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 119, 0x1453f7fe0

	// Non-reflected (shipping +0xA8): the ALevelSwitcher::OnLevelSwitchRequested binding added by BeginPlay. Name INFERRED.
	FDelegateHandle LevelSwitchRequestedHandle;
};
