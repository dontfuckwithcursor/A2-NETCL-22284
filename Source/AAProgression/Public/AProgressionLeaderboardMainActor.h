// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAProgressionTypes.h"
#include "GameFramework/Actor.h"
#include "AProgressionLeaderboardMainActor.generated.h"

class UProgressionLeaderboardSystem;

// shipping size 0x308
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class AAPROGRESSION_API AProgressionLeaderboardMainActor : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, ReplicatedUsing=OnRep_Leaderboard, Category="A2")
	TArray<FRepQuestLeaderboard> LeaderboardMap; // 0x02F0
	UPROPERTY()
	TObjectPtr<UProgressionLeaderboardSystem> LeaderboardSystem; // 0x0300

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	AProgressionLeaderboardMainActor(const FObjectInitializer& ObjectInitializer); // 0x144702f20
	virtual void BeginPlay() override; // 0x144707180

	UFUNCTION(BlueprintCallable, Category="A2")
	void OnRep_Leaderboard(); // thunk 0x1447191f0
};
