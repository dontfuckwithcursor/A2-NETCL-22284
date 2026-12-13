// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "NetVarsTypes.h"
#include "UBoolNetVar.h"
#include "UNetVar.h"
#include "UStringNetVar.generated.h"


// shipping size 0x98
UCLASS(Blueprintable, BlueprintType)
class NETVARS_API UStringNetVar : public UNetVar
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_DELEGATE_OneParam(FUpdateEvent, const FString&, Value);

	UFUNCTION(BlueprintPure, Category="A2")
	UStringNetVar* Clone(); // thunk 0x1446fb670
	UFUNCTION(BlueprintPure, Category="A2")
	FString GetValue(); // thunk 0x1446fb830
	UFUNCTION(BlueprintPure, Category="A2")
	static UStringNetVar* MakeString(FName VariableName, const FString& Value); // thunk 0x1446fbec0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetValue(const FString& Value); // thunk 0x1446fc4f0
	UFUNCTION(BlueprintCallable, Category="A2")
	void Subscribe(const FString& Label, FUpdateEvent Event); // thunk 0x1446fc9b0
};
