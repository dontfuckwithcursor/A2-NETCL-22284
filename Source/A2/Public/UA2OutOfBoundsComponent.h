// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UA2OwningConnectionInterface.h"
#include "NetVarRef.h"
#include "UA2OutOfBoundsComponent.generated.h"

class AA2TowBot;
class AActor;
class AVRPawn;

// shipping size 0x1E0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2OutOfBoundsComponent : public UActorComponent, public IA2OwningConnectionInterface
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPlayerReturnedToBoundsDelegate, AVRPawn*, PlayerPawn);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPlayerOutOfBoundsDelegate, AVRPawn*, PlayerPawn);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPlayerOutOfBoundsZoneDelegate, EA2PlayerZoneType, ZoneType);
	UPROPERTY(Transient)
	TObjectPtr<AVRPawn> VRPawn; // 0x00D8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float BigChinTickPeriod = 0.f; // 0x00E0
	UPROPERTY(EditAnywhere, Category="A2")
	float TraceDownDistance = 0.f; // 0x00F0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float SummonTowBotDuration = 0.f; // 0x00FC
	UPROPERTY(BlueprintAssignable)
	FPlayerOutOfBoundsDelegate OnPlayerOutOfBounds; // 0x0110
	UPROPERTY(BlueprintAssignable)
	FPlayerReturnedToBoundsDelegate OnPlayerReturnedToBounds; // 0x0120
	UPROPERTY(EditDefaultsOnly, Category="A2")
	EA2PlayerZoneType ActiveZoneType; // 0x0130
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float LocationHistoryTickPeriod = 0.f; // 0x0184
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float MaximumRandomDistanceToTry = 0.f; // 0x0188
	UPROPERTY(EditAnywhere, Category="A2")
	float OutOfBoundsDuration = 0.f; // 0x01A4
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EA2OutOfBoundsMode OutOfBoundsMode; // 0x01A8
	UPROPERTY(EditAnywhere, Category="A2")
	float PlayerSphereRadius = 0.f; // 0x01B8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float DistanceToSpawnTowBotInFrontOfPlayer = 0.f; // 0x01C8
	UPROPERTY(Transient)
	TObjectPtr<AA2TowBot> TowBot; // 0x01D0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<AA2TowBot> TowBotClass; // 0x01D8

	UFUNCTION(BlueprintPure, Category="A2")
	AA2TowBot* GetTowBot() const; // thunk 0x1453231d0
	UFUNCTION()
	void OnGravityModifiersChanged(const TArray<FA2Gravity>& GravityModifiers); // thunk 0x145323680
	UFUNCTION()
	void OnPlayerEnteredArena(const FString& listenerOcclusionZone); // thunk 0x145323af0
	UFUNCTION()
	void OnPlayerLeftArena(const FString& listenerOcclusionZone); // thunk 0x145323b90
	UFUNCTION()
	void OnTowBotDestroyed(AActor* DestroyedActor); // thunk 0x145323c30
	UFUNCTION()
	void OnTowBotGrabbed(AA2TowBot* GrabbedTowBot); // thunk 0x145323cc0
	UFUNCTION()
	void OnTowBotReleased(AA2TowBot* GrabbedTowBot); // thunk 0x145323d50

	UA2OutOfBoundsComponent();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// IA2OwningConnectionInterface (secondary vtable at +0xA8)
	virtual void OnClientOwningConnectionInteraction(AVRPawn* InstigatorPawn, uint8 Argument) override;
	virtual void OnServerOwningConnectionInteraction(AVRPawn* InstigatorPawn, uint8 Argument) override;

private:
	/** Timer callback 0x1453F1960[22284] (fires OutOfBoundsDuration after the player lost all gravity modifiers). */
	void OnOutOfBoundsTimerExpired();
	/** 0x145485fe0: recovery action used when OutOfBoundsMode == 1 (name not in the binary; reconstructed in the .cpp). */
	void HandleOutOfBoundsRecovery();
	/** 0x145484a40: switches to NewMode (BeginPlay forces a re-apply by setting Max first); reconstructed in the .cpp. */
	void SetOutOfBoundsMode(EA2OutOfBoundsMode NewMode);
	/** 0x145476a00: sphere sweep (ECC_Pawn, radius PlayerSphereRadius when Radius <= 0) ignoring the pawn; true when nothing blocks. */
	bool SweepIsClear(const FVector& Start, const FVector& End, FHitResult& OutHit, float Radius = -1.f) const;
	/** CL 31419 0x145488550 (Now = world time): tracks floor contact and, every BigChinTickPeriod, the last safe location above the player. */
	void TickBigChin(float Now);
	/** CL 31419 0x145490740 (Now = world time): clears the trail once back on the floor; every LocationHistoryTickPeriod records a
	 *  sweep-connected trail back to the last safe location and trims it to the first point the player can see. */
	void TickLocationHistory(float Now);
	/** CL 31419 0x14548fda0: holding right big booster or left brake for SummonTowBotDuration while out of bounds runs the recovery. */
	void TickRecoveryInput();
	/** CL 31419 0x1454849d0: RecoveryPath = Path, pushed to the tow bot and (from a client) to the server. */
	void UpdateRecoveryPath(const TArray<FVector>& Path);
	/** 0x1453ED100[22284]: adopts TowBot and listens for its destruction, grab and release. */
	void BindTowBot(AA2TowBot* NewTowBot);
	friend class AVRPawn;
	friend class AA2TowBot;
	friend class UBasicBoostComponent; // BeginPlay 0x145564b30 binds OnActiveZoneTypeChanged

	// Non-reflected members (shipping offsets)
	FNetVarSubscriptionHandle OutOfBoundsModeSubscription; // shipping +0xB0 (config.outOfBoundsSettings.outOfBoundsMode; Registry null until BeginPlay subscribes)
	bool bOutOfBoundsTimerFired = false; // shipping +0xD0
	FPlayerOutOfBoundsZoneDelegate OnActiveZoneTypeChanged; // shipping +0x100 (broadcast with ActiveZoneType)
	bool bTrackLocationHistory = false; // shipping +0x148 (set when the player leaves gravity; cleared when the tow bot is grabbed)
	bool bIsOutOfBounds = false; // shipping +0x1A0
	FTimerHandle OutOfBoundsTimerHandle; // shipping +0x1B0
	float NextBigChinTime = 0.f; // shipping +0xE4 (world time of the next BigChin sample)
	bool bLowerBodyCollidingCached = false; // shipping +0xE8 (VRPawn bLowerBodyColliding at the last tick)
	float LostFloorContactTime = 0.f; // shipping +0xEC (world time when the floor contact was lost)
	float LeftRecoveryHoldDeadline = 0.f; // shipping +0xF4 (left brake held: world time the recovery runs)
	float RightRecoveryHoldDeadline = 0.f; // shipping +0xF8 (right big booster held: world time the recovery runs)
	TArray<FVector> LocationHistory; // shipping +0x138
	FVector LastSafeLocation = FVector::ZeroVector; // shipping +0x150
	FVector LastHistoryCandidate = FVector::ZeroVector; // shipping +0x168
	float NextLocationHistoryTime = 0.f; // shipping +0x180 (world time of the next trail sample)
	TArray<FVector> RecoveryPath; // shipping +0x190 (the tow bot follows it in reverse)
	float CurrentRandomDistance = 0.f; // shipping +0x1BC
	float RandomDistanceStep = 100.f; // shipping +0x1C0
	float InitialRandomDistance = 500.f; // shipping +0x1C4
};
