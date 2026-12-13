// @wip (CL 31419 delta)
// TODO(ida31419 0x145351d90): cited-game function CHANGED since CL 22284 (0x145308b90); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x14530a040); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x14530a060); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453e1920); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453e9810); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145442a90): owned function CHANGED since CL 22284 (0x1453ee460); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14545c180): cited-game function CHANGED since CL 22284 (0x145404c30); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: mc helper #14: complete (every own function is real; UpdateFade calls the Meta XR SetColorScaleAndOffset). Original file A2\Private\Game\A2TransitionSubsystem.cpp.
// NOTE:   Real: EnterLoadingScreen 0x1453e1920[22284], FadeToBlack (thunk 0x14530a040[22284] calls the same ICF-folded body), FadeFromBlack 0x1453e9810[22284],
// NOTE:   LoadTransitionMap (thunk 0x14531db40 calls the empty COMDAT 0x140faad80), Initialize (slot 88, 0x145442a90), PullUpGame 0x14544b860,
// NOTE:   Tick 0x145458970 (FTSTicker callback; inlines FadeFromBlack, OnFadedToBlack, OnFadedFromBlack), UpdateFade 0x14545c180.
// NOTE:   Ctor: none declared. Ictor 0x145351080 calls the default UEngineSubsystem ctor 0x143f5c810 and only sets member defaults
// NOTE:   (+0x6C = 500, +0x88 = 1.0f, the rest zero), which are the in-class initializers. Dtor 0x145351d90 (slot 0) is compiler-generated
// NOTE:   (TArray<FString> +0x78, TWeakPtr ticker handle +0x50, IImGuiDebuggable tail); it does NOT remove the ticker.
// NOTE: UpdateFade calls UOculusXRFunctionLibrary::SetColorScaleAndOffset (0x144898ac0) from the engine's Meta XR plugin (OculusXRHMD).
// NOTE: Findings: 0x149ad52c0 = GUsingNullRHI (GRHIGlobals.UsingNullRHI; only writer is RHIInit's "NullRHI" path 0x142cb7025).
// NOTE:   GEngine+0xE40 = XRSystem. 0x147408c70 = FLinearColor::Black (White/Gray/Black/Transparent at 0x147408c50..80).
// NOTE:   0x145321dc0 = A2LoadingPlayer::OnTick UHT caller. 0x145425520 = GEngine->GetEngineSubsystem<UA2TransitionSubsystem>().
#include "UA2TransitionSubsystem.h"
#include "A2LoadingPlayer.h"
#include "Engine/Engine.h"
#include "IXRTrackingSystem.h"
#include "RHIGlobals.h"
#include "OculusXRFunctionLibrary.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
// static_assert(STRUCT_OFFSET(UA2TransitionSubsystem, ImGuiRegistration) == 0x38, "UA2TransitionSubsystem IImGuiDebuggable +0x30: ImGuiRegistration +0x38");  // TODO(31419 layout): 22284 value, not re-derived (class layout changed non-uniformly); re-derive from the 31419 binary and re-enable
// static_assert(STRUCT_OFFSET(UA2TransitionSubsystem, TickerHandle) == 0x50, "UA2TransitionSubsystem::TickerHandle +0x50");  // TODO(31419 layout): 22284 value, not re-derived (class layout changed non-uniformly); re-derive from the 31419 binary and re-enable
// static_assert(STRUCT_OFFSET(UA2TransitionSubsystem, Pad_0060) == 0x60, "UA2TransitionSubsystem::Pad_0060 +0x60");  // TODO(31419 layout): 22284 value, not re-derived (class layout changed non-uniformly); re-derive from the 31419 binary and re-enable
// static_assert(STRUCT_OFFSET(UA2TransitionSubsystem, BlackoutTicksRemaining) == 0x6C, "UA2TransitionSubsystem::BlackoutTicksRemaining +0x6C");  // TODO(31419 layout): 22284 value, not re-derived (class layout changed non-uniformly); re-derive from the 31419 binary and re-enable
static_assert(STRUCT_OFFSET(UA2TransitionSubsystem, LocalLoadingPlayer) == 0x50, "UA2TransitionSubsystem::LocalLoadingPlayer +0x50");
// static_assert(STRUCT_OFFSET(UA2TransitionSubsystem, UnknownStrings_0078) == 0x78, "UA2TransitionSubsystem::UnknownStrings_0078 +0x78");  // TODO(31419 layout): 22284 value, not re-derived (class layout changed non-uniformly); re-derive from the 31419 binary and re-enable
// static_assert(STRUCT_OFFSET(UA2TransitionSubsystem, FadeColorScale) == 0x88, "UA2TransitionSubsystem::FadeColorScale +0x88");  // TODO(31419 layout): 22284 value, not re-derived (class layout changed non-uniformly); re-derive from the 31419 binary and re-enable
// static_assert(STRUCT_OFFSET(UA2TransitionSubsystem, bFading) == 0x8C, "UA2TransitionSubsystem::bFading +0x8C");  // TODO(31419 layout): 22284 value, not re-derived (class layout changed non-uniformly); re-derive from the 31419 binary and re-enable
// static_assert(STRUCT_OFFSET(UA2TransitionSubsystem, bFadingToBlack) == 0x8D, "UA2TransitionSubsystem::bFadingToBlack +0x8D");  // TODO(31419 layout): 22284 value, not re-derived (class layout changed non-uniformly); re-derive from the 31419 binary and re-enable
// static_assert(STRUCT_OFFSET(UA2TransitionSubsystem, bFadingFromBlack) == 0x8E, "UA2TransitionSubsystem::bFadingFromBlack +0x8E");  // TODO(31419 layout): 22284 value, not re-derived (class layout changed non-uniformly); re-derive from the 31419 binary and re-enable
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
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
	return {};
}
// inlined into Tick 0x1453f9578[22284] (A2TransitionSubsystem.cpp:118)
void UA2TransitionSubsystem::OnFadedToBlack()
{
	UE_LOG(LogTemp, Warning, TEXT("OnFadedToBlack"));
	BlackoutTicksRemaining = 900;
}
// inlined into Tick 0x1453f9523[22284] (A2TransitionSubsystem.cpp:154)
void UA2TransitionSubsystem::OnFadedFromBlack()
{
	UE_LOG(LogTemp, Warning, TEXT("OnFadedFromBlack"));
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
void UA2TransitionSubsystem::PullUpGame()
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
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


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// 0x145458970
bool UA2TransitionSubsystem::Tick(float DeltaTime)
{
	const float ClampedDeltaTime = FMath::Min(DeltaTime, 0.05f); // minss 0x14741C018[22284] (0x3D4CCCCD)

	if (LocalLoadingPlayer)
	{
		LocalLoadingPlayer->OnTick(ClampedDeltaTime); // UHT caller 0x145321dc0
	}

	if (FadeColorScale == 0.0f)
	{
		if (BlackoutTicksRemaining-- <= 0)
		{
			UE_LOG(LogTemp, Warning, TEXT("Faded from black because the game hit loading blackout time limit"));
			FadeFromBlack(); // inlined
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
// 0x14544b860
void UA2TransitionSubsystem::PullUpGame()
{
	UE_LOG(LogTemp, Log, TEXT("PullUpGame"));
	FadeFromBlack(); // inlined
}
#endif // CL 22284 reference (stubbed)
