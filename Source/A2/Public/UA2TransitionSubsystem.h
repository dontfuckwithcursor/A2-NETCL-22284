// @reconstructed (CL 31419)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/EngineSubsystem.h"
#include "UImGuiDebuggable.h"
#include "Containers/Ticker.h"
#include "UA2TransitionSubsystem.generated.h"

class A2LoadingPlayer;

// shipping size 0x78
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2TransitionSubsystem : public UEngineSubsystem, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	// Layout (CL 31419, ictor 0x145351080 / dtor 0x145351d90): UEngineSubsystem ends +0x30; IImGuiDebuggable base +0x30..+0x4F (I-vtable
	// 0x14859cbd0, no slot overridden; see UImGuiDebuggable.h). CL 22284 had the ticker at +0x50 and a TArray<FString> at +0x78; in CL 31419
	// the reflected LocalLoadingPlayer takes +0x50, the ticker moved to +0x58 and the fade state packs into +0x68..+0x77.
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TObjectPtr<A2LoadingPlayer> LocalLoadingPlayer; // 0x0050

	FTSTicker::FDelegateHandle TickerHandle;           // shipping +0x58 (Initialize 0x145442a90; only released by the dtor)
	int32 BlackoutTicksRemaining = 500;                // shipping +0x68 (ictor 500; Tick decrements it at full black, OnFadedToBlack sets 900)
	float FadeColorScale = 1.0f;                       // shipping +0x6C (1 = fully visible, 0 = black)
	bool bFading = false;                              // shipping +0x70
	bool bFadingToBlack = false;                       // shipping +0x71
	bool bFadingFromBlack = false;                     // shipping +0x72
	float PullUpDelayRemaining = 0.f;                  // shipping +0x74 (CL 31419, name inferred: PullUpGame's argument; Tick holds the fade-in while > 0)

	UFUNCTION(BlueprintCallable, Category="A2")
	void LoadTransitionMap(); // thunk 0x14531db40

	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // slot 88 0x145442a90

	// Non-reflected natives.
	void PullUpGame(float Delay);  // 0x14544b860 (log "PullUpGame", A2TransitionSubsystem.cpp:91); CL 31419 adds the delay argument
	bool Tick(float DeltaTime);   // 0x145458970, FTSTicker callback bound in Initialize
	void FadeFromBlack();         // inlined into PullUpGame and Tick (log "FadeFromBlack", A2TransitionSubsystem.cpp:131)
	void OnFadedToBlack();        // inlined into Tick (log "OnFadedToBlack", A2TransitionSubsystem.cpp:145)
	void OnFadedFromBlack();      // inlined into Tick (log "OnFadedFromBlack", A2TransitionSubsystem.cpp:154)
	void UpdateFade();            // 0x14545c180 (name inferred): pushes FadeColorScale to the HMD compositor
};
