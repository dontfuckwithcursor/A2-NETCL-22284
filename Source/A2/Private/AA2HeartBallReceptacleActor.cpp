// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x144702710): cited-game function CHANGED since CL 22284 (0x1446846c0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144709ef0): cited-game function CHANGED since CL 22284 (0x14468aa00); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453f9240): cited-game function CHANGED since CL 22284 (0x14536f310); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454e3a30): owned function CHANGED since CL 22284 (0x145453100); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454fd030): cited-game function CHANGED since CL 22284 (0x14546f2c0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145513820): owned function CHANGED since CL 22284 (0x145486030); re-reconstruct from the 31419 binary
// NOTE: done: ctor (0x1454e3a30), BeginPlay (0x1454ec9c0), OnBoxBeginOverlap (0x1454fd030), SetLocked (0x145510710).
// NOTE: Tick 0x145513820 moves balls entry -> inside socket (StepBallToward 0x1454fa660); GetActiveQuestIds 0x144709ef0 reads the
// NOTE:   pawn's ActiveQuests from UServerProgression.
// NOTE: Findings: 0x145484cd0 = AActor::SetHidden (push-model dirty); 0x1453f9240 = ADiscEntity::Freeze; UPrimitiveComponent vtable +0x730 =
// NOTE: SetCollisionEnabled, +0x738 = SetCollisionProfileName; USceneComponent +0x5a8 = SetMobility.
#include "AA2HeartBallReceptacleActor.h"
#include "Kismet/KismetMathLibrary.h"
#include "UA2PlayerQuestComponent.h"
#include "UServerProgression.h"
#include "ADiscEntity.h"
#include "AVRPawn.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"

// 0x1454e3a30: forwards its FObjectInitializer (needed by AA2HeartBallReceptacleGlyphActor's SetDefaultSubobjectClass)
AA2HeartBallReceptacleActor::AA2HeartBallReceptacleActor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	EntrySocketName = FName(TEXT("Entry"));
	InsideSocketName = FName(TEXT("Inside"));
	InterpolationSpeed = 100.f;
	bLocked = false;
	bPreventUsageWithoutActiveQuest = false;
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent->SetMobility(EComponentMobility::Static);

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComponent->SetMobility(EComponentMobility::Static);
	StaticMeshComponent->SetupAttachment(RootComponent);
	StaticMeshComponent->SetGenerateOverlapEvents(false);
	StaticMeshComponent->LDMaxDrawDistance = 1500.f;

	BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("Box"));
	BoxComponent->SetMobility(EComponentMobility::Static);
	BoxComponent->SetupAttachment(RootComponent);
}

void AA2HeartBallReceptacleActor::BeginPlay()
{
	Super::BeginPlay();
	if (GetLocalRole() == ROLE_Authority)
	{
		// Flip the flag so SetLocked re-applies the current state.
		const bool bWasLocked = bLocked;
		bLocked = !bWasLocked;
		SetLocked(bWasLocked);
	}
}

// 0x1454fa660: one constant-speed step of Ball toward Target (InterpolationSpeed +0x330); true once within 0.1 on every axis
bool AA2HeartBallReceptacleActor::StepBallToward(ADiscEntity* Ball, const FVector& Target, float DeltaSeconds) const
{
	const FVector Current = Ball->GetActorLocation();
	const FVector NewLocation = UKismetMathLibrary::VInterpTo_Constant(Current, Target, DeltaSeconds, InterpolationSpeed);
	Ball->SetActorLocation(NewLocation, false, nullptr, ETeleportType::None); // 0x14350cb10
	return FMath::Abs(NewLocation.X - Target.X) <= 0.1f && FMath::Abs(NewLocation.Y - Target.Y) <= 0.1f && FMath::Abs(NewLocation.Z - Target.Z) <= 0.1f;
}

