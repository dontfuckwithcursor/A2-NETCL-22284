#include "AA2SpawnCheckpointActor.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"
#include "AA2GameModeBase.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"
#include "Engine/World.h"
#include "AkGameplayStatics.h"
#include "Components/StaticMeshComponent.h"
#include "Components/CapsuleComponent.h"
#include "Engine/CollisionProfile.h"

// ctor 0x14542bbb0
AA2SpawnCheckpointActor::AA2SpawnCheckpointActor()
{
	PrimaryActorTick.bCanEverTick = false;          // +0x3A &= 0xF9
	PrimaryActorTick.bStartWithTickEnabled = false;
	PodMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PodMesh")); // +0x2C8
	PodMeshComponent->SetMobility(EComponentMobility::Static);  // vtable +0x5A8
	RootComponent = PodMeshComponent;                           // +0x1B0
	PodMeshComponent->SetGenerateOverlapEvents(false);          // 0x143796f90
	DoorMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorMesh")); // +0x2C0
	DoorMeshComponent->SetMobility(EComponentMobility::Static);
	DoorMeshComponent->SetupAttachment(PodMeshComponent);       // 0x1437e2330
	DoorMeshComponent->SetGenerateOverlapEvents(false);
	SpawnTransformCapsuleComponent = CreateDefaultSubobject<UCapsuleComponent>(TEXT("SpawnTransformCapsule")); // +0x2D0
	SpawnTransformCapsuleComponent->SetMobility(EComponentMobility::Static);
	SpawnTransformCapsuleComponent->SetupAttachment(RootComponent);
	SpawnTransformCapsuleComponent->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName, true); // vtable +0x738, 0x149b1ac70
	SpawnTransformCapsuleComponent->SetGenerateOverlapEvents(false);
	bReplicates = true;                             // +0x67 |= 8
}

void AA2SpawnCheckpointActor::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AA2SpawnCheckpointActor, bUnlocked);
}

// native thunk 0x14533c3c0
void AA2SpawnCheckpointActor::LockFromServer()
{

	// impl 0x145445da0
	if (GetLocalRole() != ROLE_Authority)
	{
		return;
	}
	AA2GameModeBase* GameMode = Cast<AA2GameModeBase>(GetWorld()->GetAuthGameMode());
	if (GameMode == nullptr)
	{
		return;
	}
	if (GameMode->ActiveSpawnCheckpoint == this)
	{
		GameMode->ActiveSpawnCheckpoint = nullptr;
	}
	bUnlocked = false;
	MARK_PROPERTY_DIRTY_FROM_NAME(AA2SpawnCheckpointActor, bUnlocked, this);
	if (GetNetMode() == NM_Standalone || GetNetMode() == NM_ListenServer)
	{
		OnRep_Unlocked();
	}
}

// native thunk 0x14533c930
void AA2SpawnCheckpointActor::OnRep_Unlocked()
{

	// impl 0x145449e90: the door hides and stops colliding when unlocked
	const FVector DoorLocation = DoorMeshComponent->GetComponentLocation(); // +0x2C0
	if (bUnlocked)
	{
		UAkGameplayStatics::PostEventAtLocation(UnlockSound, DoorLocation, FRotator::ZeroRotator, this); // +0x2B8, 0x1452a8360
		DoorMeshComponent->SetHiddenInGame(true); // 0x1437dd010
		DoorMeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision); // vtable +0x730
	}
	else
	{
		UAkGameplayStatics::PostEventAtLocation(LockSound, DoorLocation, FRotator::ZeroRotator, this); // +0x2A8
		DoorMeshComponent->SetHiddenInGame(false);
		DoorMeshComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	}
}

// native thunk 0x14533cd20
void AA2SpawnCheckpointActor::UnlockFromClient(AVRPawn* Pawn)
{

	// impl 0x14545b020: the owning connection forwards the unlock to the server (argument 0)
	if (bUnlocked)
	{
		return;
	}
	if (AVRPlayerController* Controller = Cast<AVRPlayerController>(Pawn->Controller)) // +0x2D8
	{
		Controller->Server_OwningConnectionInteraction(this, 0); // 0x1455d5850 -> RPC 0x1453cd4b0
	}
}

// native thunk 0x14533cdb0
void AA2SpawnCheckpointActor::UnlockFromClientTest()
{

	// impl 0x14545b080: UnlockFromClient with the world's local pawn (0x1455b2170, not null-checked)
	AVRPawn* Pawn = AVRPawn::GetLocalPlayer(GetWorld());
	if (bUnlocked)
	{
		return;
	}
	if (AVRPlayerController* Controller = Cast<AVRPlayerController>(Pawn->Controller))
	{
		Controller->Server_OwningConnectionInteraction(this, 0);
	}
}

// native thunk 0x14533cdd0
void AA2SpawnCheckpointActor::UnlockFromServer()
{

	// impl 0x14545b0f0
	if (GetLocalRole() != ROLE_Authority) // +0x160
	{
		return;
	}
	AA2GameModeBase* GameMode = Cast<AA2GameModeBase>(GetWorld()->GetAuthGameMode()); // World +0x158
	if (GameMode == nullptr)
	{
		return;
	}
	GameMode->ActiveSpawnCheckpoint = this; // +0x450
	bUnlocked = true; // +0x2B0
	MARK_PROPERTY_DIRTY_FROM_NAME(AA2SpawnCheckpointActor, bUnlocked, this); // rep index 10
	if (GetNetMode() == NM_Standalone || GetNetMode() == NM_ListenServer) // 0x1434fdb90
	{
		OnRep_Unlocked();
	}
}

