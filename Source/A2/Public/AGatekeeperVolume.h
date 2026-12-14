// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "NetVarRef.h"
#include "AGatekeeperVolume.generated.h"

class AActor;
class AVRPawn;
class UA2OnlineCommunicationsComponent;
class UBoxComponent;
class UPrimitiveComponent;
class USceneComponent;
class UStaticMeshComponent;

// shipping size 0x340
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AGatekeeperVolume : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<AVRPawn> SavedPawn; // 0x02A0
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> GateCollider; // 0x02A8
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	TArray<TObjectPtr<UBoxComponent>> GateColliders; // 0x02B0
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> PermCheckerCollider; // 0x02C0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EStationDashboardPermission PermissionName = (EStationDashboardPermission)38; // 0x02C8 (ctor 0x14542d600)
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> LockedIndicators; // 0x02D0
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<USceneComponent> RootSceneComponent; // 0x02E0
	bool bPawnOverlapping = false; // shipping +0x2E8 (non-reflected; guard for PermCheckerOverlapped/EndOverlapped)
	uint8 Pad_02E9[0x7] = {};
	FNetVarSubscriptionHandle GateKeeperSubscription; // shipping +0x2F0 (non-reflected; config.gateKeeperVolumes, BeginPlay 0x1454360b0). Name INFERRED.
	bool bLockedByType[4] = {}; // shipping +0x310..+0x313 (non-reflected; one lock per EGatekeeperType, read by IsVolumeLocked 0x145443430)
	UPROPERTY(EditAnywhere, Category="A2")
	EGatekeeperType GatekeeperType; // 0x0314
	UPROPERTY(Instanced)
	TObjectPtr<UA2OnlineCommunicationsComponent> CommunicationsComponent; // 0x0318
	FString ActiveChannelId; // shipping +0x320 (non-reflected; set from VolumeChannelId by PermCheckerOverlapped)
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	FString VolumeChannelId = TEXT("GateChannel"); // 0x0330

	AGatekeeperVolume(); // 0x14542d600
	virtual void BeginPlay() override; // slot 114, 0x1454360b0
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 115, 0x14543d9b0
	// 0x14543ec90: rebuilds LockedIndicators from the static mesh components named LockedIndicator*. Name INFERRED.
	void CollectLockedIndicators();

	UFUNCTION()
	void HandleNetVarUpdate(); // thunk 0x145375aa0
	UFUNCTION()
	bool IsVolumeLocked() const; // thunk 0x145375b80
	UFUNCTION()
	void PermCheckerEndOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x145376060
	UFUNCTION()
	void PermCheckerOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x1453761c0
};
