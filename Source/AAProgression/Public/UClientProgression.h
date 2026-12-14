// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAProgressionTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "UObject/NoExportTypes.h"
#include "USharedProgression.h"
#include "UClientProgression.generated.h"

class UA2GlyphMeshComponent;
class UA2PlayerQuestComponent;

// shipping size 0x610
UCLASS(Blueprintable, BlueprintType)
class AAPROGRESSION_API UClientProgression : public UWorldSubsystem, public ISharedProgression
{
	GENERATED_BODY()

public:
	// QuestEntries (shipping +0x150) is inherited from ISharedProgression (interface subobject +0x30, member +0x120).

	// slot 87, 0x144716000
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;

	// shipping +0x3F8 (non-reflected): guards GlyphMeshComponents.
	FCriticalSection GlyphMeshComponentsLock;

	// 0x14470ede0: GlyphMeshComponents.Add(QuestID, Glyph) under GlyphMeshComponentsLock (called from UA2GlyphMeshComponent::BeginPlay).
	void RegisterGlyphMeshComponent(const FGuid& QuestID, UA2GlyphMeshComponent* Glyph);
	// 0x1447176c0: GlyphMeshComponents.Remove(QuestID) under GlyphMeshComponentsLock (called from UA2GlyphMeshComponent::EndPlay).
	void UnregisterGlyphMeshComponent(const FGuid& QuestID);
	// 0x144716110 (caller A2 UProgressionButtonComponent::OnPressed 0x1454ff340): when QuestID is not running yet, every running quest is
	// cancelled, QuestID is added to RunningQuests with its UTC start time and its QuestDelegates entry (if any) broadcasts OnQuestStarted.
	// Name INFERRED (counterpart of StopQuest).
	void StartQuest(const FGuid& QuestID);

	// 0x14470ca30 (UA2PlayerQuestComponent::OnRep_QuestProgression): merges the replicated progression into QuestInstance, drops quests
	// the server no longer has, recalculates and broadcasts OnQuestProgressionUpdated.
	void ApplyQuestProgression(const FA2QuestProgression& Progression);
	// 0x14468de20[22284] (UA2ProgressionBinderSystem::OnWorldBeginPlay): ingests the core quest bundle and, once the instance is initialized,
	// recalculates and broadcasts.
	void SetCoreQuestBundle(const FAAQuestBundle& Bundle);
	// 0x144692cc0[22284] (UA2ProgressionBinderSystem persistence load): keeps the stored quests that carry any progress and a valid ID, then
	// hands the result to PlayerQuestComponent->CacheAndSendQuestProgression (inlined in shipping).
	void SetPersistedQuestProgression(const FA2QuestProgression& Progression);

	// 0x144712c30: swaps PlayerQuestComponent and hands the old component's progression to the new one. Called from AVRPawn::BeginPlay.
	void SetPlayerQuestComponent(UA2PlayerQuestComponent* NewPlayerQuestComponent);

	UPROPERTY(BlueprintAssignable)
	FA2OnClientQuestProgressionUpdated OnQuestProgressionUpdated; // 0x0300
	UPROPERTY(BlueprintAssignable)
	FA2OnQuestCompletedWithTime OnQuestCompletedWithTime; // 0x0310
	UPROPERTY(BlueprintAssignable)
	FA2SetHUDQuestText SetQuestHudText; // 0x0320
	UPROPERTY(BlueprintReadOnly, Transient, Category="A2")
	FAAPlayerQuestInstance QuestInstance; // 0x0330
	// shipping +0x4F0 (non-reflected; a TArray<FGuid> at +0x3E0 in CL 22284): running quests -> UTC start time (StartQuest 0x144716110,
	// StopQuest 0x144716a30, StopAllActiveQuests 0x144716680, IsQuestRunning 0x144718d00). Name INFERRED.
	TMap<FGuid, FDateTime> RunningQuests;
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UA2PlayerQuestComponent> PlayerQuestComponent; // 0x0540
	UPROPERTY(Transient)
	TMap<FGuid, TObjectPtr<UA2GlyphMeshComponent>> GlyphMeshComponents; // 0x0570
	UPROPERTY(Transient)
	TMap<FGuid, FA2GlyphColors> MasterIdToGlyphColorMap; // 0x05C0

	UFUNCTION(BlueprintCallable, Category="A2")
	void ClearProgress(const FGuid& QuestID); // thunk 0x144717cf0
	UFUNCTION(BlueprintPure, Category="A2")
	FAAPlayerQuestInstance GetQuestInstance(); // thunk 0x144718940
	UFUNCTION(BlueprintPure, Category="A2")
	bool HasQuestLoaded(const FGuid& QuestID) const; // thunk 0x144718c30
	UFUNCTION(BlueprintPure, Category="A2")
	bool IsQuestRunning(const FGuid& QuestID) const; // thunk 0x144718d00
	UFUNCTION(BlueprintCallable, Category="A2")
	void ResetQuests() const; // thunk 0x144719230
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetCompletionTime(const FGuid& QuestID, const FTimespan& Timespan); // thunk 0x144719980
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetGlyphMeshComponentColors(const FGuid& MasterQuestID, const FA2GlyphColors& Colors); // thunk 0x144719aa0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetProgress(const FGuid& QuestID, const uint8 Progress); // thunk 0x144719c50
	UFUNCTION(BlueprintPure, Category="A2")
	void SetTransmissionEchoCollected(const FGuid& EchoSeriesID, const int32 EchoSeriesValue) const; // thunk 0x14471a170
	UFUNCTION(BlueprintCallable, Category="A2")
	void StopAllActiveQuests(EQuestDelegateEndReason EndReason); // thunk 0x14471a290
	UFUNCTION(BlueprintCallable, Category="A2")
	void StopQuest(const FGuid& QuestID, EQuestDelegateEndReason EndReason); // thunk 0x14471a310
	UFUNCTION(BlueprintCallable, Category="A2")
	void TurnInQuests() const; // thunk 0x14471a980
	UFUNCTION(BlueprintCallable, Category="A2")
	void TurnInTargetQuests(const TSet<FGuid>& TargetQuests) const; // thunk 0x14471a9e0
	UFUNCTION(BlueprintCallable, Category="A2")
	bool GetQuestDataByID(const FGuid& QuestID, FAAQuestEntry& QuestEntry); // thunk 0x1447186d0
};
