// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145357040): cited-game function CHANGED since CL 22284 (0x145312150); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453219e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453220d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145322360); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145322680); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145322c70); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453238b0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145323b30); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14542d850): owned function CHANGED since CL 22284 (0x1453d68e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453dc320); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453f03b0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453f4d00); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453f5650); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done (mc helper #18): ctor 0x14542d850 (default ctor: ictor 0x145378e80 passes only GetObj(), AActor::AActor() 0x1434e0cc0),
// NOTE:   BeginPlay (slot 114, 0x14302f0a0), Tick (slot 158, 0x143039f30), PostInitializeComponents (slot 164, 0x144ad4910): all three are
// NOTE:   one-instruction jmps to the AActor implementations (AActor vtable slots 114/158/164 = 0x1434e8890/0x143511db0/0x143501260), i.e. Super only.
// NOTE:   UFUNCTIONs: BallInCup 0x1453dc320[22284], OnGoalBeginOverlap 0x1453f03b0[22284], SetCupVisibility 0x1453f4d00[22284], SetOutlineVisibility 0x1453f5650[22284].
// NOTE:   SetEnableHUDIndicator is a BlueprintImplementableEvent (no native body). Dtor 0x1453219e0[22284] is compiler-generated (OnBallInCup
// NOTE:   invocation-list free + AActor dtor). Every own function is real; nothing left.
// NOTE: Findings: 0x1453220d0[22284] = FGolfCupDelegate wrapper (OnBallInCup.Broadcast), 0x145357040 = ADiscEntity::StaticClass (the IDA name
// NOTE:   "____3::StaticClass" is garbled), 0x1437dd010 = USceneComponent::SetHiddenInGame(bool, EVisibilityPropagation) (r8b = 2 = Propagate).
// NOTE:   The ctor names its subobjects with narrow literals ("Normal Visual" etc. go through the ANSI FName ctor 0x141149d20) except
// NOTE:   TEXT("Root") (wide FName ctor 0x141149e70); kept that way. GoalTriggerVolume is created as a USphereComponent.
// NOTE:   SetCupVisibility does nothing when Show is false (test dl,dl / je ret at 0x1453f4d00[22284]): shipping behavior, kept.
// NOTE:   OnGoalBeginOverlap is not bound in native code (ctor/BeginPlay/PostInitializeComponents don't bind it); Blueprint binds it.
#include "AGolfCup.h"
#include "ADiscEntity.h"
#include "Components/SceneComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
// static_assert(STRUCT_OFFSET(AGolfCup, OnBallInCup) == 0x298, "AGolfCup::OnBallInCup +0x298");  // TODO(31419 layout): 22284 value, not re-derived (class layout changed non-uniformly); re-derive from the 31419 binary and re-enable
static_assert(STRUCT_OFFSET(AGolfCup, NormalVisual) == 0x2B0, "AGolfCup::NormalVisual +0x2B0");
static_assert(STRUCT_OFFSET(AGolfCup, HiddenVisual) == 0x2A8, "AGolfCup::HiddenVisual +0x2A8");
// static_assert(STRUCT_OFFSET(AGolfCup, GoalTriggerVolume) == 0x2B8, "AGolfCup::GoalTriggerVolume +0x2B8");  // TODO(31419 layout): 22284 value, not re-derived (class layout changed non-uniformly); re-derive from the 31419 binary and re-enable
static_assert(STRUCT_OFFSET(AGolfCup, OutlineMesh) == 0x2B8, "AGolfCup::OutlineMesh +0x2B8");
static_assert(sizeof(AGolfCup) == 0x2C0, "AGolfCup shipping size 0x2C0");
#endif

// ctor 0x14542d850
AGolfCup::AGolfCup()
{
	PrimaryActorTick.bCanEverTick = true; // or byte [this+0x3A], 2

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	NormalVisual = CreateDefaultSubobject<USceneComponent>("Normal Visual");
	NormalVisual->SetupAttachment(Root);

	HiddenVisual = CreateDefaultSubobject<USceneComponent>("Hidden Visual");
	HiddenVisual->SetupAttachment(Root);

	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): GoalTriggerVolume = CreateDefaultSubobject<USphereComponent>("Goal Trigger Volume");
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): GoalTriggerVolume->SetupAttachment(Root);

	OutlineMesh = CreateDefaultSubobject<UStaticMeshComponent>("Outline Mesh");
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): OutlineMesh->SetupAttachment(GoalTriggerVolume);
}
// vslot 114, 0x14302f0a0: jmp AActor::BeginPlay
void AGolfCup::BeginPlay()
{
	Super::BeginPlay();
}
// vslot 158, 0x143039f30: jmp AActor::Tick
void AGolfCup::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}
// vslot 164, 0x144ad4910: jmp AActor::PostInitializeComponents
void AGolfCup::PostInitializeComponents()
{
	Super::PostInitializeComponents();
}

#if 0 // CL 31419: the CL 22284 reconstruction below has no 31419 counterpart under the same name
       // (UFUNCTION/type renamed or removed). Kept as reference for the 31419 equivalent; not compiled.
// native thunk 0x145322680[22284], impl 0x1453dc320[22284]
void AGolfCup::BallInCup(int32 Score)
{
	OnBallInCup.Broadcast(this, Score);
}
// native thunk 0x145322c70[22284], impl 0x1453f03b0[22284]
void AGolfCup::OnGoalBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (Cast<ADiscEntity>(OtherActor))
	{
		OnBallInCup.Broadcast(this, 3);
	}
}
// native thunk 0x1453238b0[22284], impl 0x1453f4d00[22284]
void AGolfCup::SetCupVisibility(bool Show)
{
	if (Show)
	{
		NormalVisual->SetHiddenInGame(!Show, true);
		HiddenVisual->SetHiddenInGame(Show, true);
	}
}
// native thunk 0x145323b30[22284], impl 0x1453f5650[22284]
void AGolfCup::SetOutlineVisibility(bool Show)
{
	OutlineMesh->SetHiddenInGame(!Show, true);
}
#endif // CL 22284 reference


