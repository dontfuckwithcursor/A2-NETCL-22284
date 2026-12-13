// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145387790): cited-game function CHANGED since CL 22284 (0x145333e50); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14546ebb0): owned function CHANGED since CL 22284 (0x1453df280); re-reconstruct from the 31419 binary
// NOTE: (mc helper #31) done: ctor 0x145466ab0, BeginPlay 0x14546ebb0, TickComponent 0x14548c230; layout asserted. Nothing left.
// NOTE: Slots verified against the USceneComponent vtable: only 0 (implicit dtor 0x145387790), 118 (BeginPlay) and 121 (TickComponent)
// NOTE:   differ (190 slots each). No UFUNCTIONs.
// NOTE: Moves the owning actor back and forth between startPos and endPos (owner-relative, converted to world space at BeginPlay):
// NOTE:   Alpha ping-pongs in [0, 1] at `speed` per second, reflecting at both ends. Non-reflected members +0x264/+0x268/+0x270/+0x288 named
// NOTE:   from that use (INFERRED).
#include "UPlatformComponent.h"
#include "GameFramework/Actor.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(USceneComponent) == 0x240, "USceneComponent shipping size 0x240");
static_assert(STRUCT_OFFSET(UPlatformComponent, startPos) == 0x240, "shipping +0x240");
static_assert(STRUCT_OFFSET(UPlatformComponent, endPos) == 0x258, "shipping +0x258");
static_assert(STRUCT_OFFSET(UPlatformComponent, speed) == 0x270, "shipping +0x270");
static_assert(STRUCT_OFFSET(UPlatformComponent, Alpha) == 0x274, "shipping +0x274");
static_assert(STRUCT_OFFSET(UPlatformComponent, bMovingForward) == 0x278, "shipping +0x278");
static_assert(STRUCT_OFFSET(UPlatformComponent, WorldStartPos) == 0x280, "shipping +0x280");
static_assert(STRUCT_OFFSET(UPlatformComponent, WorldEndPos) == 0x298, "shipping +0x298");
static_assert(sizeof(UPlatformComponent) == 0x2B0, "UPlatformComponent shipping size 0x2B0");
#endif

// 0x145466ab0: default ctor (FObjectInitializer::Get() 0x14138ea00 -> USceneComponent 0x1437b0950). +0x42 |= 2 =
// PrimaryComponentTick.bCanEverTick; one qword store 0x3F800000 at +0x260 = speed 1.0f + Alpha 0.0f; +0x268 = 1 (bMovingForward).
UPlatformComponent::UPlatformComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	speed = 1.f;
}

// slot 118, 0x14546ebb0: Super (0x1436f9ba0); Owner = OwnerPrivate (+0x98, no null check); its transform is AActor::GetActorTransform
// inlined (RootComponent +0x1A8 ? ComponentToWorld +0x1D0 : FTransform::Identity), resolved once and read through the reference
// for both points; FTransform::TransformPosition inlined (scale, quat rotate, translate).
void UPlatformComponent::BeginPlay()
{
	Super::BeginPlay();
	const FTransform& OwnerTransform = GetOwner()->GetActorTransform();
	WorldStartPos = OwnerTransform.TransformPosition(startPos);
	WorldEndPos = OwnerTransform.TransformPosition(endPos);
}

// slot 121, 0x14548c230: Super (0x14371c670); Alpha += (bMovingForward ? DeltaTime : -DeltaTime) * speed (sign flip = xor 0x80000000
// mask 0x147350060[22284]). Alpha > 1.0f (0x14733d7ec[22284]) -> Alpha = 2.0f (0x147366f50[22284]) - Alpha; else Alpha < 0 (comiss/jae: also taken for NaN)
// -> Alpha = -Alpha; both reflections toggle bMovingForward. Then AActor::SetActorLocation (0x14350cb10) on OwnerPrivate with
// Lerp(WorldStartPos, WorldEndPos, (double)Alpha) = Start + (End - Start) * Alpha, bSweep false, no hit result, ETeleportType::None.
void UPlatformComponent::TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	const float Step = bMovingForward ? DeltaTime : -DeltaTime;
	Alpha += Step * speed;
	if (Alpha > 1.f)
	{
		Alpha = 2.f - Alpha;
		bMovingForward = !bMovingForward;
	}
	else if (!(Alpha >= 0.f))
	{
		Alpha = -Alpha;
		bMovingForward = !bMovingForward;
	}
	GetOwner()->SetActorLocation(FMath::Lerp(WorldStartPos, WorldEndPos, Alpha), false, nullptr, ETeleportType::None);
}
