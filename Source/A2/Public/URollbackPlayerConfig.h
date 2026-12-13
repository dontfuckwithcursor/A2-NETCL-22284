// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UObject/NoExportTypes.h"
#include "URollbackPlayerConfig.generated.h"

class UCurveFloat;

// shipping size 0x2A0
UCLASS(Blueprintable, BlueprintType)
class A2_API URollbackPlayerConfig : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float originalSmallThrusterBeginStrength = 0.f; // 0x005C
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UCurveFloat> clampPushOffGainedSpeedCurve; // 0x0108
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UCurveFloat> clampPushOffBaseSpeedCurve; // 0x0110
	UPROPERTY()
	TObjectPtr<UCurveFloat> PushOffSpeedCurve; // 0x0118
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TEnumAsByte<ERotationMode> defaultRotationMode; // 0x01E8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float smoothTurnSpeed = 0.f; // 0x01EC
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float ReorientTurnSpeedDampener = 0.f; // 0x01F0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float smoothReorientationSpeed = 0.f; // 0x01F4
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FHandReorientationParams HandReorientationParams; // 0x01F8
};
