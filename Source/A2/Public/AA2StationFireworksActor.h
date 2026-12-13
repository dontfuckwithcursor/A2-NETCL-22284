// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UObject/NoExportTypes.h"
#include "AA2StationFireworksActor.generated.h"

class UAkAudioEvent;

// shipping size 0x3D0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2StationFireworksActor : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> FireworkAkEvent; // 0x02B0
	UPROPERTY(EditAnywhere, Category="A2")
	TArray<FVector> FireworkRelativeLocations; // 0x02B8
	UPROPERTY(EditAnywhere, Category="A2")
	FVector2D RandomDelayBeforeStart; // 0x02C8
	UPROPERTY(EditAnywhere, Category="A2")
	FVector2D RandomLifespan; // 0x02D8
	UPROPERTY(EditAnywhere, Category="A2")
	FVector2D RandomLocationRange; // 0x02E8
	UPROPERTY(EditAnywhere, Category="A2")
	FVector2D RandomScale; // 0x02F8
	UPROPERTY(EditAnywhere, Category="A2")
	float TriggerRepetitionDuration = 0.f; // 0x0308
	UPROPERTY(EditAnywhere, Category="A2")
	FA2VisualEffectsMeshProperties VisualEffectsMeshProperties; // 0x0320

	UFUNCTION()
	void TestTriggerFireworksOff(); // thunk 0x14534e490
	UFUNCTION()
	void TestTriggerFireworksOn(); // thunk 0x14534e4c0
};
