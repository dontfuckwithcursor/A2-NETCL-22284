// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AkSpatialAudioVolume.h"
#include "Engine/HitResult.h"
#include "AAxAudioZone.generated.h"

class AActor;
class UBoxComponent;
class UPrimitiveComponent;
class USceneComponent;

// shipping size 0x328
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AAxAudioZone : public AAkSpatialAudioVolume
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FLocalPlayerChangedAudioZone, const TArray<AAxAudioZone*>&, NewAudioOcclusionZones);
	UPROPERTY(Instanced)
	TObjectPtr<USceneComponent> Root; // 0x02F0
	UPROPERTY(EditDefaultsOnly, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> Bounds; // 0x02F8
	UPROPERTY(EditAnywhere, Category="A2")
	FString AudioZoneName; // 0x0300
	UPROPERTY()
	float Volume = 0.f; // 0x0310
	UPROPERTY(BlueprintAssignable, Category="A2")
	FLocalPlayerChangedAudioZone LocalPlayerChangedAudioZone; // 0x0318

	AAxAudioZone(const FObjectInitializer& ObjectInitializer); // 0x1453e0460
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x1453582c0
	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x145358520
};
