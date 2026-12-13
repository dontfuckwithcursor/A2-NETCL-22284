// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x14534b8c0): cited-game function CHANGED since CL 22284 (0x145302a10); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453f9cb0): cited-game function CHANGED since CL 22284 (0x14536fba0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453fac60): cited-game function CHANGED since CL 22284 (0x145370fd0); re-reconstruct from the 31419 binary
// NOTE: (mc helper #17) all own code real: ctor 0x1453dfb60, BeginPlay 0x1453ea130, Tick 0x14541baa0, GetAlpha 0x1453f9cb0,
// NOTE:   GetPlaybackPos 0x1453fac60, HandleTimelineUpdate 0x1453fcba0, PlayBw/PlayFw (thunks inline FTimeline::Reverse 0x143fc4650 / Play 0x143fbe4c0).
// NOTE:   dtor 0x14534b8c0 is implicit (~FTimeline 0x1434bc6e0, then ~AActor).
// NOTE: Findings: the tester does NOT use UASimpleTimelineComponent. It owns its own FTimeline at +0x2B0. With bUseCurve and curve set, BeginPlay
// NOTE:   binds HandleTimelineUpdate via FTimeline::AddInterpFloat 0x143f9e0e0, which stores the curve value in CurveEventValue (+0x2A8).
// NOTE:   Tick's debug strings are built every frame, but their consumer (a debug print/draw call) is compiled out of shipping. Only its argument
// NOTE:   calls survive (GetPlaybackPosition, GetWorld), and they are kept 1:1 below.
#include "AA2TimelineTester.h"
#include "Curves/CurveFloat.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(AActor) == 0x2A0, "AActor shipping size 0x2A0");
static_assert(STRUCT_OFFSET(AA2TimelineTester, duration) == 0x2A0, "shipping 0x2A0");
static_assert(STRUCT_OFFSET(AA2TimelineTester, bUseCurve) == 0x2A4, "shipping 0x2A4");
static_assert(STRUCT_OFFSET(AA2TimelineTester, curve) == 0x2A8, "shipping 0x2A8");
static_assert(STRUCT_OFFSET(AA2TimelineTester, CurveEventValue) == 0x2B0, "shipping 0x2B0");
static_assert(STRUCT_OFFSET(AA2TimelineTester, Timeline) == 0x2B8, "shipping 0x2B8");
static_assert(sizeof(AA2TimelineTester) == 0x350, "AA2TimelineTester shipping size 0x350");
#endif

// ctor 0x1453dfb60
AA2TimelineTester::AA2TimelineTester(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	duration = 5.0f;
	bUseCurve = false;
	curve = nullptr;
	CurveEventValue = 0.f;
	// Timeline: FTimeline default ctor (LengthMode TL_LastKeyFrame, Length 5, PlayRate 1).
	PrimaryActorTick.bCanEverTick = true;
}

// slot 114, 0x1453ea130
void AA2TimelineTester::BeginPlay()
{
	Super::BeginPlay();
	Timeline.SetTimelineLength(duration);
	Timeline.SetLooping(false);
	Timeline.SetTimelineLengthMode(TL_TimelineLength);
	if (bUseCurve && curve)
	{
		FOnTimelineFloat UpdateFunc;
		UpdateFunc.BindUFunction(this, FName("HandleTimelineUpdate"));
		Timeline.AddInterpFloat(curve, UpdateFunc);
	}
}

// slot 158, 0x14541baa0
void AA2TimelineTester::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	Timeline.TickTimeline(DeltaSeconds);

	const FString CurveText = FString::Printf(TEXT("Curve Event-based value: %f"), CurveEventValue);
	(void)GetWorld(); // compiled-out debug output consumer: argument calls only
	const FString PosText = FString::Printf(TEXT("Playback Pos: %f"), Timeline.GetPlaybackPosition());
	(void)Timeline.GetPlaybackPosition();
	(void)GetWorld();
	const FString AlphaText = FString::Printf(TEXT("Alpha: %f"), GetAlpha());
	(void)Timeline.GetPlaybackPosition();
	(void)GetWorld();
}

// native thunk 0x14534cda0, impl 0x1453f9cb0
float AA2TimelineTester::GetAlpha() const
{
	return FMath::Clamp(FMath::GetRangePct(0.f, duration, Timeline.GetPlaybackPosition()), 0.f, 1.f);
}

// native thunk 0x14534d050, impl 0x1453fac60
float AA2TimelineTester::GetPlaybackPos() const
{
	return Timeline.GetPlaybackPosition();
}

// native thunk 0x14534d1e0, impl 0x1453fcba0
void AA2TimelineTester::HandleTimelineUpdate(float curVal)
{
	CurveEventValue = curVal;
}

// native thunk 0x14534da10 (FTimeline::Reverse 0x143fc4650 inlined into the thunk)
void AA2TimelineTester::PlayBw()
{
	Timeline.Reverse();
}

// native thunk 0x14534da30 (FTimeline::Play 0x143fbe4c0 inlined into the thunk)
void AA2TimelineTester::PlayFw()
{
	Timeline.Play();
}
