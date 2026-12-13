// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UObject/NoExportTypes.h"
#include "UPropStabilizerComponent.generated.h"


// shipping size 0xF8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UPropStabilizerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector spinStableAxis; // 0x00A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float spinAxisInterpolationFactor = 0.f; // 0x00C0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector velocityAlignmentDirection; // 0x00C8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float velocityAlignmentFactor = 0.f; // 0x00E0

	UPropStabilizerComponent(); // 0x145467230
	virtual void BeginPlay() override;                                                                                     // slot 118, 0x14546fb00
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121, 0x14548f540

	// Non-reflected members (shipping offsets), cached by BeginPlay.
	TObjectPtr<class UPrimitiveComponent> Primitive = nullptr;     // +0xE8
	TObjectPtr<class UPropMovementComponent> Movement = nullptr;   // +0xF0
};
