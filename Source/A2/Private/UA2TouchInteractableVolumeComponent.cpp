#include "UA2TouchInteractableVolumeComponent.h"

// slot 118, shipping 0x145564960
void UA2TouchInteractableVolumeComponent::BeginPlay()
{
	Super::BeginPlay(); // UPrimitiveComponent::BeginPlay 0x143773980
	OnComponentBeginOverlap.AddUniqueDynamic(this, &UA2TouchInteractableVolumeComponent::OnPlayerCanInteractBeginOverlap); // 0x1453e7240
	OnComponentEndOverlap.AddUniqueDynamic(this, &UA2TouchInteractableVolumeComponent::OnPlayerCanInteractEndOverlap);     // 0x1453e72e0
}

// native thunk 0x1453534b0
void UA2TouchInteractableVolumeComponent::OnPlayerCanInteractBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145353710
void UA2TouchInteractableVolumeComponent::OnPlayerCanInteractEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	// TODO: reconstruct from IDA
}

