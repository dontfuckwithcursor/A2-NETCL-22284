// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "ULuauBehavior.h"
#include "UGolfScoreManagerComponent.generated.h"

class UGolfScoreboardComponent;

// shipping size 0x480
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UGolfScoreManagerComponent : public ULuauBehavior
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TArray<TObjectPtr<UGolfScoreboardComponent>> ScoreboardComponents; // 0x0450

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
};
