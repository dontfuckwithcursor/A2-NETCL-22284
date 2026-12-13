// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AA2RedCoinTimedQuestManagerActor.generated.h"

class AA2ProgressionButtonActor;
class AA2RedCoinTimedQuestActor;
class AVRPawn;

// shipping size 0x2C0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2RedCoinTimedQuestManagerActor : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, Category="A2")
	TArray<FA2RedCoinTimedQuestArray> Groups; // 0x02A8
	UPROPERTY(EditAnywhere, Category="A2")
	int32 NumberOfGroupCompletionsToComplete = 0; // 0x02B8
	UPROPERTY(EditAnywhere, Category="A2")
	FA2PreventQuestCheatingParams PreventQuestCheatingParams; // 0x02BC

	UFUNCTION()
	void OnButtonPressedLocally(AA2ProgressionButtonActor* Button, AVRPawn* VRPawn); // thunk 0x1453350f0
	UFUNCTION()
	void OnCheated(); // thunk 0x1453351c0
	UFUNCTION()
	void OnRedCoinTimedQuestEndedLocally(AA2RedCoinTimedQuestActor* RedCoinTimedQuestActor, const bool bCompleteNotFail, AVRPawn* Pawn); // thunk 0x1453358e0

	AA2RedCoinTimedQuestManagerActor();
	virtual void BeginPlay() override;

private:
	/** shipping 0x1454f5480: fails the currently active quest (if any) and clears the active indices. */
	bool FailActiveQuest();
	/** shipping 0x14548d320[22284]: undoes the thruster response applied when the quest was started. */
	void RemoveThrusterResponse(const AVRPawn* Pawn);

	int32 ActiveGroupIndex = -1; // shipping +0x298
	int32 ActivePairIndex = -1;  // shipping +0x29C
};
