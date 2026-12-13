// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "AA2PresenceZone.generated.h"

class AActor;
class UBoxComponent;
class UPrimitiveComponent;
class USceneComponent;

// shipping size 0x2E8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2PresenceZone : public AActor
{
	GENERATED_BODY()

public:
	AA2PresenceZone(); // shipping 0x145464530

	virtual void BeginPlay() override; // slot 114, 0x1453dca70[22284]

	UPROPERTY(Instanced)
	TObjectPtr<USceneComponent> Root; // 0x02A0
	UPROPERTY(EditDefaultsOnly, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> Bounds; // 0x02A8
	UPROPERTY(EditAnywhere, Category="A2")
	FString ZoneName; // 0x02B0
	UPROPERTY(EditAnywhere, Category="A2")
	FString DestinationID; // 0x02C0
	UPROPERTY(EditAnywhere, Category="A2")
	FString DeeplinkMessage; // 0x02D0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TEnumAsByte<EDistrictZone> District; // 0x02E0
	UPROPERTY()
	float Volume = 0.f; // 0x02E4

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x14532ef90
	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x14532f1f0
};
