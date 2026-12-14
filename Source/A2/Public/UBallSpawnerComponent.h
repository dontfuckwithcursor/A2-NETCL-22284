// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "UImGuiDebuggable.h"
#include "ULuauBehavior.h"
#include "UObject/NoExportTypes.h"
#include "UBallSpawnerComponent.generated.h"

class AActor;
class ADiscEntity;
class UA2PhysicsSync;

// shipping size 0x730
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UBallSpawnerComponent : public ULuauBehavior, public IImGuiDebuggable
{
	GENERATED_BODY()
public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPlayerHitLuauDelegate, ADiscEntity*, Disc, const FLuauPhysicsObjectData&, Data);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnBallGrounded);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDiscWasSpawnedWithDiscArg, ADiscEntity*, Disc);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDiscSpawnedFromLocal, ADiscEntity*, Disc);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDiscBeingDestroyed, ADiscEntity*, Disc);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FDiscWasSpawned);
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	bool bShouldSpawnBallFrozen = false; // 0x0470
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bIsRunningGamemodeTests = false; // 0x0471
	UPROPERTY(Instanced)
	TObjectPtr<UA2PhysicsSync> QueuedGroundedDisc; // 0x0478
	UPROPERTY()
	TObjectPtr<AActor> QueuedGroundedDiscOwner; // 0x0488
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TSubclassOf<AActor> DiscClass; // 0x0498
	UPROPERTY(EditAnywhere, Category="A2")
	TMap<FName, TSubclassOf<AActor>> AlternateDiscClasses; // 0x04A0
	UPROPERTY(VisibleAnywhere, Category="A2")
	TArray<TObjectPtr<AActor>> SpawnedBalls; // 0x04F0
	UPROPERTY()
	FVector PreResetPosition; // 0x0550
	UPROPERTY()
	FVector PreOffsetPosition; // 0x0568
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TObjectPtr<ADiscEntity> Disc; // 0x0580
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool ListenForBallGrounded = false; // 0x0588
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bBallWasGrounded = false; // 0x0589
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bListeningToBallRolling = false; // 0x058A
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bSmoothlyResetting = false; // 0x058B
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bSmoothlyOffsetting = false; // 0x058C
	UPROPERTY(BlueprintReadWrite, Category="A2")
	float SmoothOffsetLength = 0.f; // 0x0590
	UPROPERTY(BlueprintReadWrite, Category="A2")
	float SmoothResetLength = 0.f; // 0x0594
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FVector SmoothOffsetDestination; // 0x0598
	UPROPERTY()
	FVector SmoothOffsetStartPosition; // 0x05B0
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bSmoothlySpinning = false; // 0x05C8
	UPROPERTY(BlueprintReadWrite, Category="A2")
	float SmoothSpinLength = 0.f; // 0x05CC
	UPROPERTY(BlueprintReadWrite, Category="A2")
	float SmoothSpinSpeed = 0.f; // 0x05D0
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FRotator SmoothSpinDestination; // 0x05D8
	UPROPERTY()
	FRotator SmoothSpinStartPosition; // 0x05F0
	UPROPERTY()
	bool bWaitingForBallNetGUID = false; // 0x0608
	UPROPERTY()
	int32 SmoothResetStartTime = 0; // 0x0610
	UPROPERTY()
	int32 SmoothSpinStartTime = 0; // 0x0614
	UPROPERTY()
	FVector SmoothResetStartPosition; // 0x0618
	UPROPERTY()
	FQuat SmoothSpinStartRotation; // 0x0630
	UPROPERTY()
	int32 SmoothOffsetStartTime = 0; // 0x0650
	UPROPERTY(BlueprintAssignable)
	FDiscWasSpawned DiscWasSpawned; // 0x0658
	UPROPERTY(BlueprintAssignable)
	FDiscBeingDestroyed DiscBeingDestroyed; // 0x0668
	UPROPERTY(BlueprintAssignable)
	FDiscSpawnedFromLocal DiscSpawnedFromLocal; // 0x0678
	UPROPERTY(BlueprintAssignable)
	FDiscWasSpawnedWithDiscArg DiscWasSpawnedWithDiscArg; // 0x0688
	UPROPERTY(BlueprintAssignable)
	FOnBallGrounded OnBallGrounded; // 0x06F8
	UPROPERTY(BlueprintAssignable, Category="A2")
	FPlayerHitLuauDelegate PlayerHitLuau; // 0x0708
	UPROPERTY()
	bool bShouldFreezeBallUponReset = false; // 0x0718

	UFUNCTION(BlueprintCallable, Category="A2")
	virtual void AddSmoothOffset(const FVector& Offset); // thunk 0x14535cf60
	UFUNCTION(BlueprintCallable, Category="A2")
	void AddSmoothOffsetFromClient(ADiscEntity* LocalDisc, const FVector& Offset); // thunk 0x14535cff0
	UFUNCTION(BlueprintCallable, Category="A2")
	virtual void AddSmoothOffsetOverTime(const FVector& Offset, float Seconds); // thunk 0x14535d0d0 (vslot 217, 0x1453e77f0)
	UFUNCTION(BlueprintCallable, Category="A2")
	void AddSmoothSpinOverTime(float SpinSpeed, float Seconds); // thunk 0x14535d1b0
	UFUNCTION(BlueprintCallable, Category="A2")
	void BeginListeningForBallGrounded(); // thunk 0x14535d2b0
	UFUNCTION()
	void CheckForDeletedBalls(); // thunk 0x14535d2d0
	UFUNCTION()
	void CheckIfBallGroundedUponHit(const FHitResult& Hit, const FVector& OldVelocity); // thunk 0x14535d2f0
	UFUNCTION(BlueprintCallable, Category="A2")
	void DestroyBall(ADiscEntity* Entity); // thunk 0x14535d530
	UFUNCTION(BlueprintCallable, Category="A2")
	void DiscWasHit(); // thunk 0x14535d5e0
	UFUNCTION(BlueprintCallable, Category="A2")
	FVector GetActorLocationLuau(); // thunk 0x1434ab1c0
	UFUNCTION(BlueprintCallable, Category="A2")
	FVector GetForwardVectorLuau(); // thunk 0x14535d6c0
	UFUNCTION(BlueprintCallable, Category="A2")
	ADiscEntity* GetSpawnedBall(); // thunk 0x14535d780
	UFUNCTION(BlueprintCallable, Category="A2")
	FVector GetUpVectorLuau(); // thunk 0x14535d7b0
	UFUNCTION(BlueprintCallable, Category="A2")
	void GravitateBall(); // thunk 0x14535d870
	UFUNCTION(BlueprintCallable, Category="A2")
	virtual void KillBall(int32 Index); // thunk 0x14535d890
	UFUNCTION(BlueprintCallable, Category="A2")
	void KillPersonalBall(int32 PlayerIndex); // thunk 0x14535d920
	UFUNCTION(BlueprintCallable, Category="A2")
	void KillPersonalBallUsingDisc(ADiscEntity* DiscToDestroy); // thunk 0x14535d9b0
	UFUNCTION(BlueprintCallable, Category="A2")
	void PlaceBallOneUnitAboveFloor(); // thunk 0x14535dbb0
	UFUNCTION(BlueprintCallable, Category="A2")
	void PlaceBallOnFloor(); // thunk 0x14535db90
	UFUNCTION()
	void ProcessQueuedGrounding(); // thunk 0x14535d5e0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ResetBall(); // thunk 0x14535dea0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ResetBallTo(const FVector& Position); // thunk 0x14535dec0
	UFUNCTION()
	void ResetHeartBall(); // thunk 0x14535df50
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void ResetHeartBall_Server(); // thunk 0x14535df70
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetIfShouldFreezeBallUponReset(bool bShould); // thunk 0x14535dfb0
	UFUNCTION(BlueprintCallable, Category="A2")
	virtual void SmoothResetBall(); // thunk 0x14535e400
	UFUNCTION(BlueprintCallable, Category="A2")
	virtual void SmoothResetBallOverTime(float Seconds); // thunk 0x14535e420 (vslot 216, 0x145418630)
	UFUNCTION(BlueprintCallable, Category="A2")
	virtual void SpawnBall(bool CanSpawnMany, const FVector& OverrideSpawnLocation); // thunk 0x14535e560
	UFUNCTION(BlueprintCallable, Category="A2")
	void SpawnBallTest(const TArray<FBallSpawnParameters>& Parameters); // thunk 0x14535e650
	UFUNCTION(BlueprintCallable, Category="A2")
	ADiscEntity* SpawnBallWithParameters(FBallSpawnParameters Parameters); // thunk 0x14535e770 (by value in the 31419 reflection; impl 0x1454194f0 writes TargetPlayerIndex in place)
	UFUNCTION(BlueprintCallable, Category="A2")
	ADiscEntity* SpawnHeartBall(const FVector& HandLocation); // thunk 0x14535e880
	UFUNCTION(BlueprintCallable, Category="A2")
	virtual ADiscEntity* SpawnPersonalBall(const FBallSpawnParameters& PlayerIndex, bool bShouldKillOtherPersonalBalls, bool bCanSpawnMany); // thunk 0x14535e920
	UFUNCTION(BlueprintCallable, Category="A2")
	virtual void SpawnSinglePersonalBall(int32 PlayerIndex); // thunk 0x14535eac0
	UFUNCTION(BlueprintCallable, Category="A2")
	void StopListeningForBallGrounded(); // thunk 0x14535eb50

	UBallSpawnerComponent();

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// Non-reflected members (shipping offsets)
	bool bHasQueuedGrounding = false; // shipping +0x480
	TMap<int32, TArray<TWeakObjectPtr<AActor>>> PersonalBalls; // shipping +0x500 (player index -> that player's personal balls)
	float WaitingForBallNetGUIDTime = 0.f; // shipping +0x5AC
	// shipping +0x5F8: the pending spawn requests (FGuid -> promise of the spawned ball). The events are dispatched synchronously off clients, so
	// the result is ready when SpawnBallWithParameters reads it.
	TMap<FGuid, TWeakObjectPtr<ADiscEntity>> SpawnRequests;
	bool bSpawnRequestOpen = false;
	// net event handlers (slot 199 listeners)
	void HandleSpawnBallWithParametersServer(FGuid RequestId, FBallSpawnParameters Parameters); // 0x1453c29b0[22284]
	void HandleDestroyBallServer(FGuid RequestId, ADiscEntity* Entity);                         // 0x1453f3870
	void ReleaseBall(ADiscEntity* Entity);                                                       // CL 31419 0x1453f3cf0 (name INFERRED)
	void HandleAfterSpawnBall(FGuid RequestId, ADiscEntity* Entity);                            // 0x1453b3b10[22284]
	FString CachedSlotID; // shipping +0x670 (copy of ObjectPrefabComponent->Gamemode->AttachedSlot->SlotID)

	virtual void LuauSlot196_OnGameDataChanged() override;                       // slot 196, 0x1453aa250[22284]
	virtual void LuauSlot198_BindServerData() override;                          // slot 198, 0x1453c0dc0[22284]
	virtual void LuauSlot200_BindGameData() override;                            // slot 200, 0x145391120[22284]
	virtual void LuauSlot201_UnbindNetVars() override;                           // slot 201, 0x1453e7cb0
	virtual void LuauSlot204_BuildDefaults(FNetworkedObject* Defaults) override; // slot 204, 0x1453a66a0[22284] (no Super call); 193 = Super thunk

private:
	FString AttachedSlotID; // shipping +0x670 (the gamemode's attached slot ID, copied by slots 197 / 199)
};
