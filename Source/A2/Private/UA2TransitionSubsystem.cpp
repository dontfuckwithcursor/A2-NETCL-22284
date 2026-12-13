// @reconstructed (CL 31419)
// NOTE: Original file A2\Private\Game\A2TransitionSubsystem.cpp. Every own function is real; UpdateFade calls the Meta XR SetColorScaleAndOffset.
// NOTE:   Initialize (slot 88, 0x145442a90), PullUpGame 0x14544b860 (CL 31419: takes a delay; inlines FadeFromBlack), Tick 0x145458970
// NOTE:   (FTSTicker callback; inlines FadeFromBlack, OnFadedToBlack, OnFadedFromBlack), UpdateFade 0x14545c180, LoadTransitionMap (thunk
// NOTE:   0x14531db40 calls the empty COMDAT 0x140faad80). CL 22284's EnterLoadingScreen / FadeToBlack have no CL 31419 counterpart (no
// NOTE:   function in the image sets +0x71); they are kept in the reference block at the end of this file.
// NOTE:   Ictor 0x145351080 only sets member defaults (+0x68 = 500, +0x6C = 1.0f, the rest zero), which are the in-class initializers.
// NOTE:   Dtor 0x145351d90 (slot 0) is compiler-generated (ticker handle +0x58, IImGuiDebuggable tail); it does NOT remove the ticker.
// NOTE: Findings: 0x149ad52c0 = GUsingNullRHI. GEngine+0xE40 = XRSystem. 0x147408c70 = FLinearColor::Black.
// NOTE:   0x145321dc0 = A2LoadingPlayer::OnTick UHT caller. 0x145425520 = GEngine->GetEngineSubsystem<UA2TransitionSubsystem>().
#include "UA2TransitionSubsystem.h"
#include "A2LoadingPlayer.h"
#include "Engine/Engine.h"
#include "IXRTrackingSystem.h"
#include "RHIGlobals.h"
#include "OculusXRFunctionLibrary.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UA2TransitionSubsystem, LocalLoadingPlayer) == 0x50, "UA2TransitionSubsystem::LocalLoadingPlayer +0x50");
static_assert(STRUCT_OFFSET(UA2TransitionSubsystem, TickerHandle) == 0x58, "UA2TransitionSubsystem::TickerHandle +0x58");
static_assert(STRUCT_OFFSET(UA2TransitionSubsystem, BlackoutTicksRemaining) == 0x68, "UA2TransitionSubsystem::BlackoutTicksRemaining +0x68");
static_assert(STRUCT_OFFSET(UA2TransitionSubsystem, FadeColorScale) == 0x6C, "UA2TransitionSubsystem::FadeColorScale +0x6C");
static_assert(STRUCT_OFFSET(UA2TransitionSubsystem, bFading) == 0x70, "UA2TransitionSubsystem::bFading +0x70");
static_assert(STRUCT_OFFSET(UA2TransitionSubsystem, bFadingToBlack) == 0x71, "UA2TransitionSubsystem::bFadingToBlack +0x71");
static_assert(STRUCT_OFFSET(UA2TransitionSubsystem, bFadingFromBlack) == 0x72, "UA2TransitionSubsystem::bFadingFromBlack +0x72");
static_assert(STRUCT_OFFSET(UA2TransitionSubsystem, PullUpDelayRemaining) == 0x74, "UA2TransitionSubsystem::PullUpDelayRemaining +0x74");
static_assert(sizeof(UA2TransitionSubsystem) == 0x78, "UA2TransitionSubsystem size 0x78");
#endif
// slot 88 (USubsystem::Initialize), 0x145442a90. No parent call in the binary (USubsystem::Initialize is an empty inline).
void UA2TransitionSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	// FTickerDelegate::CreateUObject (instance vtable 0x147b01f30, method 0x145458970); AddTicker 0x140fd0f00 with delay 0.0f (xmm3 = 0).
	TickerHandle = FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateUObject(this, &UA2TransitionSubsystem::Tick));
}
// 0x145458970
bool UA2TransitionSubsystem::Tick(float DeltaTime)
{
	const float ClampedDeltaTime = FMath::Min(DeltaTime, 0.05f);

	if (LocalLoadingPlayer)
	{
		LocalLoadingPlayer->OnTick(ClampedDeltaTime); // UHT caller 0x145321dc0
	}

	// CL 31419: a pending PullUpGame delay holds the screen black (only while fully black) and skips the rest of the tick.
	if (PullUpDelayRemaining > 0.0f && FadeColorScale == 0.0f)
	{
		PullUpDelayRemaining -= ClampedDeltaTime;
		return true;
	}

	if (FadeColorScale == 0.0f)
	{
		if (BlackoutTicksRemaining-- <= 0)
		{
			UE_LOG(LogTemp, Warning, TEXT("Faded from black because the game hit loading blackout time limit"));
			FadeFromBlack(); // inlined
			PullUpDelayRemaining = 0.f;
			UpdateFade();
		}
	}

	if (bFading)
	{
		if (bFadingFromBlack)
		{
			FadeColorScale += ClampedDeltaTime * 2.0f; // emitted as (d + d) + FadeColorScale
			if (FadeColorScale >= 1.0f)
			{
				FadeColorScale = 1.0f;
				bFading = false;
				bFadingFromBlack = false;
				OnFadedFromBlack(); // inlined
			}
		}
		if (bFadingToBlack)
		{
			FadeColorScale -= ClampedDeltaTime * 2.0f;
			if (FadeColorScale <= 0.0f) // comiss/ja: !(FadeColorScale > 0)
			{
				FadeColorScale = 0.0f;
				bFading = false;
				bFadingToBlack = false;
				OnFadedToBlack(); // inlined
			}
		}
		UpdateFade();
	}
	return true;
}
// inlined into Tick 0x145458970 (A2TransitionSubsystem.cpp:145)
void UA2TransitionSubsystem::OnFadedToBlack()
{
	UE_LOG(LogTemp, Warning, TEXT("OnFadedToBlack"));
	BlackoutTicksRemaining = 900;
	PullUpDelayRemaining = 0.f;
}
// inlined into Tick 0x145458970 (A2TransitionSubsystem.cpp:154)
void UA2TransitionSubsystem::OnFadedFromBlack()
{
	UE_LOG(LogTemp, Warning, TEXT("OnFadedFromBlack"));
	PullUpDelayRemaining = 0.f;
}