// slot 158, 0x145513820: under HeartBallsLock (+0x300), balls move to the entry socket, then to the inside socket (StaticMeshComponent
// +0x350, GetSocketLocation vtable +0x4D8); arriving inside broadcasts OnHeartBallFinishedInterpolation. Dead balls are dropped; when
// no ball is still moving, the actor stops ticking (vtable +0x480).
void AA2HeartBallReceptacleActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds); // 0x143511db0
	FScopeLock Lock(&HeartBallsLock);
	bool bAnyMoving = false;
	for (auto It = HeartBalls.CreateIterator(); It; ++It)
	{
		ADiscEntity* Ball = It.Key();
		if (Ball == nullptr || !IsValid(Ball))
		{
			It.RemoveCurrent();
			continue;
		}
		EHeartBallInReceptacleState& State = It.Value();
		if (State == EHeartBallInReceptacleState::InterpolatingToEntry)
		{
			if (StepBallToward(Ball, StaticMeshComponent->GetSocketLocation(EntrySocketName), DeltaSeconds)) // +0x2A8
			{
				State = EHeartBallInReceptacleState::InterpolatingInside;
			}
		}
		else if (State == EHeartBallInReceptacleState::InterpolatingInside)
		{
			if (StepBallToward(Ball, StaticMeshComponent->GetSocketLocation(InsideSocketName), DeltaSeconds)) // +0x328
			{
				State = EHeartBallInReceptacleState::FinishedInterpolating;
				OnHeartBallFinishedInterpolation.Broadcast(Ball); // +0x298, 0x14348f090
			}
		}
		if (State != EHeartBallInReceptacleState::FinishedInterpolating)
		{
			bAnyMoving = true;
		}
	}
	if (!bAnyMoving)
	{
		SetActorTickEnabled(false);
	}
}

// 0x144709ef0 (AAProgression): the pawn's quest component (UServerProgression::PawnMapping +0x260), then its player instance
// (PlayerInstances +0x2B0) -> ActiveQuests (pair +0x120 = instance +0x118); null when any step is missing
const TSet<FGuid>* AA2HeartBallReceptacleActor::GetActiveQuestIds(AVRPawn* Pawn)
{
	if (Pawn == nullptr || !IsValid(Pawn) || Pawn->GetWorld() == nullptr)
	{
		return nullptr;
	}
	UServerProgression* Server = Pawn->GetWorld()->GetSubsystem<UServerProgression>(); // 0x144702c80
	if (Server == nullptr)
	{
		return nullptr;
	}
	const TObjectPtr<UA2PlayerQuestComponent>* Component = Server->PawnMapping.Find(Pawn);
	if (Component == nullptr || *Component == nullptr)
	{
		return nullptr;
	}
	const FAAPlayerQuestInstance* Instance = Server->PlayerInstances.Find(TWeakObjectPtr<UA2PlayerQuestComponent>(Component->Get())); // 0x144702710
	return Instance != nullptr ? &Instance->ActiveQuests : nullptr;
}

// native thunk 0x14531dcb0
void AA2HeartBallReceptacleActor::OnBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}

// native thunk 0x14531ea50
void AA2HeartBallReceptacleActor::SetLocked(const bool bLockedNotUnlocked)
{
	if (GetLocalRole() != ROLE_Authority || bLocked == bLockedNotUnlocked)
	{
		return;
	}
	bLocked = bLockedNotUnlocked;
	if (bLockedNotUnlocked)
	{
		BoxComponent->SetGenerateOverlapEvents(false);
		BoxComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		BoxComponent->OnComponentBeginOverlap.RemoveDynamic(this, &AA2HeartBallReceptacleActor::OnBoxBeginOverlap);
	}
	else
	{
		BoxComponent->OnComponentBeginOverlap.AddUniqueDynamic(this, &AA2HeartBallReceptacleActor::OnBoxBeginOverlap);
		BoxComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		BoxComponent->SetGenerateOverlapEvents(true);
	}
}


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// native thunk 0x14531dcb0
void AA2HeartBallReceptacleActor::OnBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ADiscEntity* Disc = Cast<ADiscEntity>(OtherActor);
	if (!IsValid(Disc) || !Disc->bIsHeartBall)
	{
		return;
	}
	if (bPreventUsageWithoutActiveQuest)
	{
		const TSet<FGuid>* ActiveQuests = GetActiveQuestIds(Disc->PlayerWhoSpawnedThisBall);
		if (ActiveQuests && !ActiveQuests->Contains(RequiredActiveQuestID))
		{
			return;
		}
	}
	Disc->Freeze(true);
	Disc->SetHidden(false);
	FScopeLock Lock(&HeartBallsLock);
	HeartBalls.Add(Disc, EHeartBallInReceptacleState::InterpolatingToEntry);
	SetActorTickEnabled(true);
}
#endif // CL 22284 reference (stubbed)
