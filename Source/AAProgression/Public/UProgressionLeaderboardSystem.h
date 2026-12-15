// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAProgressionTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "UImGuiDebuggable.h"
#include "UObject/NoExportTypes.h"
#include "UProgressionLeaderboardSystem.generated.h"

class AProgressionLeaderboardMainActor;

// shipping size 0xB8
UCLASS(Blueprintable, BlueprintType)
class AAPROGRESSION_API UProgressionLeaderboardSystem : public UWorldSubsystem, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnLeaderboardChanged, const FGuid&, QuestID, const FQuestLeaderboard&, LeaderboardEntry);
	UPROPERTY()
	TObjectPtr<AProgressionLeaderboardMainActor> SpawnedMainActor; // 0x0050
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TMap<FGuid, FQuestLeaderboard> LeaderboardMap; // 0x0058
	UPROPERTY(BlueprintAssignable, Category="A2")
	FOnLeaderboardChanged OnLeaderboardChanged; // 0x00A8

	UFUNCTION(BlueprintCallable, Category="A2")
	void OnCompletion(const FGuid& QuestID, const FString& PlayerName, const FTimespan& Duration); // thunk 0x144718dd0

	// slot 91, 0x14470d930: off clients, the replicated leaderboard actor is spawned at the origin.
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;
};
