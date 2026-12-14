#include "UA2RollbackProp.h"
#include "ABallSimManager.h"
#include "ADiscEntity.h"
#include "Kismet/GameplayStatics.h"

// slot 118, shipping 0x145525fc0
void UA2RollbackProp::BeginPlay()
{
	Super::BeginPlay(); // 0x1436f9ba0
	bUnknown1F8 = false; // +0x1F8
	Disc = Cast<ADiscEntity>(GetOwner()); // +0xB0
	BallSimManager = Cast<ABallSimManager>(UGameplayStatics::GetActorOfClass(GetWorld(), ABallSimManager::StaticClass())); // 0x143909e20, +0x1F0
}

