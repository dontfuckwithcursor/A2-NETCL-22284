// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145370be0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14540df20): owned function CHANGED since CL 22284 (0x145391110); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453eea90): cited-game function CHANGED since CL 22284 (0x145397390); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14539ef30); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14540ae80): cited-game function CHANGED since CL 22284 (0x1453b29a0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14540e170): cited-game function CHANGED since CL 22284 (0x1453b41d0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14541ece0): owned function CHANGED since CL 22284 (0x1453c90b0); re-reconstruct from the 31419 binary
// NOTE: done: OverlapBegin (0x14540ae80), OverlapEnd (0x14540b280), ReachBegin (0x14540e170), ReachEnd (0x14540e300).
// NOTE: Each one enables component tick (slot 123, SetComponentTickEnabled) from the zone flags at +0x491..+0x495.
// NOTE: Disc player = AVRPawn::GetPlayerByID(World, Disc->GetLastHitPlayerID()), or AVRPawn::GetLocalPlayer(World) when the ID is -1.
// NOTE: Shipping does not null-check the disc when only a UBallComponent matched; the null check here is added.
#include "UPasserSpawnerComponent.h"
#include "A2LuauClasses.h"
#include "ADiscEntity.h"
#include "AVRPawn.h"
#include "ADiscEntity.h"
#include "AVRPawn.h"
#include "UBallComponent.h"
#include "UA2PlayerEntity.h"
#include "Components/SphereComponent.h"
#include "Kismet/KismetMathLibrary.h"

UPasserSpawnerComponent::UPasserSpawnerComponent()
{
	// ctor 0x1453e3b90 (ULuauBehavior ctor 0x146720250[22284] first)
	InterpSpeed = 20.f; // +0x478 = 0x41A00000
	bDiscHeldInZone = bDiscBeingHeld = bCatchPending = bReachPending = bReachActive = false; // +0x491..+0x495
	PrimaryComponentTick.bCanEverTick = true;           // +0x42 |= 2
	PrimaryComponentTick.bStartWithTickEnabled = false; // +0x42 &= ~4
	PassingPlayer = nullptr; // +0x4C0 / +0x4C8 zeroed
	SpawnedPasser = nullptr;
	ComponentName = FString("passerSpawner"); // +0x360
}

// 0x1453ece10: the "Catch" / "Reach" tagged child spheres get the overlap handlers
void UPasserSpawnerComponent::BeginPlay()
{
	Super::BeginPlay(); // 0x144752a70
	TArray<USceneComponent*> Children;
	GetChildrenComponents(false, Children); // 0x14583b1e0[22284]
	for (USceneComponent* Child : Children)
	{
		if (Child == nullptr)
		{
			continue;
		}
		if (Child->ComponentHasTag(FName("Catch")))
		{
			CatchCollider = Cast<USphereComponent>(Child); // +0x480
		}
		else if (Child->ComponentHasTag(FName("Reach")))
		{
			ReachCollider = Cast<USphereComponent>(Child); // +0x488
		}
	}
	if (CatchCollider != nullptr && ReachCollider != nullptr)
	{
		CatchCollider->OnComponentBeginOverlap.AddUniqueDynamic(this, &UPasserSpawnerComponent::OverlapBegin);
		CatchCollider->OnComponentEndOverlap.AddUniqueDynamic(this, &UPasserSpawnerComponent::OverlapEnd);
		ReachCollider->OnComponentBeginOverlap.AddUniqueDynamic(this, &UPasserSpawnerComponent::ReachBegin);
		ReachCollider->OnComponentEndOverlap.AddUniqueDynamic(this, &UPasserSpawnerComponent::ReachEnd);
	}
}

// 0x14541ece0
void UPasserSpawnerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

AVRPawn* UPasserSpawnerComponent::ResolveDiscPlayer(ADiscEntity* Disc) const
{
	const int32 PlayerID = Disc->GetLastHitPlayerID(); // 0x1453fa860
	return PlayerID == -1 ? AVRPawn::GetLocalPlayer(GetWorld()) : AVRPawn::GetPlayerByID(GetWorld(), PlayerID);
}

void UPasserSpawnerComponent::UpdateTickEnabled()
{
	SetComponentTickEnabled(bReachPending || bCatchPending || bDiscHeldInZone);
}

// native thunk 0x1453881e0, impl 0x1453eea90
void UPasserSpawnerComponent::BindLuauClasses(ULuauVM* LuauVM)
{
	// impl 0x1453eea90: _G.PasserSpawner, properties "caughtDisc" (+0x4A0) and "passingPlayer" (+0x4B0)
	if (lua_State* L = A2LuauClasses::StateOf(LuauVM))
	{
		LuauBinding::EnsureGlobalClassTable(L, "PasserSpawner");
	}
	A2LuauClasses::ObjectProperty("caughtDisc", &UPasserSpawnerComponent::CaughtDisc);
	A2LuauClasses::ObjectProperty("passingPlayer", &UPasserSpawnerComponent::PassingPlayer);
}

// native thunk 0x1453893f0, impl 0x14540ae80
void UPasserSpawnerComponent::OverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!SpawnedPasser)
	{
		return;
	}
	UBallComponent* Ball = OtherActor->FindComponentByClass<UBallComponent>();
	if (Ball)
	{
		Ball->inGoal = true;
	}
	ADiscEntity* Disc = Cast<ADiscEntity>(OtherActor);
	if (!Disc)
	{
		return;
	}
	if (AVRPawn* Player = ResolveDiscPlayer(Disc))
	{
		GeneralDisc = Disc;
		GeneralPlayer = Player;
		bDiscBeingHeld = Disc->IsBeingHeld(); // 0x145370be0[22284]
		if (bDiscBeingHeld || bCatchPending)
		{
			bDiscHeldInZone = true;
		}
		else
		{
			PassingPlayer = Player;
			CaughtDisc = Disc;
			bCatchPending = true;
		}
		UpdateTickEnabled();
	}
}

