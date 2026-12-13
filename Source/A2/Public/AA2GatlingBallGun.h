// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/TimerHandle.h"
#include "GameFramework/Actor.h"
#include "InputCoreTypes.h"
#include "UObject/NoExportTypes.h"
#include "AA2GatlingBallGun.generated.h"

class AActor;
class AVRPawn;
class UA2LODComponent;
class UA2PhysicsSync;
class UA2SoundComponent;
class UAkAudioEvent;
class UGrabComponent;
class UGrabbableComponent;
class UInstancedStaticMeshComponent;
class UMetaXRHapticClip;
class UStaticMeshComponent;

// shipping size 0x418
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2GatlingBallGun : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY()
	bool bInstancedAmmoInitialized = false; // 0x02A0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> Mesh; // 0x02A8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UInstancedStaticMeshComponent> AmmoISM; // 0x02B0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> GunSoundComponent; // 0x02B8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UGrabbableComponent> GrabbableComponent; // 0x02C0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2LODComponent> LODComponent; // 0x02C8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2PhysicsSync> PhysicsSync; // 0x02D0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	TArray<TObjectPtr<AActor>> PooledAmmoActors; // 0x02D8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	TArray<TObjectPtr<AActor>> ActiveAmmoActors; // 0x02E8
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_AmmoCount, Category="A2")
	int32 AmmoCount = 0; // 0x02F8
	UPROPERTY()
	int32 LastAmmoCount = 0; // 0x02FC
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 MaxAmmoCount = 0; // 0x0300
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 FireMode = 0; // 0x0304
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float FireRate = 0.f; // 0x0308
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float ShotSpeed = 0.f; // 0x030C
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float ReloadSpeedPerBullet = 0.f; // 0x0310
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSubclassOf<AActor> BulletClass; // 0x0318
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector BulletRelativeStartLocation; // 0x0320
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector FallbackPoolingLocation; // 0x0338
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	FVector CurrentPoolingLocation; // 0x0350
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	float TimeLastBulletFired = 0.f; // 0x0368
	UPROPERTY()
	bool bLocalTriggerState = false; // 0x036C
	UPROPERTY()
	bool bServerTriggerState = false; // 0x036D
	UPROPERTY(Replicated)
	bool bGunReloading = false; // 0x036E
	UPROPERTY()
	int32 AmmoCountWhenReloadStarted = 0; // 0x0370
	UPROPERTY()
	int32 PreviousAmmoCount = 0; // 0x0374
	UPROPERTY(Instanced)
	TObjectPtr<UGrabComponent> LastGrabber; // 0x0378
	UPROPERTY()
	FTimerHandle ServerReloadTimerHandle; // 0x0380
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> ShootingSound; // 0x0388
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> ReloadSound; // 0x0390
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> TriggerSound; // 0x0398
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FVector AmmoISMBulletOffset; // 0x03A0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<UMetaXRHapticClip> HapticMoveLoop; // 0x03B8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<UMetaXRHapticClip> HapticShootClip; // 0x03C0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<UMetaXRHapticClip> HapticTriggerClip; // 0x03C8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<UMetaXRHapticClip> HapticBallReloadClip; // 0x03D0

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable, Category="A2")
	AActor* LoadBulletBeforeShooting(const FVector& BulletLocation); // thunk 0x14531d9e0
	UFUNCTION()
	void OnGrabbedCallback(UGrabComponent* GrabComponent); // thunk 0x14531dfa0
	UFUNCTION()
	void OnProcessHeldCallback(UGrabComponent* GrabComponent); // thunk 0x14531e030
	UFUNCTION()
	void OnReleasedCallback(UGrabComponent* GrabComponent); // thunk 0x14531e150
	UFUNCTION()
	void OnRep_AmmoCount(); // thunk 0x14531e1e0
	UFUNCTION()
	void OnTriggerActionCallback(AVRPawn* OwnerPawn, UGrabComponent* Grabber, bool bActionState, EControllerHand Hand); // thunk 0x14531e2a0
	UFUNCTION(BlueprintCallable, Category="A2")
	void PutAmmoActorBackInMagazine(AActor* AmmoActor); // thunk 0x14531e4d0
	UFUNCTION()
	void ReloadOneBullet(); // thunk 0x14531e670
	UFUNCTION()
	void ReloadWeapon(); // thunk 0x14531e690
	UFUNCTION()
	void ReloadWeaponOnRelease(UGrabComponent* GrabComponent); // thunk 0x14531e6b0
	UFUNCTION()
	void UpdateServerTriggerStateOnServer(bool bNewTriggerState, const FVector& Start, const FVector& AimDirection); // thunk 0x14531ec40
};
