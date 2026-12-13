// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "NetVarsTypes.h"
#include "UBoolNetVar.h"
#include "UNetVar.h"
#include "UNumberNetVar.generated.h"


// shipping size 0x98
UCLASS(Blueprintable, BlueprintType)
class NETVARS_API UNumberNetVar : public UNetVar
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_DELEGATE_OneParam(FUpdateEvent, float, Value);

	UFUNCTION(BlueprintPure, Category="A2")
	UNumberNetVar* Clone(); // thunk 0x1446fb640
	UFUNCTION(BlueprintPure, Category="A2")
	float GetValue(); // thunk 0x1446fb7c0
	UFUNCTION(BlueprintPure, Category="A2")
	static UNumberNetVar* MakeNumber(FName VariableName, float Value); // thunk 0x1446fbd30
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetValue(float Value); // thunk 0x1446fc440
	UFUNCTION(BlueprintCallable, Category="A2")
	void Subscribe(const FString& Label, FUpdateEvent Event); // thunk 0x1446fc860
};
