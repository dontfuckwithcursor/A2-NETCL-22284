// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AAProgressionTypes.h"
#include "SandboxEngineTypes.h"
#include "ULuauBehavior.h"
#include "URockWallQuestComponent.generated.h"

class UHandholdComponent;

// shipping size 0x500
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API URockWallQuestComponent : public ULuauBehavior
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FA2RockWallDelegate);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FA2RockWallQuestEndDelegate, const EQuestDelegateEndReason, EndReason);
	UPROPERTY(BlueprintReadOnly, Transient, Category="A2")
	TArray<TObjectPtr<UHandholdComponent>> RequiredHandholds; // 0x0450
	UPROPERTY(BlueprintReadOnly, Transient, Category="A2")
	TArray<TObjectPtr<UHandholdComponent>> FailureHandholds; // 0x0460
	UPROPERTY(BlueprintReadOnly, Transient, Category="A2")
	TArray<TObjectPtr<UHandholdComponent>> DisabledHandholds; // 0x0470
	UPROPERTY(BlueprintReadOnly, Transient, Category="A2")
	FA2PreventQuestCheatingParams QuestParams; // 0x0480
	UPROPERTY(BlueprintReadOnly, Transient, Category="A2")
	FProgressionQuestReference TargetQuest; // 0x0484
	UPROPERTY(BlueprintReadOnly, Transient, Category="A2")
	EA2RockWallThrusterResponseType ThrusterResponseType; // 0x0494
	UPROPERTY(BlueprintAssignable)
	FA2RockWallDelegate OnCleanupEvent; // 0x0498
	UPROPERTY(BlueprintAssignable)
	FA2RockWallDelegate OnEndInspectionEvent; // 0x04A8
	UPROPERTY(BlueprintAssignable)
	FA2RockWallQuestEndDelegate OnQuestEndEvent; // 0x04B8
	UPROPERTY(BlueprintAssignable)
	FA2RockWallDelegate OnQuestStartEvent; // 0x04C8
	UPROPERTY(BlueprintAssignable)
	FA2RockWallDelegate OnServerDataChangedEvent; // 0x04D8
	UPROPERTY(BlueprintAssignable)
	FA2RockWallDelegate OnStartInspectionEvent; // 0x04E8

	URockWallQuestComponent();

	// ULuauBehavior game virtual overrides (primary vtable)
	virtual FLuauBehaviorMigrations LuauSlot191_GetMigrations() override; // slot 191, 0x1454f87e0
	virtual void LuauSlot197_OnServerDataChanged() override;              // slot 197, 0x145471ba0[22284]
	virtual void LuauSlot201_UnbindNetVars() override;                    // slot 201, 0x144751f70
	virtual void LuauSlot208_ShowQuestObjects() override;                 // slot 208, 0x145471e70[22284]
	virtual void LuauSlot209_HideQuestObjects() override;                 // slot 209, 0x145500800

private:
	// Quest delegate targets bound by slot 196 on UClientProgression's per-quest delegates.
	void HandleQuestStarted();                                   // 0x145470ee0[22284]: OnQuestStartEvent.Broadcast()
	void HandleQuestEnded(EQuestDelegateEndReason EndReason);    // 0x145470990[22284]: OnQuestEndEvent.Broadcast(EndReason)
	// slot 192, 0x1454f8eb0 (CL 31419): registers the networked UPROPERTYs below with the class registry (FLuauBehaviorNetworkedProperties).
	virtual void LuauSlot192_RegisterNetworkedProperties(FLuauBehaviorNetworkedProperties& Out) override;
};
