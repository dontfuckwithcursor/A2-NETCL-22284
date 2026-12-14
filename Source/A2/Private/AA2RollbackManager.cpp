#include "AA2RollbackManager.h"
#include "UOfflineBallSimSubsystem.h"
#include "Engine/World.h"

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

