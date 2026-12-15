#include "UA2TouchInteractableVolumeComponent.h"
#include "AVRPawn.h"

// 0x14555f310
UA2TouchInteractableVolumeComponent::UA2TouchInteractableVolumeComponent()
{
	PrimaryComponentTick.bCanEverTick = false;          // +0x42 &= ~6
	PrimaryComponentTick.bStartWithTickEnabled = false;
	SetGenerateOverlapEvents(true); // 0x143796f90
	SetCollisionProfileName(FName(TEXT("OverlapOnlyPawn")), true); // 0x143d7db60
	BoxExtent = FVector(250.0, 250.0, 250.0); // +0x550 (0x148685020 / 0x147cf1820)
}

// slot 118, shipping 0x145564960
void UA2TouchInteractableVolumeComponent::BeginPlay()
{
	Super::BeginPlay(); // UPrimitiveComponent::BeginPlay 0x143773980
	OnComponentBeginOverlap.AddUniqueDynamic(this, &UA2TouchInteractableVolumeComponent::OnPlayerCanInteractBeginOverlap); // 0x1453e7240
	OnComponentEndOverlap.AddUniqueDynamic(this, &UA2TouchInteractableVolumeComponent::OnPlayerCanInteractEndOverlap);     // 0x1453e72e0
}

// native thunk 0x1453534b0
// impl 0x145575290: a valid, locally controlled AVRPawn whose ROOT component (+0x1B0) overlapped.
void UA2TouchInteractableVolumeComponent::OnPlayerCanInteractBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (IsValid(Pawn) && Pawn->IsLocallyControlled() && OtherComp == Pawn->GetRootComponent()) // vtable +0x7D8
	{
		Pawn->SetWidgetInteractionActive(true); // 0x1455c69e0
		OnEnterVolume.Broadcast();              // +0x568
	}
}

// native thunk 0x145353710
// impl 0x145575320: the same test, then the widget interaction is released and OnLeaveVolume (+0x578) broadcast.
void UA2TouchInteractableVolumeComponent::OnPlayerCanInteractEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (IsValid(Pawn) && Pawn->IsLocallyControlled() && OtherComp == Pawn->GetRootComponent())
	{
		Pawn->SetWidgetInteractionActive(false); // 0x1455c69e0
		OnLeaveVolume.Broadcast();
	}
}

