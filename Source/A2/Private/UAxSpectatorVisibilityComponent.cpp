#include "UAxSpectatorVisibilityComponent.h"

// slot 118, shipping 0x145526120
void UAxSpectatorVisibilityComponent::BeginPlay()
{
	Super::BeginPlay(); // 0x1436f9ba0
	if (AActor* Owner = GetOwner()) // +0x98
	{
		Owner->SetActorHiddenInGame(true); // vtable +0x360
	}
}

