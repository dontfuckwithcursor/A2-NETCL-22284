// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAProgressionTypes.h"
#include "GameplayTagContainer.h"
#include "Subsystems/WorldSubsystem.h"
#include "USharedProgression.h"
#include "UServerProgression.generated.h"

class APawn;
class UA2PlayerQuestComponent;

// shipping size 0x3A8
UCLASS(Blueprintable, BlueprintType)
class AAPROGRESSION_API UServerProgression : public UWorldSubsystem, public ISharedProgression
{
	GENERATED_BODY()

public:
	// slot 87 0x144716070
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;
	// slot 88 0x14470b6b0
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	// 0x14470a170: PawnMapping lookup through the pawn's world's UServerProgression (logs and returns null on failure).
	static UA2PlayerQuestComponent* GetPlayerQuestComponent(APawn* Pawn);
	// 0x144717720: called by AA2QuestMasterActor at the end of a day/week/month. Repetition is not read in shipping, and the body only
	// looks the component's instance up (the result is unused).
	void UpdateQuests(APawn* Pawn, EA2QuestRepetition Repetition);

	// ---- server quest engine (non-reflected; behind the UA2PlayerQuestComponent server RPCs) ----
	// 0x14470ba40 (Server_SetQuestProgressionAndInitializeQuests): stores Progression on the component, (re)creates its instance from it,
	// binds the instance delegates, resolves all quests and sends every known bundle to the owning client.
	void InitializePlayerQuests(UA2PlayerQuestComponent* Component, const FA2QuestProgression& Progression);
	// 0x144707b60 (Server_ClearProgress)
	void ClearProgress(APawn* Pawn, const FGuid& QuestID);
	// 0x144712d10 (Server_SetProgress, UA2QuestProgressComponent::SetProgressFromServer)
	void SetProgress(APawn* Pawn, const FGuid& QuestID, uint8 Progress);
	// 0x144712580 (Server_SetCompletionTime, new in CL 31419): reports the run to UProgressionLeaderboardSystem, then keeps the best time.
	void SetCompletionTime(APawn* Pawn, const FGuid& QuestID, uint64 TimespanTicks);
	// 0x1447153c0 (Server_SetTransmissionEchoCollected, new in CL 31419): ORs EchoSeriesValue into the series bitmask and re-replicates.
	void SetTransmissionEchoCollected(APawn* Pawn, const FGuid& EchoSeriesID, int32 EchoSeriesValue);
	// 0x144714ff0 (Server_SetQuests): re-resolves every player instance, forwards the bundle to each client, then ingests it. Pawn is unused.
	void SetQuests(APawn* Pawn, const FAAQuestBundle& Bundle, bool bIsRemoving);
	// 0x1447170b0 (Server_TurnInQuests): recalculates the player's quests allowing completion and master quest turn-in for TargetQuests.
	void TurnInQuests(APawn* Pawn, const TSet<FGuid>& TargetQuests);

	UPROPERTY(Transient)
	TMap<TObjectPtr<APawn>, TObjectPtr<UA2PlayerQuestComponent>> PawnMapping; // 0x0300

	// shipping +0x350 (non-reflected): per-player quest state ("PlayerInstances" in the log records), pair stride 0x1D0, find 0x144702710.
	TMap<TWeakObjectPtr<UA2PlayerQuestComponent>, FAAPlayerQuestInstance> PlayerInstances;
	// shipping +0x3A0 (non-reflected): "Quest.Type.Master", requested in Initialize.
	FGameplayTag MasterQuestTag;

	UFUNCTION(BlueprintCallable, Category="A2")
	bool GetQuestDataByID(const FGuid& QuestID, FAAQuestEntry& QuestEntry); // thunk 0x1447186d0
};
