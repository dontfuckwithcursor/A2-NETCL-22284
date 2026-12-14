// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AGravityBoxActor.generated.h"

class AActor;
class UBoxComponent;
class AVRPawn;

// shipping size 0x2E0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AGravityBoxActor : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	float ArenaZone = 0.f; // 0x02A0
	UPROPERTY(EditAnywhere, Category="A2")
	float TransitionZone = 0.f; // 0x02A4
	UPROPERTY(EditAnywhere, Category="A2")
	float ThrusterZone = 0.f; // 0x02A8
	UPROPERTY(EditAnywhere, Category="A2")
	bool DisableReorientation = false; // 0x02AC
	UPROPERTY(EditAnywhere, Category="A2")
	bool EnableLerpReorient = false; // 0x02AD
	UPROPERTY(EditAnywhere, Category="A2")
	bool InvertGravity = false; // 0x02AE
	UPROPERTY(EditAnywhere, Category="A2")
	bool AllowThrustersInGravZones = false; // 0x02AF
	UPROPERTY(EditAnywhere, Category="A2")
	bool DisableSlidingOutsideArenaZones = false; // 0x02B0
	UPROPERTY(EditAnywhere, Category="A2")
	bool CancelXAxis = false; // 0x02B1
	UPROPERTY(EditAnywhere, Category="A2")
	bool CancelYAxis = false; // 0x02B2
	UPROPERTY(EditAnywhere, Category="A2")
	bool CancelZAxis = false; // 0x02B3
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> boxTrigger; // 0x02B8
	UPROPERTY(EditAnywhere, Category="A2")
	FName CollisionProfileName; // 0x02C0

	virtual void BeginPlay() override; // slot 114, 0x1455a6f00 (identical code shared with AGravitySphereActor)
	UPROPERTY(EditAnywhere, Category="A2")
	float gravity = 0.f; // 0x02C8

	UFUNCTION()
	void OnOverlapBegin(AActor* overlappedActor, AActor* otherActor); // thunk 0x14537f500
	UFUNCTION()
	void OnOverlapEnd(AActor* overlappedActor, AActor* otherActor); // thunk 0x14537f900

	// shipping +0x2C8 (non-reflected; same layout as AGravitySphereActor, whose overlap bodies the linker folded with these).
	TArray<AVRPawn*> OverlappingPawns;

	AGravityBoxActor(); // 0x14559df00

	virtual void Tick(float DeltaSeconds) override; // slot 158, 0x1455ccd50
	// shipping 0x1455a52f0: the box counterpart of AGravitySphereActor::UpdateOverlappingPawns.
	void UpdateOverlappingPawns();
};
