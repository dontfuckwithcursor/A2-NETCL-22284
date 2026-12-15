// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAProgressionTypes.h"
#include "Components/ActorComponent.h"
#include "UObject/NoExportTypes.h"
#include "UA2QuestProgressComponent.generated.h"

class APawn;

// shipping size 0xD8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class AAPROGRESSION_API UA2QuestProgressComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UA2QuestProgressComponent(); // ctor 0x1447031a0
	UPROPERTY(BlueprintAssignable)
	FA2OnLocalQuestUpdated OnLocalQuestUpdated; // 0x00A8
	UPROPERTY(EditAnywhere, Category="A2")
	uint8 DefaultProgress = 0; // 0x00B8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FName QuestName; // 0x00BC
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FGuid QuestID; // 0x00C4

	virtual void BeginPlay() override; // slot 118, 0x144707430
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 119, 0x1447094a0

	UFUNCTION(BlueprintPure, Category="A2")
	uint8 GetProgressOnLocalClient() const; // thunk 0x144718600
	UFUNCTION(BlueprintPure, Category="A2")
	uint8 GetProgressOnServerForPawn(APawn* Pawn) const; // thunk 0x144718630
	UFUNCTION()
	void OnQuestProgressionUpdated(const FAAPlayerQuestInstance& QuestProgression); // thunk 0x144719120
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetProgressFromLocalClient(APawn* Pawn, const uint8 Progress) const; // thunk 0x144719d70
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetProgressFromServer(APawn* Pawn, const uint8 Progress) const; // thunk 0x144719e40
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetQuestID(const FGuid& Guid); // thunk 0x144719f10
};
