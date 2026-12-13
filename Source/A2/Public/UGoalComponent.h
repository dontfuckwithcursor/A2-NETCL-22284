// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "UImGuiDebuggable.h"
#include "ULuauBehavior.h"
#include "ULuauPlugin.h"
#include "UObject/NoExportTypes.h"
#include "UGoalComponent.generated.h"

class AActor;
class ADiscEntity;
class UA2PhysicsSync;
class ULuauVM;
class UPrimitiveComponent;
class UStaticMeshComponent;

// shipping size 0x5D0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UGoalComponent : public ULuauBehavior, public ILuauPlugin, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UGoalComponent(); // ctor 0x1453e34a0
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSetColorAction, const FLinearColor&, color);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnGoalScoredWithDisc, const FGoalInfo&, GoalInfo, ADiscEntity*, Disc);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGoalScored, const FGoalInfo&, goalInfo);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSetGoalShape, int32, goalShape);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPlaySound);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FResetGoalieBlocks);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FSetGoalieBlocks, int32, index, FName, tag);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBlueprintAction);
	UPROPERTY(Instanced)
	TObjectPtr<UA2PhysicsSync> QueuedGoalDisc; // 0x04F8
	UPROPERTY()
	TObjectPtr<AActor> QueuedGoalDiscOwner; // 0x0500
	UPROPERTY(BlueprintAssignable)
	FBlueprintAction BlueprintOnEffectOn; // 0x0510
	UPROPERTY(BlueprintAssignable)
	FBlueprintAction BlueprintOnEffectOff; // 0x0520
	UPROPERTY(BlueprintAssignable, Category="A2")
	FSetGoalieBlocks SetGoalieBlocks; // 0x0530
	UPROPERTY(BlueprintAssignable, Category="A2")
	FResetGoalieBlocks SetNeutralGoalieBlocks; // 0x0540
	UPROPERTY(BlueprintAssignable, Category="A2")
	FPlaySound PlaySound; // 0x0550
	UPROPERTY(BlueprintAssignable, Category="A2")
	FSetGoalShape SetGoalShape; // 0x0560
	UPROPERTY(BlueprintAssignable, Category="A2")
	FOnGoalScored OnGoalScored; // 0x0570
	UPROPERTY(BlueprintAssignable, Category="A2")
	FOnGoalScoredWithDisc OnGoalScoredWithDisc; // 0x0580
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 Team = 0; // 0x0590
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 Shape = 0; // 0x0594
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 GoalTeamIndex = 0; // 0x0598
	UPROPERTY()
	bool bUseRollbackNetcode = false; // 0x059C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> Collider; // 0x05A0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bInGoal = false; // 0x05A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bGoalEnabled = false; // 0x05A9
	UPROPERTY(BlueprintAssignable, Category="A2")
	FSetColorAction SetColorAction; // 0x05B0
	UPROPERTY(BlueprintAssignable, Category="A2")
	FSetColorAction UpdateBackWall; // 0x05C0

	UFUNCTION()
	static void BindLuauClasses(ULuauVM* LuauVM); // thunk 0x1453751b0
	UFUNCTION()
	void EnableGoal(bool Enable); // thunk 0x145375250
	UFUNCTION()
	FVector GetForwardVectorLuau(); // thunk 0x14535d6c0
	UFUNCTION()
	FVector GetPosition(); // thunk 0x1434ab1c0
	UFUNCTION()
	void OverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool FromSweep, const FHitResult& SweepResult); // thunk 0x145375c80
	UFUNCTION()
	void OverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x145375ee0
	UFUNCTION()
	void ResetColor(bool bResetBlocks); // thunk 0x1453766d0
	UFUNCTION()
	void SetColor(const FLinearColor& GoalColor); // thunk 0x145376930
	UFUNCTION()
	void SetColorByIndex(int32 TeamIndex); // thunk 0x1453769c0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SimulateGoalOnTeam0(); // thunk 0x145376d80
	UFUNCTION()
	void UpdateCppTeam(int32 NewTeam); // thunk 0x145376f40
	UFUNCTION()
	void UpdateGoalShape(int32 NewShape); // thunk 0x145377050
	UFUNCTION()
	void UpdateTeamGoalColors(bool bResetBlocks); // thunk 0x1453770e0

	// Non-reflected members (shipping offsets)
	bool bQueuedGoalValid = false; // shipping +0x480 (a goal is queued and should be posted)
	bool bHasQueuedGoal = false;   // shipping +0x481
	FGoalInfo QueuedGoalInfo;      // shipping +0x488
	FTimerHandle QueuedGoalTimerHandle; // shipping +0x508

protected:
	// 0x145405eb0: disables tick; local listener call (rollback netcode) or the "<NetworkGUId>_GoalComponent_PostGoalWithDisc" net event.
	void PostGoal(const FGoalInfo& GoalInfo);
	/** 0x145406040: the "_GoalComponent_PostGoalWithDisc" listener (slot 200): OnGoalScored, then OnGoalScoredWithDisc with a disc. */
	void OnPostGoalWithDisc(FGoalInfo GoalInfo, ADiscEntity* Disc);
	/** shipping +0x478: the listener delegate returned by AddListener in slot 199 (non-null -> slot 200 removes this object's listeners). */
	void* PostGoalListener = nullptr;

public:
	virtual void OnRegister() override;                                                     // slot 102, 0x145407e50
	virtual void BeginPlay() override;                                                      // slot 118, 0x1453ecc20
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121, 0x14541ec50
	virtual void LuauSlot196_OnGameDataChanged() override;                                  // slot 196, 0x145403d20
	virtual void LuauSlot200_BindGameData() override;                                       // slot 200, 0x1453e94a0
	virtual void LuauSlot201_UnbindNetVars() override;                                      // slot 201, 0x1453efbb0
	virtual void LuauSlot203_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties) override; // slot 203, 0x1453fe8b0
	virtual void LuauSlot204_BuildDefaults(FNetworkedObject* Defaults) override;            // slot 204, 0x145400890
	virtual void LuauSlot207_DrawImGuiDebug() override;                                     // slot 207, 0x145412d40

protected:
	// 0x14540e000: timer callback that posts the queued goal.
	void OnQueuedGoalTimer();
};
