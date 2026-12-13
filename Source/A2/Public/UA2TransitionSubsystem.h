// @wip (CL 31419 delta)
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
	// Layout (mc helper #14): UEngineSubsystem ends +0x30; IImGuiDebuggable base +0x30..+0x4F (I-vtable 0x14859cbd0, no slot overridden;
	// its I-side state is written by the inlined IImGuiDebuggable ctor/dtor (ictor 0x145351080, dtor 0x145351d90), see UImGuiDebuggable.h).
	FTSTicker::FDelegateHandle TickerHandle;           // shipping +0x50 (Initialize 0x145442a90; only released by the dtor)
	// +0x60..+0x6B: not written by the ctor and not touched by any function of this class.
	uint8 Pad_0060[0x0C];
	int32 BlackoutTicksRemaining = 500;                // shipping +0x6C (ctor 500; Tick decrements it at full black, OnFadedToBlack sets 900)

	UPROPERTY(BlueprintReadWrite, Category="A2")
	TObjectPtr<A2LoadingPlayer> LocalLoadingPlayer; // 0x0050

	UFUNCTION(BlueprintCallable, Category="A2")
	void LoadTransitionMap(); // thunk 0x14531db40

	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // slot 88 0x145442a90

	// Non-reflected natives (mc helper #14).
	void PullUpGame();            // 0x14544b860 (log "PullUpGame", A2TransitionSubsystem.cpp:239); called by AVRPawn::FinishLoadingScreen 0x1455b06b0
	bool Tick(float DeltaTime);   // 0x145458970, FTSTicker callback bound in Initialize
	void OnFadedToBlack();        // inlined into Tick (log "OnFadedToBlack", A2TransitionSubsystem.cpp:118)
	void OnFadedFromBlack();      // inlined into Tick (log "OnFadedFromBlack", A2TransitionSubsystem.cpp:154)
	void UpdateFade();            // 0x14545c180 (name inferred): pushes FadeColorScale to the HMD compositor

	TArray<FString> UnknownStrings_0078;               // shipping +0x78 (ctor zeroes it; only the dtor touches it: stride 0x10, frees +0x00 per element)
	float FadeColorScale = 1.0f;                       // shipping +0x88 (1 = fully visible, 0 = black)
	bool bFading = false;                              // shipping +0x8C
	bool bFadingToBlack = false;                       // shipping +0x8D
	bool bFadingFromBlack = false;                     // shipping +0x8E
};
