// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UObject/NoExportTypes.h"
#include "UA2CosmeticLoadout.generated.h"


// shipping size 0x58
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2CosmeticLoadout : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TArray<FVector4f> MaterialVec4Params; // 0x0028
	UPROPERTY()
	TArray<FVector2D> MaterialVec2Params; // 0x0038
	UPROPERTY()
	TArray<float> MaterialScalarParams; // 0x0048

	UFUNCTION(BlueprintPure, Category="A2")
	float GetMaterialScalarParameter(EA2CosmeticMaterialScalarParam InParamName) const; // thunk 0x145314210
	UFUNCTION(BlueprintPure, Category="A2")
	FVector2D GetMaterialVector2Parameter(EA2CosmeticMaterialVec2Param InParamName) const; // thunk 0x1453142a0
	UFUNCTION(BlueprintPure, Category="A2")
	FVector4f GetMaterialVector4Parameter(EA2CosmeticMaterialVec4Param InParamName) const; // thunk 0x145314340
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetMaterialScalarParameter(EA2CosmeticMaterialScalarParam InParamName, float InScalarParam); // thunk 0x145315730
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetMaterialVector2Parameter(EA2CosmeticMaterialVec2Param InParamName, const FVector2D& InVectorParam); // thunk 0x145315800
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetMaterialVector4Parameter(EA2CosmeticMaterialVec4Param InParamName, const FVector4f& InVectorParam); // thunk 0x1453158e0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetMaterialVector4ParameterWithLinearColor(EA2CosmeticMaterialVec4Param InParamName, const FLinearColor& InLinearColorParam); // thunk 0x1453159c0

	UA2CosmeticLoadout();
};
