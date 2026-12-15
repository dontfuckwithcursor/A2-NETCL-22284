// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UImGuiDebuggable.h"
#include "ULuauBehavior.h"
#include "ULuauPlugin.h"
#include "UGameTimeComponent.generated.h"

class ULuauVM;

/** Shipping globals 0x149d7b2a4 (value) / 0x149d7b2a8 (set flag): the replayed server time (ms), written by UA2ReplaySystem::ApplyFrame
 *  0x145511960 from FReplayFrame::WorldTime and returned by GetServerTimeMs while set. Name INFERRED. */
extern A2_API TOptional<float> GReplayServerTimeMs;

// shipping size 0x550
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UGameTimeComponent : public ULuauBehavior, public ILuauPlugin, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UGameTimeComponent(); // ctor 0x1453e3180
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FEnterGameState, int32, State);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCountdownEnd);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnTimerStopped);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FDelegateGetCountdownTime, double, gameSeconds, bool, gameBegun);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FDelegateGetSoundManager);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FDelegateGetGameTime, double, gameSeconds, double, gameMinutes);
	UPROPERTY()
	bool bQueuedToDisableTick = false; // 0x0478
	UPROPERTY()
	double ClockStartedAt = 0.0; // 0x0480
	UPROPERTY()
	double SecondaryStartedAt = 0.0; // 0x0488
	UPROPERTY()
	bool IsMainCountdown = false; // 0x0490
	UPROPERTY()
	bool IsSecondaryCountdown = false; // 0x0491
	UPROPERTY()
	double ClockEndLength = 0.0; // 0x0498
	UPROPERTY()
	double SecondaryEndLength = 0.0; // 0x04A0
	UPROPERTY()
	bool ShouldClockBounce = false; // 0x04A8
	UPROPERTY()
	double ClockProgress = 0.0; // 0x04B0
	UPROPERTY()
	double ClockPunishment = 0.0; // 0x04B8
	UPROPERTY()
	bool HasGameBegunTemp = false; // 0x04C0
	UPROPERTY()
	int32 StoredSecondaryTimerSecond = 0; // 0x04D8
	UPROPERTY()
	int32 StoredPrimaryTimerSecond = 0; // 0x04DC
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bSwapScoreSides = false; // 0x04E0
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateGetGameTime OnGetGameTime; // 0x04E8
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateGetSoundManager OnGetSoundManager; // 0x04F8
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateGetCountdownTime OnGetCountdownTime; // 0x0508
	UPROPERTY(BlueprintAssignable)
	FOnTimerStopped OnTimerStopped; // 0x0518
	UPROPERTY(BlueprintAssignable)
	FOnCountdownEnd OnCountdownEnd; // 0x0528
	UPROPERTY(BlueprintAssignable)
	FEnterGameState EnterGameState; // 0x0538

	UFUNCTION()
	static void BindLuauClasses(ULuauVM* LuauVM); // thunk 0x145375130
	UFUNCTION(BlueprintCallable, Category="A2")
	FText GetCountdownMinutes(); // thunk 0x145375610
	UFUNCTION(BlueprintCallable, Category="A2")
	FText GetCountdownSeconds(); // thunk 0x145375660
	UFUNCTION(BlueprintCallable, Category="A2")
	FText GetGameMinutes(); // thunk 0x1453756b0
	UFUNCTION(BlueprintCallable, Category="A2")
	FText GetGameSeconds(); // thunk 0x145375700
	UFUNCTION(BlueprintCallable, Category="A2")
	FText GetGameTime(); // thunk 0x145375750
	UFUNCTION(BlueprintCallable, Category="A2")
	float GetMsInGameClock(); // thunk 0x145375a20
	UFUNCTION(BlueprintCallable, Category="A2")
	bool IsCountdownRunning(); // thunk 0x145375ac0
	UFUNCTION(BlueprintCallable, Category="A2")
	void LuaSetGameBegun(bool HasBegun); // thunk 0x145375bf0
	UFUNCTION(BlueprintCallable, Category="A2")
	void PauseTimer(); // thunk 0x145376040
	UFUNCTION(BlueprintCallable, Category="A2")
	void ResetTimer(); // thunk 0x145376760
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetClockBounce(bool HasBegun); // thunk 0x1453768a0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetRoundTime(double ms); // thunk 0x145376c40
	UFUNCTION()
	void SetTimer10Min(); // thunk 0x145376cc0
	UFUNCTION()
	void SetTimer1Min(); // thunk 0x145376cf0
	UFUNCTION()
	void SetTimer5Min(); // thunk 0x145376d20
	UFUNCTION()
	bool ShouldBeTicking(); // thunk 0x145376d50
	UFUNCTION(BlueprintCallable, Category="A2")
	void SkipCountdown(); // thunk 0x145376da0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SkipTimerToEnd(); // thunk 0x145376de0
	UFUNCTION(BlueprintCallable, Category="A2")
	void StartCountdown(double ms); // thunk 0x145376e20
	UFUNCTION(BlueprintCallable, Category="A2")
	void StartTimer(); // thunk 0x145376ea0
	UFUNCTION(BlueprintCallable, Category="A2")
	void StartTimerWithCountdown(double ms); // thunk 0x145376ec0


	// ULuauBehavior / UActorComponent overrides (plain virtuals)
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121, 0x14541e780
	virtual void LuauSlot196_OnGameDataChanged() override;                                  // slot 196, 0x1453aaae0[22284] (no Super call)
	virtual void LuauSlot200_BindGameData() override;                                       // slot 200, 0x145392610[22284]
	virtual void LuauSlot201_UnbindNetVars() override;                                      // slot 201, 0x145398340[22284]
	virtual void LuauSlot203_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties) override; // slot 203, 0x1453efba0
	virtual void LuauSlot204_BuildDefaults(FNetworkedObject* Defaults) override;            // slot 204, 0x1453fe670
	virtual void LuauSlot207_DrawImGuiDebug() override;                                     // slot 207, 0x145412370

	friend class ATimerDisplay; // Tick 0x145458600 reads GetGameClockMs / GetCountdownClockMs (inlined)
	friend class AScoreboard; // UpdateScore 0x1453f9d30 records GetGameClockMs into the replay

protected:
	double GetServerTimeMs() const;
	double GetElapsedGameMs() const;                      // shipping 0x1453f9f50
	double GetCountdownElapsedMs(float NowMs = 0.f) const; // shipping 0x1453fb190
	double GetGameClockMs(float NowMs = 0.f) const;        // shipping 0x1453fb200
	double GetCountdownClockMs(float NowMs = 0.f) const;   // shipping 0x1453a1160[22284]

	// Previous-tick clock values (plain members in the unreflected gap +0x4C0..+0x4CF): written at the end of TickComponent and used to
	// detect second / end-of-timer crossings.
	double LastElapsedGameMs = 0.0;       // +0x4C0
	double LastCountdownElapsedMs = 0.0;  // +0x4C8
	// Luau property-bag writes (lookup 0x1446b9ff0 on the ULuauBehavior bag, then a typed setter). Their API is not reconstructed yet.
	void SetLuauNumber(FName Field, float Value); // setter 0x1446bd840
	void SetLuauBool(FName Field, bool Value);    // setter 0x1446bdc30
};
