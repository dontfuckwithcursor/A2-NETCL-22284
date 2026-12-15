// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/Scene.h"
#include "Subsystems/WorldSubsystem.h"
#include "USpectatorManager.generated.h"

class ASpectatorCameraManagerPawn;
class APlayerController;

// shipping size 0x760
UCLASS(Blueprintable, BlueprintType)
class A2_API USpectatorManager : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, Transient, Category="A2")
	TArray<TObjectPtr<ASpectatorCameraManagerPawn>> SpectatorCameraManagerPawns; // 0x0030
	// slot 88, 0x145533380 (no Super call): bHideSpectators = false.
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	bool bHideSpectators = false; // shipping +0x40 (non-reflected; SetHideSpectators 0x14554d200)
	DECLARE_MULTICAST_DELEGATE(FOnHideSpectatorsChanged);
	FOnHideSpectatorsChanged OnHideSpectatorsChanged; // shipping +0x48 (non-reflected). Name INFERRED.
	UPROPERTY()
	FPostProcessSettings OriginalPostProcessSettings; // 0x0060

	/** shipping 0x14554e230: called by AVRPlayerController::EnableSpectatorMode. Saves 9 post-process values of the local
	 *  player's vrCamera into OriginalPostProcessSettings and toggles their bOverride_ flags, then sets VSync to bEnable. */
	void SetSpectatorPostProcessOverrides(bool bEnable);
	/** shipping 0x14554b4d0: copies the 9 values saved by SetSpectatorPostProcessOverrides back into the local vrCamera.
	 *  Leaves the bOverride_ flags and VSync alone. Called by UPostProcessSettingsProxy::Reset. Name reconstructed. */
	void RestoreSpectatorPostProcessSettings();
	/** shipping 0x1454aa300[22284] (SpectatorManager.cpp:38-53; name inferred; caller AVRPawn::Server_AttemptTakeOwnershipOfSpectatorManager
	 *  0x1455022C0[22284]): deferred-spawns USpectatorManagerSettings::SpectatorCameraManagerPawn at the controller's pawn, marks the player
	 *  state spectator, possesses the new pawn and destroys the old one. Added by mc helper #40 for AVRPawn. */
	void TakeOwnership(APlayerController* PlayerController);

	UFUNCTION(BlueprintCallable, Category="A2")
	static bool IsSpectating(); // thunk 0x14539b9f0
	// non-reflected static byte 0x149d7c619: set by the switch-to-spectator function 0x14552bab0 (SpectatorManager.cpp:47 log), cleared
	// by 0x14554c8a0. Neither is reconstructed yet, so it stays false. Name INFERRED.
	static bool bIsSpectating;
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetHideSpectators(bool bNewHideSpectators); // thunk 0x14539cad0
};
