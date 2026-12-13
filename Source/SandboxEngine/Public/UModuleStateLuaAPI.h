// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UModuleState.h"
#include "UObject/NoExportTypes.h"
#include "UModuleStateLuaAPI.generated.h"

class ULoadedGameMode;

// shipping size 0x40
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API UModuleStateLuaAPI : public UObject
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnConfigChanged);
	UPROPERTY()
	TObjectPtr<ULoadedGameMode> TargetGamemode; // 0x0028
	UPROPERTY()
	FOnConfigChanged OnConfigChanged; // 0x0030

	UFUNCTION()
	void BroadcastEvent(const FString& EventName); // thunk 0x14472acb0
	UFUNCTION()
	void BroadcastEventBool(const FString& EventName, bool Value); // thunk 0x14472ada0
	UFUNCTION()
	void BroadcastEventNumber(const FString& EventName, float Value); // thunk 0x14472aed0
	UFUNCTION()
	void BroadcastEventString(const FString& EventName, const FString& String); // thunk 0x14472b010
	UFUNCTION()
	void EmitStatEventForAllPlayers(const FString& String, int32 I); // thunk 0x14472b190
	UFUNCTION()
	void EmitStatEventForAllPlayersOnTeam(int32 TeamIndex, const FString& String, int32 I); // thunk 0x14472b270
	UFUNCTION()
	bool GetBoolConfigVariable(const FString& EventName); // thunk 0x14472b590
	UFUNCTION()
	void GetIsGameRunning(); // thunk 0x14472b690
	UFUNCTION()
	float GetNumberConfigVariable(const FString& EventName); // thunk 0x14472b7b0
	UFUNCTION()
	FString GetStringConfigVariable(const FString& EventName); // thunk 0x14472b9f0
	UFUNCTION()
	TArray<FTeamColor> GetTeamColorsArray(); // thunk 0x14472bb30
	UFUNCTION()
	static FString LUA_GenerateDeclaration(); // thunk 0x14472bce0
	UFUNCTION()
	void PostResults(const FString& String); // thunk 0x14472bd60
	UFUNCTION()
	void SetBoolVariable(const FString& EventName, bool Value); // thunk 0x14472bf30
	UFUNCTION()
	void SetFanfareActive(bool bNewIsActive); // thunk 0x14472c060
	UFUNCTION()
	void SetNumberVariable(const FString& EventName, float Value); // thunk 0x14472c230
	UFUNCTION()
	void SetQuestCompletedForAllPlayers(const FString& String); // thunk 0x14472c370
	UFUNCTION()
	void SetQuestCompletedForAllPlayersOnTeam(int32 TeamIndex, const FString& String); // thunk 0x14472c410
	UFUNCTION()
	void SetStringVariable(const FString& EventName, const FString& String); // thunk 0x14472c670
	UFUNCTION()
	void SetTeamMaxSize(const FString& TeamNum, const int32 MaxSize); // thunk 0x14472c7f0
	UFUNCTION()
	void SetTeamRoundsWon(const int32 TeamNum, const int32 Rounds); // thunk 0x14472c8d0
	UFUNCTION()
	void SetTeamScore(const int32 TeamNum, const int32 Score); // thunk 0x14472c9a0
	UFUNCTION()
	void ShuffleTeams(); // thunk 0x14472ca70
	UFUNCTION()
	void StartGame(); // thunk 0x14472ca90
	UFUNCTION()
	void StopGame(); // thunk 0x14472cab0
};
