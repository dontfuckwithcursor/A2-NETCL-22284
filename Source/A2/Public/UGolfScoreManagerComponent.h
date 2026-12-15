// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "ULuauBehavior.h"
#include "UGolfScoreManagerComponent.generated.h"

class UGolfScoreboardComponent;

// CL 31419 non-reflected element of UGolfScoreManagerComponent +0x460 (stride 0x18). Written by OnNewPlayer 0x145406d00 (+0 left
// uninitialised), serialized by 0x1453e5b70 for the "playerScores" game-data bytes. Names INFERRED.
struct FGolfPlayerScores
{
	uint8 CurrentHole;         // +0x00 (OnPlayerStartHole 0x1454079c0 stores the low byte)
	int32 PlayerID = 0;        // +0x04
	TArray<int32> HoleScores;  // +0x08 (index HoleNumber - 1)
};
A2_API FArchive& operator<<(FArchive& Ar, FGolfPlayerScores& Entry);

// shipping size 0x480
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UGolfScoreManagerComponent : public ULuauBehavior
{
	GENERATED_BODY()

public:
	UGolfScoreManagerComponent(); // 0x1453e36c0
	UPROPERTY()
	TArray<TObjectPtr<UGolfScoreboardComponent>> ScoreboardComponents; // 0x0450
	TArray<FGolfPlayerScores> PlayerScores; // +0x460 (CL 31419, non-reflected)
	TArray<FGolfPlayerScores> ReceivedPlayerScores; // +0x470 (CL 31419, non-reflected): game data "playerScores" as last read by OnPlayerScoresChanged. Name INFERRED.

	UFUNCTION()
	void MakeSurePlayerExists(int32 PlayerID, const FString& PlayerName); // thunk 0x14537a5b0
	UFUNCTION()
	void OnNewPlayer(int32 PlayerID, const FString& PlayerName); // thunk 0x14537a9d0
	UFUNCTION()
	void OnPlayerLeave(int32 PlayerID); // thunk 0x14537abd0
	UFUNCTION()
	void OnPlayerScore(int32 PlayerID, int32 HoleNumber, int32 Score); // thunk 0x14537ac60
	UFUNCTION()
	void OnPlayerScoreSeconds(int32 PlayerID, int32 HoleNumber, float Score); // thunk 0x14537ad70
	UFUNCTION()
	void OnPlayerStartHole(int32 PlayerID, int32 HoleNumber); // thunk 0x14537ae80
	UFUNCTION()
	void SetParValues(const TArray<int32>& ParValues); // thunk 0x14537ba80
	// slot 192, 0x1453fac70 (CL 31419): registers the networked UPROPERTYs below with the class registry (FLuauBehaviorNetworkedProperties).
	virtual void LuauSlot192_RegisterNetworkedProperties(FLuauBehaviorNetworkedProperties& Out) override;

	virtual void LuauSlot200_BindGameData() override;                                       // slot 200, 0x1453e95f0
	virtual void LuauSlot201_UnbindNetVars() override;                                      // slot 201, 0x1453efd10
	virtual void LuauSlot203_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties) override; // slot 203, 0x1453fe960

	// 0x145408fb0: game data "playerScores" changed; the scores go to every scoreboard's widget. Name INFERRED.
	void OnPlayerScoresChanged(const TArray<uint8>& Bytes);
	// 0x1454072c0: game data "parData" changed; the pars go to every scoreboard's widget. Name INFERRED.
	void OnParDataChanged(const TArray<uint8>& Bytes);

	// 0x145421c30 (every mutator ends with it): PlayerScores serialized (FMemoryWriter, 0x1453d9230) into game data "playerScores". Name INFERRED.
	void PushPlayerScores();
};
