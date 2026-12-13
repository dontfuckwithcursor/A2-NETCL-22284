// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AA2DisplayFrequencyWarning.generated.h"

class UAxTextRenderComponent;

// shipping size 0x2B0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2DisplayFrequencyWarning : public AActor
{
	GENERATED_BODY()

public:
	AA2DisplayFrequencyWarning();

	// Non-reflected; zeroed in the ctor 0x14555c150, otherwise unused by this class's code (type not observable).
	int32 Unknown298 = 0; // shipping +0x298

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UAxTextRenderComponent> WarningText; // 0x02A8

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
};
