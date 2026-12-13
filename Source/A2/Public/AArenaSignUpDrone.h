// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/EngineTypes.h"
#include "GameFramework/Actor.h"
#include "UImGuiDebuggable.h"
#include "UObject/NoExportTypes.h"
#include "AArenaSignUpDrone.generated.h"

class AActor;
class AVRPawn;
class USceneComponent;
class UStaticMeshComponent;

// shipping size 0x388
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AArenaSignUpDrone : public AActor, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	// Shipping +0x298..+0x2B7: IImGuiDebuggable base (0x20 bytes, I-side state modelled in UImGuiDebuggable.h).
	UPROPERTY()
	FVector DroneTargetLocation; // 0x02C0
	UPROPERTY()
	bool bWaitingForPawnToGrab = false; // 0x02D8
	UPROPERTY()
	bool bForcingPawnToGrab = false; // 0x02D9
	UPROPERTY()
	bool bPawnHasGrabbed = false; // 0x02DA
	UPROPERTY()
	bool bPawnHasBeenForcedToGrab = false; // 0x02DB
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bShouldAttachToFace = false; // 0x02DC
	UPROPERTY()
	float TimeLastAudioEventWasPlayed = 0.f; // 0x02E0
	UPROPERTY()
	int32 NumOfAudioEventsPlayed = 0; // 0x02E4
	UPROPERTY()
	int32 MaxNumOfAudioEventsPlayedBeforeForcingPlayerToGrab = 0; // 0x02E8
	UPROPERTY(Instanced)
	TObjectPtr<USceneComponent> RootSceneComponent; // 0x02F0
	UPROPERTY()
	TObjectPtr<AVRPawn> TargetPawn; // 0x02F8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> DroneMesh; // 0x0300
	UPROPERTY()
	bool bFlyingAwayAfterBringingPawnToArena = false; // 0x0308
	UPROPERTY()
	FVector FlyingAwayTargetPosition; // 0x0310
	UPROPERTY()
	FVector HeadAttachTargetPosition; // 0x0328
	UPROPERTY()
	int32 TimeOfRecentRelease = 0; // 0x0340
	UPROPERTY()
	FVector RecentReleaseVelocity; // 0x0348
	UPROPERTY()
	bool bRecentlyReleased = false; // 0x0360
	UPROPERTY()
	FVector TargetPositionAfterRecentRelease; // 0x0368
	UPROPERTY()
	float DistanceBetweenDroneAndFlyAwayLocation = 0.f; // 0x0380
	UPROPERTY()
	bool bIsAttachedToFace = false; // 0x0384
	UPROPERTY()
	bool bIsAttachingToFace = false; // 0x0385

	// ctor 0x1453e01f0 (ictor 0x145355db0 forwards the FObjectInitializer)
	AArenaSignUpDrone(const FObjectInitializer& ObjectInitializer);

	// vslot 114, 0x1453ea4c0
	virtual void BeginPlay() override;
	// vslot 115, 0x1450d22f0 (Super only)
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	// vslot 158, 0x14541bf70
	virtual void Tick(float DeltaSeconds) override;

	UFUNCTION()
	bool CheckIfPawnGrabbingDrone(); // thunk 0x1453574a0
	UFUNCTION()
	void ForcePawnToGrabDrone(); // thunk 0x145357510
	UFUNCTION()
	void KillDrone(); // thunk 0x145357ce0
	UFUNCTION()
	void OnTargetPawnEndPlay(AActor* Pawn, EEndPlayReason::Type EndPlayReason); // thunk 0x1453588a0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void PlayAudioForRequestingPlayerToGrab();
	UFUNCTION()
	void ResetPawnAfterDroneInteraction(); // thunk 0x145358a10
	UFUNCTION()
	void SetupPawnUponGrabbingDrone(); // thunk 0x145358a70
	UFUNCTION()
	void StartDroneFlyAway(); // thunk 0x145358ab0
};
