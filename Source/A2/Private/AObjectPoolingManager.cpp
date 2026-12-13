// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145368b90); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14536b1f0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454163c0): cited-game function CHANGED since CL 22284 (0x145379060); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145379f70); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14546d120): owned function CHANGED since CL 22284 (0x1453de3f0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145480a30): cited-game function CHANGED since CL 22284 (0x1453f25a0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145482e30): cited-game function CHANGED since CL 22284 (0x1453f3f40); re-reconstruct from the 31419 binary
// NOTE: Done: ctor (0x1454658a0), BeginPlay (0x14546d120), PutTrainingBallBackInPool (0x145480a30),
// NOTE: RequestTrainingBallAtLocation (0x145482e30). Original source: A2/Private/Game/Subsystems/ObjectPoolingManager.cpp.
// NOTE: Findings: 0x1434f65c0 = AActor::GetActorScale3D; ADiscEntity helpers 0x1454163c0 SetIsPooled, 0x145379f70[22284] StopBallSound,
// NOTE: 0x145368b90[22284] EnterAllOneillGravityVolumes, 0x14536b1f0[22284] DisableSimulation. Uncertain: BeginPlay ORs 0x40 into a byte of
// NOTE: FActorSpawnParameters, read here as ObjectFlags |= RF_Transient.
#include "AObjectPoolingManager.h"
#include "ADiscEntity.h"
#include "Components/BoxComponent.h"
#include "Engine/World.h"

AObjectPoolingManager::AObjectPoolingManager()
{
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;
	bReplicates = true;
	TrainingBallsToPool = 50;
	OverlapBox = CreateDefaultSubobject<UBoxComponent>(TEXT("OverlapBox"));
	SetRootComponent(OverlapBox);
}

void AObjectPoolingManager::BeginPlay()
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
	Super::BeginPlay();
}

// native thunk 0x145385120
// impl 0x145480a30
void AObjectPoolingManager::PutTrainingBallBackInPool(ADiscEntity* TrainingBall)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}

// native thunk 0x1453852e0
// impl 0x145482e30
ADiscEntity* AObjectPoolingManager::RequestTrainingBallAtLocation(const FVector& Location, const FRotator& Rotation)
{
	UWorld* World = GetWorld();
	if (World && World->GetNetMode() == NM_Client)
	{
		UE_LOG(LogTemp, Error, TEXT("Can't call AObjectPoolingManager::RequestTrainingBallAtLocation without World Authority!"));
		return nullptr;
	}
	if (PooledTrainingBalls.Num() <= 0)
	{
		UE_LOG(LogTemp, Error, TEXT("Requested training ball but all balls were in use."));
		return nullptr;
	}
	ADiscEntity* Ball = PooledTrainingBalls[0];
	PooledTrainingBalls.RemoveAtSwap(0);
	ActiveTrainingBalls.Add(Ball);
	Ball->SetOwnerServer();
	Ball->DisableSimulation();
	const float Now = GetWorld()->TimeSeconds;
	LastRequestTime = Now;
	Ball->TimeLastUsedByPoolingManager = Now;
	Ball->SetActorLocationAndRotation(Location, Rotation, false, nullptr, ETeleportType::ResetPhysics);
	Ball->UnFreeze(true);
	Ball->EnterAllOneillGravityVolumes();
	Ball->SetActorTickEnabled(true);
	Ball->SetIsPooled(false);
	return Ball;
}


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
void AObjectPoolingManager::BeginPlay()
{
	Super::BeginPlay();
	UWorld* World = GetWorld();
	if (World && World->GetNetMode() == NM_Client)
	{
		return;
	}
	const FVector SpawnLocation = GetActorLocation();
	FActorSpawnParameters SpawnParams;
	SpawnParams.ObjectFlags |= RF_Transient;
	SpawnParams.Owner = this;
	for (int32 Index = 0; Index < TrainingBallsToPool; ++Index)
	{
		UClass* BallClass = TrainingBallClass && TrainingBallClass->IsChildOf(ADiscEntity::StaticClass()) ? TrainingBallClass.Get() : nullptr;
		ADiscEntity* Ball = GetWorld()->SpawnActor<ADiscEntity>(BallClass, SpawnLocation, FRotator::ZeroRotator, SpawnParams);
		if (Ball)
		{
			TrainingBallScale = Ball->GetActorScale3D();
			Ball->Freeze(true);
			Ball->SetIsPooled(true);
			PooledTrainingBalls.Add(Ball);
		}
	}
}
// native thunk 0x145385120
// impl 0x145480a30
void AObjectPoolingManager::PutTrainingBallBackInPool(ADiscEntity* TrainingBall)
{
	UWorld* World = GetWorld();
	if (World && World->GetNetMode() == NM_Client)
	{
		UE_LOG(LogTemp, Error, TEXT("Can't call AObjectPoolingManager::PutTrainingBallBackInPool without World Authority!"));
		return;
	}
	if (!TrainingBall || !TrainingBall->IsValidLowLevel())
	{
		UE_LOG(LogTemp, Error, TEXT("Calling AObjectPoolingManager::PutTrainingBallBackInPool with a nullptr! returning..."));
		return;
	}
	if (!ActiveTrainingBalls.Contains(TrainingBall))
	{
		return;
	}
	TrainingBall->SetOwnerServer();
	TrainingBall->SetActorLocationAndRotation(GetActorLocation(), FRotator::ZeroRotator, false, nullptr, ETeleportType::ResetPhysics);
	TrainingBall->Freeze(true);
	TrainingBall->DisableSimulation();
	TrainingBall->StopBallSound();
	TrainingBall->EnterAllOneillGravityVolumes();
	TrainingBall->ModuleSlot = nullptr;
	TrainingBall->SetIsPooled(true);
	ActiveTrainingBalls.RemoveSwap(TrainingBall);
	PooledTrainingBalls.Add(TrainingBall);
}
#endif // CL 22284 reference (stubbed)