// native thunk 0x1453898b0, impl 0x14540b280
void UPasserSpawnerComponent::OverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!SpawnedPasser)
	{
		return;
	}
	if (UBallComponent* Ball = OtherActor->FindComponentByClass<UBallComponent>())
	{
		Ball->inGoal = false;
		PassingPlayer = nullptr;
		CaughtDisc = nullptr;
		bCatchPending = false;
		SetComponentTickEnabled(bReachPending || bDiscHeldInZone);
	}
}

// native thunk 0x145389b70, impl 0x14540e170
void UPasserSpawnerComponent::ReachBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool FromSweep, const FHitResult& SweepResult)
{
	if (!SpawnedPasser)
	{
		return;
	}
	UBallComponent* Ball = OtherActor->FindComponentByClass<UBallComponent>();
	if (Ball)
	{
		Ball->inGoal = true;
	}
	ADiscEntity* Disc = Cast<ADiscEntity>(OtherActor);
	if (!Disc)
	{
		return;
	}
	if (AVRPawn* Player = ResolveDiscPlayer(Disc))
	{
		GeneralDisc = Disc;
		GeneralPlayer = Player;
		bDiscBeingHeld = Disc->IsBeingHeld();
		if (bDiscBeingHeld)
		{
			bDiscHeldInZone = true;
		}
		else
		{
			bReachPending = true;
			bReachActive = true;
			PassingPlayer = Player;
			ReachDisc = Disc;
		}
		UpdateTickEnabled();
	}
}

// native thunk 0x145389dd0, impl 0x14540e300
void UPasserSpawnerComponent::ReachEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!SpawnedPasser)
	{
		return;
	}
	bReachPending = false;
	bReachActive = false;
	bDiscHeldInZone = false;
	SetComponentTickEnabled(bCatchPending);
}


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// 0x14541ece0
void UPasserSpawnerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	// a disc thrown into reach: the passer turns toward it, and while the reach is fresh steps forward
	if (bReachPending && SpawnedPasser != nullptr && PassingPlayer != nullptr && ReachDisc != nullptr && !bCatchPending)
	{
		const FRotator Target = (ReachDisc->GetActorLocation() - SpawnedPasser->GetActorLocation()).Rotation();
		SpawnedPasser->SetActorRotation(UKismetMathLibrary::RInterpTo(SpawnedPasser->GetActorRotation(), Target, DeltaTime, InterpSpeed));
		if (bReachActive)
		{
			const FVector PasserLocation = SpawnedPasser->GetActorLocation();
			const FVector Forward = SpawnedPasser->GetActorForwardVector();
			SpawnedPasser->SetActorLocation(UKismetMathLibrary::VInterpTo(PasserLocation, PasserLocation + Forward * 2.0, DeltaTime, 100.f));
			SetWorldLocation(UKismetMathLibrary::VInterpTo(SpawnedPasser->GetActorLocation(), GetComponentLocation() + Forward * 2.0, DeltaTime, 100.f));
		}
	}
	// a caught disc: the passer faces the thrower and the disc is pushed 3 units away from the thrower, then the pass is done
	if (bCatchPending && SpawnedPasser != nullptr && PassingPlayer != nullptr && CaughtDisc != nullptr && PassingPlayer->entity != nullptr)
	{
		const FVector PlayerLocation = PassingPlayer->entity->GetLatestData().root.position; // entity +0x928
		const FRotator Target = (PlayerLocation - SpawnedPasser->GetActorLocation()).Rotation();
		SpawnedPasser->SetActorRotation(UKismetMathLibrary::RInterpTo(SpawnedPasser->GetActorRotation(), Target, DeltaTime, InterpSpeed));
		const FVector DiscLocation = CaughtDisc->GetActorLocation();
		const FVector Away = (DiscLocation - PlayerLocation).GetSafeNormal();
		CaughtDisc->SetActorLocation(UKismetMathLibrary::VInterpTo(DiscLocation, DiscLocation + Away * 3.0, DeltaTime, 100.f));
		bReachActive = false;
		UpdateTickEnabled(); // 0x14539ef30[22284]
	}
	// a held disc in the zone: once released, the zone it is in decides catch or reach
	if (bDiscHeldInZone && GeneralDisc != nullptr && GeneralPlayer != nullptr && !GeneralDisc->IsBeingHeld() && bDiscBeingHeld) // 0x145370be0[22284]
	{
		bool bTaken = false;
		if (CatchCollider->IsOverlappingActor(GeneralDisc))
		{
			PassingPlayer = GeneralPlayer;
			CaughtDisc = GeneralDisc;
			bCatchPending = true;
			bTaken = true;
		}
		else if (ReachCollider->IsOverlappingActor(GeneralDisc))
		{
			PassingPlayer = GeneralPlayer;
			ReachDisc = GeneralDisc;
			bTaken = true;
		}
		if (bTaken)
		{
			bReachPending = true;
			bReachActive = true;
		}
		bDiscBeingHeld = GeneralDisc->IsBeingHeld();
		UpdateTickEnabled();
	}
}
#endif // CL 22284 reference (stubbed)