// inlined into PullUpGame 0x14544b860 and Tick 0x145458970 (A2TransitionSubsystem.cpp:131)
void UA2TransitionSubsystem::FadeFromBlack()
{
	if (!bFadingFromBlack)
	{
		UE_LOG(LogTemp, Log, TEXT("FadeFromBlack"));
	}
	bFading = true;
	bFadingToBlack = false;
	bFadingFromBlack = true;
}
// 0x14545c180
void UA2TransitionSubsystem::UpdateFade()
{
	if (GEngine && GEngine->XRSystem.IsValid() && !GUsingNullRHI)
	{
		UOculusXRFunctionLibrary::SetColorScaleAndOffset(FLinearColor(FadeColorScale, FadeColorScale, FadeColorScale, 1.0f), FLinearColor::Black, false); // 0x144898ac0
	}
}
// native thunk 0x14531db40: calls the empty COMDAT 0x140faad80, so the body is empty.
void UA2TransitionSubsystem::LoadTransitionMap()
{
}


// 0x14544b860
void UA2TransitionSubsystem::PullUpGame(float Delay)
{
	UE_LOG(LogTemp, Log, TEXT("PullUpGame"));
	FadeFromBlack(); // inlined
	PullUpDelayRemaining = Delay;
	UpdateFade();
}

#if 0 // CL 31419: the CL 22284 reconstruction below has no 31419 counterpart under the same name
       // (UFUNCTION/type renamed or removed). Kept as reference for the 31419 equivalent; not compiled.
// native thunk 0x14530a040[22284], impl 0x1453e1920[22284]
void UA2TransitionSubsystem::EnterLoadingScreen()
{
	bFading = true;
	bFadingToBlack = true;
	bFadingFromBlack = false;
	UpdateFade();
}
// 0x1453e9810[22284]
void UA2TransitionSubsystem::FadeFromBlack()
{
	if (!bFadingFromBlack)
	{
		UE_LOG(LogTemp, Log, TEXT("FadeFromBlack"));
	}
	bFading = true;
	bFadingToBlack = false;
	bFadingFromBlack = true;
	UpdateFade();
}
// native thunk 0x14530a040[22284]: same body as EnterLoadingScreen (the linker folded the identical bodies into 0x1453e1920[22284]).
void UA2TransitionSubsystem::FadeToBlack()
{
	bFading = true;
	bFadingToBlack = true;
	bFadingFromBlack = false;
	UpdateFade();
}
#endif // CL 22284 reference
