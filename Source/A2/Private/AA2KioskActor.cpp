// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1454494f0): cited-game function CHANGED since CL 22284 (0x1453f0d70); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145449650): cited-game function CHANGED since CL 22284 (0x1453f0e10); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145504380); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done: ctor (0x14542a710), BeginPlay (0x145434520), OnPlayerCanInteractBeginOverlap (0x1454494f0),
// NOTE: OnPlayerCanInteractEndOverlap (0x145449650), game virtuals slot 227 OnPlayerStoppedInteracting (0x145441d10) and
// NOTE: slot 228 OnPlayerStartedInteracting (0x145453c30). The virtual names are guesses.
// NOTE: The pawn widget-interaction switch 0x145504380[22284] is AVRPawn::SetWidgetInteractionEnabled.
// NOTE: Findings: 0x1437e13f0 = USceneComponent::SetVisibility(bool, EVisibilityPropagation) (sets bVisible, push-model dirty,
// NOTE: vfunc +0x518 OnVisibilityChanged); 0x1437dd010 = USceneComponent::SetHiddenInGame (+0x520 OnHiddenInGameChanged).
#include "AA2KioskActor.h"
#include "Components/WidgetInteractionComponent.h"
#include "Components/SphereComponent.h"
#include "APlayerRenderer.h"
#include "UA2AnimationSubsystem.h"
#include "AVRPawn.h"
#include "Components/BoxComponent.h"
#include "Components/WidgetComponent.h"

// ctor 0x14542a710: default constructor.
AA2KioskActor::AA2KioskActor()
{
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;

	RootSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene"));
	RootSceneComponent->SetMobility(EComponentMobility::Static);
	RootComponent = RootSceneComponent;

	PlayerCanInteractBoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("PlayerCanInteractBox"));
	PlayerCanInteractBoxComponent->SetMobility(EComponentMobility::Static);
	PlayerCanInteractBoxComponent->SetupAttachment(RootComponent);
	PlayerCanInteractBoxComponent->SetGenerateOverlapEvents(false);
	PlayerCanInteractBoxComponent->SetCollisionProfileName(FName(TEXT("OverlapOnlyPawn")), true);

	WidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("Widget"));
	WidgetComponent->SetupAttachment(RootComponent);
	WidgetComponent->SetTickMode(ETickMode::Disabled);
	WidgetComponent->SetManuallyRedraw(true);
}
// slot 114, 0x145434520
void AA2KioskActor::BeginPlay()
{
	Super::BeginPlay();
	if (WidgetComponent)
	{
		WidgetComponent->SetVisibility(false);
	}
	PlayerCanInteractBoxComponent->OnComponentBeginOverlap.AddDynamic(this, &AA2KioskActor::OnPlayerCanInteractBeginOverlap);
	PlayerCanInteractBoxComponent->OnComponentEndOverlap.AddDynamic(this, &AA2KioskActor::OnPlayerCanInteractEndOverlap);
	PlayerCanInteractBoxComponent->SetGenerateOverlapEvents(true);
}
// slot 227, 0x145441d10
void AA2KioskActor::OnPlayerStoppedInteracting()
{
	WidgetComponent->SetVisibility(false);
	WidgetComponent->SetTickMode(ETickMode::Disabled);
	WidgetComponent->SetManuallyRedraw(true);
}
// slot 228, 0x145453c30
void AA2KioskActor::OnPlayerStartedInteracting()
{
	WidgetComponent->SetVisibility(true);
	WidgetComponent->SetTickMode(ETickMode::Automatic);
	WidgetComponent->SetManuallyRedraw(false);
}
// native thunk 0x145323730
// impl 0x1454494f0
void AA2KioskActor::OnPlayerCanInteractBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (!IsValid(Pawn) || !Pawn->IsLocallyControlled() || OtherComp != Pawn->GetRootComponent())
	{
		return;
	}
	if (bAffectsPawnWidgetInteraction)
	{
		Pawn->SetWidgetInteractionEnabled(true); // 0x145504380[22284]
	}
	OnPlayerStartedInteracting();
}

// native thunk 0x145323990
// impl 0x145449650
void AA2KioskActor::OnPlayerCanInteractEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (!IsValid(Pawn) || !Pawn->IsLocallyControlled() || OtherComp != Pawn->GetRootComponent())
	{
		return;
	}
	if (bAffectsPawnWidgetInteraction)
	{
		Pawn->SetWidgetInteractionEnabled(false); // 0x145504380[22284]
	}
	OnPlayerStoppedInteracting();
}

// native thunk 0x14349d700
// the thunk tail-calls vtable slot 228
void AA2KioskActor::ShowWidget()
{
	OnPlayerStartedInteracting();
}

