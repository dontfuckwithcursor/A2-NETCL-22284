// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Delegates/IDelegateInstance.h"
#include "A2Types.h"
#include "Subsystems/WorldSubsystem.h"
#include "UA2OnlineRosterSubsystem.generated.h"


class AAxPlayerState;
class AController;
class AGameModeBase;
class APlayerController;

// shipping size 0x58
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2OnlineRosterSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FUA2OnlineRosterUpdatedForBlueprintDelegate);
	UPROPERTY(BlueprintAssignable)
	FUA2OnlineRosterUpdatedForBlueprintDelegate UA2OnlineRosterUpdatedDelegate; // 0x0030

	UFUNCTION(BlueprintCallable, Category="A2")
	TMap<FString, FPlayerPresenceList> GetPlayersByPresence(); // thunk 0x145322d70

	virtual void Deinitialize() override;                    // slot 89, 0x1454b8cf0
	virtual void OnWorldBeginPlay(UWorld& InWorld) override; // slot 91, 0x1454cb880

private:
	void HandlePlayerStateUpdated(AAxPlayerState* PlayerState);                // shipping 0x1454de850
	void HandlePostLogin(AGameModeBase* GameMode, APlayerController* NewPlayer); // shipping 0x1454ac690
	void HandleLogout(AGameModeBase* GameMode, AController* Exiting);           // shipping 0x1454ac690 (identical body, COMDAT-folded)

	// Non-reflected members (shipping offsets)
	FDelegateHandle PlayerStateUpdatedHandle; // shipping +0x40
	FDelegateHandle PostLoginHandle;          // shipping +0x48
	FDelegateHandle LogoutHandle;             // shipping +0x50
};
