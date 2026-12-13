// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x144a32730): cited-game function CHANGED since CL 22284 (0x145316850); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14544d1b0): cited-game function CHANGED since CL 22284 (0x1453f41d0); re-reconstruct from the 31419 binary
// NOTE: Complete: ctor (0x14542dc60, default ctor), all 4 UFUNCTIONs: Client_OnBallSpawned_Implementation (vtable slot 227,
// NOTE:   0x14543b1f0), DeactivateBall (0x14543c990), ResetBallToTee (0x14544d1b0, also inlined by AGolfHole),
// NOTE:   SetEnableArrowIndicator (inlined in thunk 0x14537b7a0). BeginPlay / PostInitializeComponents are Super jump thunks.
// NOTE: Findings: 0x143510cc0 = AActor::SetRootComponent; 0x1437e2330 = USceneComponent::SetupAttachment;
// NOTE:   0x143aabd40 = UWorld::SpawnActor(UClass*, const FVector*, const FRotator*, const FActorSpawnParameters&);
// NOTE:   0x144a32730 / 0x145369300 = ADiscEntity BlueprintImplementableEvent callers SetVisibilityOfDiscComponents / SetEnableHUDIndicator.
#include "AGolfTee.h"
#include "ADiscEntity.h"
#include "UPhysicalComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"

// shipping 0x14542dc60 (default ctor)
AGolfTee::AGolfTee()
{
	PrimaryActorTick.bCanEverTick = false;
	BallType = nullptr;

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	BallSpawnPoint = CreateDefaultSubobject<USceneComponent>(TEXT("Ball Spawn Point"));
	BallSpawnPoint->SetupAttachment(Root);

	physicalComponent = CreateDefaultSubobject<UPhysicalComponent>(TEXT("Physical"));
	physicalComponent->SetupAttachment(Root);
}

// vtable slot 227, shipping 0x14543b1f0
void AGolfTee::Client_OnBallSpawned_Implementation(ADiscEntity* NewBall)
{
	if (Ball)
	{
		Ball->Destroy();
	}
	Ball = NewBall;
	if (NewBall)
	{
		NewBall->SetEnableHUDIndicator(true);
	}
}

// native thunk 0x14537a240, impl 0x14543c990
void AGolfTee::DeactivateBall()
{
	if (Ball)
	{
		Ball->Destroy();
		OnTeeDeactivated.Broadcast(this);
	}
}

// native thunk 0x14537b660, impl 0x14544d1b0
void AGolfTee::ResetBallToTee()
{
	if (Ball)
	{
		Ball->Destroy();
		OnTeeDeactivated.Broadcast(this);
	}

	const FVector SpawnLocation = BallSpawnPoint->GetComponentLocation();
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	Ball = GetWorld()->SpawnActor<ADiscEntity>(BallType, SpawnLocation, FRotator::ZeroRotator, SpawnParams);
	if (Ball)
	{
		Ball->SpawnerIndex = 0;
		Ball->SetVelocity(FVector::ZeroVector);
		Ball->SetVisibilityOfDiscComponents(false);
		Ball->SetEnableHUDIndicator(true);
		OnTeeActivated.Broadcast(this);
	}
}

// native thunk 0x14537b7a0 (body inlined)
void AGolfTee::SetEnableArrowIndicator(bool Active)
{
	OnSetArrowVisible.Broadcast(Active);
}
