// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "NetVarsTypes.h"
#include "UBoolNetVar.h"
#include "UNetVar.h"
#include "UObject/NoExportTypes.h"
#include "UVectorNetVar.generated.h"


// shipping size 0x98
UCLASS(Blueprintable, BlueprintType)
class NETVARS_API UVectorNetVar : public UNetVar
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_DELEGATE_OneParam(FUpdateEvent, const FVector&, Value);

	UFUNCTION(BlueprintPure, Category="A2")
	UVectorNetVar* Clone(); // thunk 0x1446fb6a0
	UFUNCTION(BlueprintPure, Category="A2")
	FVector GetValue(); // thunk 0x1446fb960
	UFUNCTION(BlueprintPure, Category="A2")
	static UVectorNetVar* MakeVector(FName VariableName, const FVector& Value); // thunk 0x1446fc0e0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetValue(const FVector& Value); // thunk 0x1446fc660
	UFUNCTION(BlueprintCallable, Category="A2")
	void Subscribe(const FString& Label, FUpdateEvent Event); // thunk 0x1446fcb00
};
