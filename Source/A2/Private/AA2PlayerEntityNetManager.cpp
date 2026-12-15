#include "AA2PlayerEntityNetManager.h"
#include "Net/UnrealNetwork.h"
#include "Components/SceneComponent.h"

// ctor 0x1454a5960
AA2PlayerEntityNetManager::AA2PlayerEntityNetManager()
{
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root")); // +0x2A0
	SetRootComponent(Root);                // 0x143510cc0
	bReplicates = true;                    // +0x67 |= 8
	bAlwaysRelevant = true;                // +0x64 |= 8
	PrimaryActorTick.bCanEverTick = false; // +0x3A &= 0xFD
}

// CL 31419 BeginPlay override (bp1.c)
void AA2PlayerEntityNetManager::BeginPlay()
{
	Super::BeginPlay();
	SetActorTickEnabled(false); // vtable slot 144
}

void AA2PlayerEntityNetManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AA2PlayerEntityNetManager, ReplicatedGameModes);
	DOREPLIFETIME(AA2PlayerEntityNetManager, ReplicatedPlayers);
}

