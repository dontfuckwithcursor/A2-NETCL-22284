// @wip (CL 31419 delta; was @reconstructed in CL 22284)
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "ULuauBehavior.h"
#include "ULuauPlugin.h"
#include "UGameStateManagerComponent.generated.h"

class AActor;
class ULuauVM;

// shipping size 0x4E0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UGameStateManagerComponent : public ULuauBehavior, public ILuauPlugin
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FDelegateGetScoreboards);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDelegateScraprunEvent, int32, EventType);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDelegateBallHitEvent, int32, EventType);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FDelegateGetArenaWalls);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FDelegateGameStateChanged, uint8, currentState, EStateNames, StateNames);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FForceBallHitStartTrigger);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FSkipGameStateTimer);
	UPROPERTY(BlueprintAssignable)
	FSkipGameStateTimer SkipGameState; // 0x0458
	UPROPERTY(BlueprintAssignable)
	FForceBallHitStartTrigger ForceBallHitStartTrigger; // 0x0468
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateGameStateChanged OnGameStateChanged; // 0x0478
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateGetArenaWalls GetArenaWalls; // 0x0488
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateBallHitEvent BallHitEvent; // 0x0498
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateScraprunEvent ScraprunEvent; // 0x04A8
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateGetScoreboards GetScoreboards; // 0x04B8
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bClientGotScoreboards = false; // 0x04C8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 CurrentState = 0; // 0x04CC
	UPROPERTY()
	TObjectPtr<AActor> GameStateManager; // 0x04D0

	UFUNCTION()
	void BallHitEvent_Multicast(int32 I); // thunk 0x145374f90
	UFUNCTION(BlueprintCallable, Category="A2")
	void BallHitEvent_Server(int32 I); // thunk 0x145375020
	UFUNCTION()
	static void BindLuauClasses(ULuauVM* luauVM); // thunk 0x1453750b0
	UFUNCTION(BlueprintCallable, Category="A2")
	void CallBallHitsStartTrigger(); // thunk 0x145375230
	UFUNCTION()
	void ScraprunEvent_Multicast(int32 I); // thunk 0x145376780
	UFUNCTION(BlueprintCallable, Category="A2")
	void ScraprunEvent_Server(int32 I); // thunk 0x145376810
	UFUNCTION(BlueprintCallable, Category="A2")
	void SkipGameStateTimer(); // thunk 0x145376dc0
	UFUNCTION(BlueprintCallable, Category="A2")
	void UpdateGameState(uint8 NewState); // thunk 0x145376fd0

	UGameStateManagerComponent(); // 0x14542f910

	virtual void OnRegister() override;                                           // slot 102, 0x143696790
	virtual void BeginPlay() override;                                            // slot 118, 0x1453ec3e0
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;      // slot 119, 0x1453f7f40

	// ULuauBehavior game virtuals (mc helper #38). Slot 202 (0x1453a4460[22284]) is not overridden yet (see the .cpp NOTE).
	virtual void LuauSlot195_OnGameDataChanged() override;                        // slot 195, 0x1453aa9e0[22284]
	virtual void LuauSlot199_BindGameData() override;                             // slot 199, 0x145392520[22284]
	virtual void LuauSlot200_UnbindNetVars() override;                            // slot 200, 0x145432b30
	virtual void LuauSlot202_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties) override; // slot 202, 0x1453a4460[22284]
	virtual void LuauSlot203_BuildDefaults(FNetworkedObject* Defaults) override;  // slot 203, 0x145444ac0

	uint64 Unknown4C8 = 0; // shipping +0x4C8 (non-reflected; zeroed by the ctor 0x14542f910; reader not identified)
};
