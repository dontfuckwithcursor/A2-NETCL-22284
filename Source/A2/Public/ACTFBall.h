// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "ADiscEntity.h"
#include "Engine/HitResult.h"
#include "UObject/NoExportTypes.h"
#include "ACTFBall.generated.h"

class AA2CTFBase;
class AA2CTFBaseSocket;
class AA2CTFManager;
class AActor;
class AVRPawn;
class UGrabComponent;
class UHUDIndicatorComponent;
class UPrimitiveComponent;

// shipping size 0x770
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ACTFBall : public ADiscEntity
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<TSubclassOf<AActor>> InvalidPlacementActorTypes; // 0x0648
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UHUDIndicatorComponent> HUDIndicator; // 0x0658
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, ReplicatedUsing=OnRep_CurrentStateUpdated, Category="A2")
	ECTFTeamState CurrentState; // 0x0660
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<AA2CTFManager> CTFManager; // 0x0668
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Replicated, Category="A2")
	TObjectPtr<AA2CTFBase> Base; // 0x0670
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	FColor TeamColor; // 0x0678
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	int32 TeamIndex = 0; // 0x067C
	UPROPERTY(BlueprintAssignable)
	FOnCTFFlagStateChanged OnStateChanged; // 0x0680
	UPROPERTY(BlueprintAssignable)
	FCTFFlagActorDelegate OnFlagReturnedToBase; // 0x0690
	UPROPERTY(BlueprintAssignable)
	FCTFFlagActorDelegate OnFlagDropped; // 0x06A0
	UPROPERTY(BlueprintAssignable)
	FCTFFlagActorDelegate OnFlagStolen; // 0x06B0
	UPROPERTY(BlueprintAssignable)
	FOnFlagPlantFailed OnFlagPlantFailed; // 0x06C0
	UPROPERTY(Replicated)
	TObjectPtr<AVRPawn> PlantPawn; // 0x06D0

	ACTFBall(); // 0x14542d190

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void BeginPlay() override; // slot 114, 0x145435a90
	/** shipping 0x14544f380 (name INFERRED; called by AVRPawn::Server_NotifyBallGrabbed_Implementation 0x1455c3100). */
	void OnBallGrabbedServer(AVRPawn* Pawn);
	/** shipping 0x14544f5c0 (name INFERRED; called by AVRPawn::Server_NotifyBallReleased_Implementation 0x1455c3120). */
	void OnBallReleasedServer(AVRPawn* Pawn);
	// ---- non-reflected (CL 31419; names INFERRED; callers AA2CTFManager) ----
	/** 0x14543b350 (AA2CTFManager::PostInitializeComponents): manager / team binding, team delegates, HUD indicator colours. */
	void InitForManager(AA2CTFManager* InManager, const FColor& InTeamColor, int32 InTeamIndex);
	/** 0x14544d380 (AA2CTFManager::ResetToIdle): clears the plant pawn, moves back to the spawn transform, state Unplanted. */
	void ResetFlag();
	/** 0x14544efc0 (AA2CTFManager::StartPostGame): drops a carried / dropped flag back onto its base. */
	void ReturnFlagHome();
	/** 0x14545a3d0: CurrentState (rep index 22) + the transition broadcasts. */
	void SetFlagState(ECTFTeamState NewState);
	/** 0x14545c2f0: decides whether the local player may grab the flag (state, team, plant pawn) and runs the grab-invulnerability timer. */
	void RefreshFlag(bool bForce);
	/** 0x14545c770: shows or hides the HUD indicator for the local player's team and the flag state. */
	void UpdateIndicatorVisibility();
	/** 0x1454553c0 (authority only): drops ownership (physics sync owner cleared, OnServerReclaimOwnership), unfreezes, zeroes the
	 *  movement velocities and turns its simulation off. */
	void ReleaseFlagPhysics();

	FTimerHandle GrabInvulnTimerHandle; // shipping +0x6D8 (name INFERRED): RefreshFlag timer, rate = MatchConfig.FlagGrabInvulnOnPickup
	bool bGrabInvulnActive = false;     // shipping +0x6E0 (name INFERRED)
	FTimerHandle ThrusterDisableTimerHandle; // shipping +0x6E8 (name INFERRED): OnBallReleasedClient, rate = MatchConfig.FlagThrusterDisableTime
	bool bThrustersDisabledByFlag = false;   // shipping +0x6F0 (name INFERRED)
	/** 0x145450aa0: bInInclusionVolume = bInside when Volume is the manager's FlagInclusionVolume. */
	void SetInInclusionVolume(class AA2CTFInclusionVolume* Volume, bool bInside);
	/** 0x14544e050 (timer lambda, OutOfVolumeTimerHandle): carried / dropped -> InGame_Returned, Unplanted -> ResetFlag. */
	void OnOutOfVolumeTimerExpired();
	/** 0x14544bdc0 (timer, ThrusterDisableTimerHandle): gives the local pawn its thrusters back. */
	void OnThrusterDisableTimerExpired();
	/** 0x14543cb30: destroys the spawned base (rep index 23). */
	void DestroyBase();
	/** 0x145453ed0: spawns the team base at Transform, homes the flag on it and puts Pawn on the flag's team. */
	void SpawnBase(const FTransform& Transform, TSubclassOf<AA2CTFBase> BaseClass, AVRPawn* Pawn);
	/** 0x145439660: whether a base could go at Location (surface Normal), facing along the plant pawn's view. */
	ECTFFlagPlantResult CanPlantAt(const FVector& Location, const FVector& Normal);
	/** 0x14544faa0 (UA2CTFParticipantComponent::Server_PlantFlag). */
	ECTFFlagPlantResult TryPlantFlag(AVRPawn* Pawn, const FVector& Location, const FVector& Normal);
	/** 0x14545aa10 (HandleCollisionCTF with bRequireSocketToPlant): asks the server to plant in the nearest free socket whose
	 *  PlantRadius covers Point, else broadcasts OnFlagPlantFailed. */
	void TryPlantInNearbySocket(const FVector& Point);
	/** 0x14544fc00 (UA2CTFParticipantComponent::Server_PlantFlagInSocket). */
	void TryPlantFlagInSocket(AVRPawn* Pawn, const AA2CTFBaseSocket* Socket);
	/** 0x1454387d0: transform at Location whose Z is Normal and whose Y is the reverse of Forward projected onto the surface. */
	static FTransform MakePlantTransform(const FVector& Location, const FVector& Normal, const FVector& Forward);

	FTransform HomeTransform;                  // shipping +0x700 (name INFERRED): root ComponentToWorld at BeginPlay, restored by ResetFlag
	FTimerHandle OutOfVolumeTimerHandle;       // shipping +0x760 (name INFERRED): 3 s after leaving the inclusion volume
	bool bNonReflected_768 = false;            // shipping +0x768: cleared by OnBallReleasedClient
	bool bInInclusionVolume = false;           // shipping +0x769 (name INFERRED)

	UFUNCTION(BlueprintCallable, Category="A2")
	void EndScoreSequence(); // thunk 0x1453574f0
	UFUNCTION()
	void HandleCollisionCTF(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit); // thunk 0x145357ac0
	UFUNCTION()
	void OnBallGrabbedClient(UGrabComponent* GrabComponent); // thunk 0x145358180
	UFUNCTION()
	void OnBallReleasedClient(UGrabComponent* GrabComponent); // thunk 0x145358210
	UFUNCTION()
	void OnBeginMatchPreGameCountdown(); // thunk 0x1453582a0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnFlagReturnStarted();
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnFlagScored();
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnFlagScoredAuthority();
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnFlagScoredRemote();
	UFUNCTION()
	void OnPawnJoinedTeam(int32 PawnTeamIndex, AVRPawn* Pawn); // thunk 0x145358680
	UFUNCTION()
	void OnPawnLeftTeam(int32 PawnTeamIndex, AVRPawn* Pawn); // thunk 0x145358750
	UFUNCTION()
	void OnRep_CurrentStateUpdated(ECTFTeamState OldState); // thunk 0x145358820
	UFUNCTION(BlueprintCallable, Category="A2")
	void ReturnFlagToBase(); // thunk 0x145358a50
};
