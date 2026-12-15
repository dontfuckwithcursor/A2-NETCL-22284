// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "UModuleStateExternalLuaAPI.generated.h"

class ULoadedGameMode;

// shipping size 0x38
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API UModuleStateExternalLuaAPI : public UObject
{
	GENERATED_BODY()

public:
	// +0x28 (non-reflected): set by UGamemodesManager::GetGamemode 0x14475e3a0 for the read-only view other scripts get.
	bool bReadonly = true; // ctor 0x144727ff0 stores +0x28 = 1

	UPROPERTY()
	TObjectPtr<ULoadedGameMode> TargetGamemode; // 0x0030

	UFUNCTION()
	bool GetBoolConfigVariable(const FString& VariableName); // thunk 0x14472b490
	UFUNCTION()
	float GetNumberConfigVariable(const FString& VariableName); // thunk 0x14472b6b0
	UFUNCTION()
	FString GetStringConfigVariable(const FString& VariableName); // thunk 0x14472b8b0
	UFUNCTION()
	float GetTeamRoundsWon(int32 TeamNum); // thunk 0x14472bbb0
	UFUNCTION()
	float GetTeamScore(float TeamNum); // thunk 0x14472bc50
	UFUNCTION()
	void SetBoolConfigVariable(const FString& VariableName, bool Value); // thunk 0x14472be00
	UFUNCTION()
	void SetNumberConfigVariable(const FString& VariableName, float Value); // thunk 0x14472c0f0
	UFUNCTION()
	void SetStringConfigVariable(const FString& VariableName, const FString& Value); // thunk 0x14472c4f0
};
