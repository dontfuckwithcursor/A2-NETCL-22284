// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UObject/NoExportTypes.h"
#include "AA2EffectsProfilingActor.generated.h"


// shipping size 0x2B8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2EffectsProfilingActor : public AActor
{
	GENERATED_BODY()

public:
	AA2EffectsProfilingActor(); // ctor 0x1454e3830
	UPROPERTY(EditAnywhere, Category="A2")
	bool bDisableBotSound = false; // 0x02A0
	UPROPERTY(EditAnywhere, Category="A2")
	int32 NumberOfBots = 0; // 0x02A4
	UPROPERTY(EditAnywhere, Category="A2")
	FVector2D RandomDistanceFromCenter; // 0x02A8

	virtual void BeginPlay() override; // slot 114, 0x145433ef0
};
