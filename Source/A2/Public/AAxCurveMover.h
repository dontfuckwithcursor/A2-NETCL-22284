// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AAxMover.h"
#include "UObject/NoExportTypes.h"
#include "AAxCurveMover.generated.h"

class UCurveVector;

// shipping size 0x360
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AAxCurveMover : public AAxMover
{
	GENERATED_BODY()

public:
	UPROPERTY()
	float LastKeyTime = 0.f; // 0x0350
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UCurveVector> MovementCurve; // 0x0358

	UFUNCTION()
	FVector GetTimelineInfoAtTime(float ServerTime); // thunk 0x145357650

	AAxCurveMover(); // shipping 0x145355e00 (ictor body)
	virtual void BeginPlay() override; // slot 114, 0x14546c680
	virtual void Update(float ServerTime) override; // slot 227, 0x145493010
};
