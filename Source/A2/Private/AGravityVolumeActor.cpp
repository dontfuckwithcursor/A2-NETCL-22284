// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1455b9750): cited-game function CHANGED since CL 22284 (0x1454b83a0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1455b9bc0): cited-game function CHANGED since CL 22284 (0x1454b8b50); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: done: ctor (0x14559e3a0), BeginPlay (slot 114, 0x1455a6f30), OnOverlapBegin (0x1455b9750), OnOverlapEnd (0x1455b9bc0).
// NOTE: The modifier key is GetNameSafe(GetOuter()) + GetNameSafe(this). Pawns use AVRPawn::GravityComponent directly; props go
// NOTE: through UPropMovementComponent::GetGravityComponent 0x145478a50 (lazy cached lookup).
#include "AGravityVolumeActor.h"
#include "Components/BoxComponent.h"
#include "AVRPawn.h"
#include "UA2GravityComponent.h"
#include "UPropMovementComponent.h"

// ctor 0x14559e3a0
AGravityVolumeActor::AGravityVolumeActor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bIsAdditive = true;
	boxTrigger = nullptr;
	CollisionProfileName = FName(TEXT("OverlapOnlyPawnAndProp"));
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;
	gravity = 0.f;

	boxTrigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Box Trigger"));
	boxTrigger->SetMobility(EComponentMobility::Static);
	boxTrigger->SetCollisionProfileName(CollisionProfileName, true);
	SetRootComponent(boxTrigger);

	OnActorBeginOverlap.AddDynamic(this, &AGravityVolumeActor::OnOverlapBegin);
	OnActorEndOverlap.AddDynamic(this, &AGravityVolumeActor::OnOverlapEnd);
}

// slot 114, 0x1455a6f30
void AGravityVolumeActor::BeginPlay()
{
	Super::BeginPlay();
	if (boxTrigger->GetCollisionProfileName() != CollisionProfileName)
	{
		boxTrigger->SetCollisionProfileName(CollisionProfileName, true);
	}
}

// native thunk 0x14537f5d0, impl 0x1455b9750
void AGravityVolumeActor::OnOverlapBegin(AActor* OverlappedActor, AActor* OtherActor)
{
	if (OtherActor == this)
	{
		return;
	}

	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (IsValid(Pawn))
	{
		UA2GravityComponent* GravityComp = Pawn->GravityComponent;
		FA2Gravity Gravity;
		Gravity.GravityDir = GetActorUpVector();
		Gravity.GravityScale = gravity;
		Gravity.bAffectsOrientation = false;
		Gravity.bInitialized = false;
		Gravity.bIsAdditive = bIsAdditive;
		GravityComp->SetGravityModifier(*(GetNameSafe(GetOuter()) + GetName()), Gravity);
		return;
	}

	if (IsValid(OtherActor))
	{
		UPropMovementComponent* PropMovement = Cast<UPropMovementComponent>(OtherActor->FindComponentByClass(UPropMovementComponent::StaticClass()));
		if (PropMovement != nullptr)
		{
			if (UA2GravityComponent* GravityComp = PropMovement->GetGravityComponent() /* 0x145478a50 */)
			{
				FA2Gravity Gravity;
				Gravity.GravityDir = GetActorUpVector();
				Gravity.GravityScale = gravity;
				Gravity.bAffectsOrientation = false;
				Gravity.bInitialized = false;
				Gravity.bIsAdditive = bIsAdditive;
				GravityComp->SetGravityModifier(*(GetNameSafe(GetOuter()) + GetName()), Gravity);
			}
		}
	}
}

// native thunk 0x14537f9d0, impl 0x1455b9bc0
void AGravityVolumeActor::OnOverlapEnd(AActor* OverlappedActor, AActor* OtherActor)
{
	if (OtherActor == this || OtherActor == nullptr)
	{
		return;
	}

	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (IsValid(Pawn))
	{
		Pawn->GravityComponent->RemoveGravityModifier(*(GetNameSafe(GetOuter()) + GetNameSafe(this)));
		return;
	}

	if (IsValid(OtherActor))
	{
		UPropMovementComponent* PropMovement = Cast<UPropMovementComponent>(OtherActor->FindComponentByClass(UPropMovementComponent::StaticClass()));
		if (PropMovement != nullptr)
		{
			if (UA2GravityComponent* GravityComp = PropMovement->GetGravityComponent() /* 0x145478a50 */)
			{
				GravityComp->RemoveGravityModifier(*(GetNameSafe(GetOuter()) + GetNameSafe(this)));
			}
		}
	}
}
