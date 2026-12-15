#include "UA2RollbackProp.h"
#include "ABallSimManager.h"
#include "ADiscEntity.h"
#include "Kismet/GameplayStatics.h"

// ctor 0x14551fac0. Also writes two non-reflected doubles +0x1E0 / +0x1E8 = 0.01 (between PastStates and BallSimManager; use not
// traced, not modelled).
UA2RollbackProp::UA2RollbackProp()
{
	State.CommandFrame = -1;                                          // +0xB8
	State.Rotation.CompressedValue = ABallSimManager::CompressQuat(FQuat::Identity); // +0xD8, 0x145327f80(0x1495cc4e0)
	PrimaryComponentTick.bCanEverTick = false;                        // +0x42 &= 0xFD
}

// slot 118, shipping 0x145525fc0
void UA2RollbackProp::BeginPlay()
{
	Super::BeginPlay(); // 0x1436f9ba0
	bUnknown1F8 = false; // +0x1F8
	Disc = Cast<ADiscEntity>(GetOwner()); // +0xB0
	BallSimManager = Cast<ABallSimManager>(UGameplayStatics::GetActorOfClass(GetWorld(), ABallSimManager::StaticClass())); // 0x143909e20, +0x1F0
}

