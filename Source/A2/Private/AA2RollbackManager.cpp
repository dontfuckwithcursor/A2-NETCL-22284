#include "AA2RollbackManager.h"
#include "UOfflineBallSimSubsystem.h"
#include "Engine/World.h"

// ctor 0x1454e4840. Also writes the non-reflected byte +0x2A0 = 1 (use not traced; not modelled).
AA2RollbackManager::AA2RollbackManager()
{
	PrimaryActorTick.bCanEverTick = false; // +0x3A &= 0xFD
	bReplicates = true;                    // +0x67 |= 8
	bAlwaysRelevant = true;                // +0x64 |= 8
	bRollbackActive = false;               // +0x2A1
	bRunsLocalSimulation = false;          // +0x2A2
}

// CL 31419 BeginPlay override (bp1.c)
void AA2RollbackManager::BeginPlay()
{
	Super::BeginPlay();
	bRollbackActive = false; // +0x2A1
	OfflineBallSimSubsystem = GetWorld()->GetSubsystem<UOfflineBallSimSubsystem>(); // 0x1454615a0
	OfflineBallSimSubsystem->SetRollbackManager(this); // 0x145546740
	UWorld* World = GetWorld();
	bRunsLocalSimulation = World && (World->GetNetMode() == NM_Client || World->GetNetMode() == NM_Standalone); // +0x2A2
}


// CL 31419 0x1454ead60
void AA2RollbackManager::AddTimeOffset(double Offset)
{
	TimeAccumulator += Offset; // +0x2B0
	if (FMath::Abs(Offset) > 0.2)
	{
		const double Total = (double)Frame * 0.011112 + TimeAccumulator;
		Frame = (int32)(Total * 89.99280057595392 + Total * 89.99280057595392 - 0.5) >> 1; // +0x2B8
		TimeAccumulator = Total - (double)Frame * 0.011112;
		UE_LOG(LogTemp, Warning, TEXT("AddTimeOffset skipped command frames to catchup! IsServer: %i"), bRollbackActive); // record 0x148675df8 (+0x2A1)
	}
}
