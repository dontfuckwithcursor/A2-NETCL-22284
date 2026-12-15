// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "Curves/CurveFloat.h"
#include "UA2MassAttractorComponent.generated.h"


// shipping size 0x1D8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2MassAttractorComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UA2MassAttractorComponent(); // 0x145462500
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // 0x14548a950
	UPROPERTY(EditAnywhere, Category="A2")
	EEffectMode EffectMode; // 0x00A8
	UPROPERTY(EditAnywhere, Category="A2")
	bool bInstant = false; // 0x00A9
	UPROPERTY(EditAnywhere, Category="A2")
	FRuntimeFloatCurve VelocityRamp; // 0x00B0
	UPROPERTY(EditAnywhere, Category="A2")
	FRuntimeFloatCurve Falloff; // 0x0138
	UPROPERTY(EditAnywhere, Category="A2")
	float BaseVelocity = 0.f; // 0x01C0
	UPROPERTY(EditAnywhere, Category="A2")
	float Duration = 0.f; // 0x01C4
	UPROPERTY(EditAnywhere, Category="A2")
	float EffectDistance = 0.f; // 0x01C8
	UPROPERTY(Transient)
	float Timer = 0.f; // 0x01CC
	UPROPERTY(Transient)
	bool bTriggered = false; // 0x01D0

	UFUNCTION(BlueprintCallable, Category="A2")
	void ApplyEffect(); // thunk 0x145493d20
	UFUNCTION(BlueprintPure, Category="A2")
	bool IsTriggered() const; // thunk 0x145494230
	UFUNCTION(BlueprintCallable, Category="A2")
	void ReleaseEnergy(uint8 Amount); // thunk 0x1454943d0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetMode(EEffectMode NewMode); // thunk 0x14480d3d0
	UFUNCTION(BlueprintCallable, Category="A2")
	void Trigger(bool bEnabled); // thunk 0x1454946b0
};
