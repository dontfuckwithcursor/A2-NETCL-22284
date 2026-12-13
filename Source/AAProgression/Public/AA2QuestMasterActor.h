// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAProgressionTypes.h"
#include "GameFramework/Actor.h"
#include "Engine/TimerHandle.h"
#include "AA2QuestMasterActor.generated.h"


// shipping size 0x2B0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class AAPROGRESSION_API AA2QuestMasterActor : public AActor
{
	GENERATED_BODY()

public:
	// 0x144702ee0 (forwards the incoming initializer)
	AA2QuestMasterActor(const FObjectInitializer& ObjectInitializer);

	// slot 114 0x1447070c0
	virtual void BeginPlay() override;

	UFUNCTION()
	void TestUpdateQuestsDayRepetition(); // thunk 0x14471a920
	UFUNCTION()
	void TestUpdateQuestsMonthRepetition(); // thunk 0x14471a940
	UFUNCTION()
	void TestUpdateQuestsWeekRepetition(); // thunk 0x14471a960

private:
	// 0x144716ba0: shared body of the three Test* UFUNCTIONs.
	void TestUpdateQuests(EA2QuestRepetition Repetition);
	// 0x144715dc0: LastUpdate = UtcNow, then a one-shot timer to 1 s after the next UTC midnight -> UpdateQuestsEndOfDay.
	void SetupEndOfDayTimer();
	// 0x1447177d0
	void UpdateQuestsEndOfDay();

	FDateTime LastUpdate; // shipping +0x298
	FTimerHandle EndOfDayTimerHandle; // shipping +0x2A0
};
