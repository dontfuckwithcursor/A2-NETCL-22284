#include "AA2SharedKioskActor.h"
#include "A2Log.h"
#include "AVRPawn.h"
#include "Blueprint/UserWidget.h"
#include "Components/BoxComponent.h"
#include "UAxWidgetCoreComponent.h"
#include "UAxWidgetManagerSubsystem.h"

// 0x14542b1d0
AA2SharedKioskActor::AA2SharedKioskActor()
{
	PrimaryActorTick.bCanEverTick = false; // +0x3A &= 0xF9
	PrimaryActorTick.bStartWithTickEnabled = false;
	bAffectsPawnWidgetInteraction = true;
	WidgetDrawSize = FVector2D(200.0, 200.0);
	WidgetCullDistance = 3000.f;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene"));
	RootComponent->SetMobility(EComponentMobility::Static); // vtable +0x5A8
	WidgetTargetComponent = CreateDefaultSubobject<USceneComponent>(TEXT("WidgetTarget"));
	WidgetTargetComponent->SetupAttachment(RootComponent);
	PlayerCanInteractBoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("PlayerCanInteractBox"));
	PlayerCanInteractBoxComponent->SetMobility(EComponentMobility::Static);
	PlayerCanInteractBoxComponent->SetupAttachment(RootComponent);
	PlayerCanInteractBoxComponent->SetGenerateOverlapEvents(false); // 0x143796f90
	PlayerCanInteractBoxComponent->SetCollisionProfileName(TEXT("OverlapOnlyPawn"), true); // vtable +0x738
}

// slot 227, 0x145452b90
void AA2SharedKioskActor::SetWidgetShown(bool bShown)
{
	if (!IsValid(WidgetCoreComponent))
	{
		return;
	}
	if (bShown)
	{
		WidgetCoreComponent->RequestWidgetAtTransform(WidgetTargetComponent->GetComponentTransform()); // tail jmp 0x14557d4d0
		return;
	}
	WidgetCoreComponent->ReturnWidget(); // tail jmp 0x14557dfa0
}

// slot 114, 0x145434900
void AA2SharedKioskActor::BeginPlay()
{
	Super::BeginPlay(); // 0x1434e8890
	GetWorld();
	UAxWidgetManagerSubsystem* WidgetManager = GetWorld()->GetSubsystem<UAxWidgetManagerSubsystem>();
	if (WidgetManager == nullptr)
	{
		return;
	}
	if (WidgetClass.Get() == nullptr || WidgetClass == nullptr)
	{
		UE_LOG(LogA2, Warning, TEXT("%s(%s): %s"), *FString("AA2SharedKioskActor::BeginPlay"), *FString::FromInt(58),
			*FString::Printf(TEXT("%s: No widget class specified; widget will not appear."), *GetNameSafe(this))); // :58
		return;
	}
	WidgetCoreComponent = WidgetManager->SpawnAxWidget(WidgetClass);
	if (WidgetCoreComponent == nullptr)
	{
		return;
	}
	WidgetCoreComponent->SetCullDistance(WidgetCullDistance); // 0x143796410
	WidgetCoreComponent->SetDrawSize(WidgetDrawSize);         // 0x1432b99f0
	WidgetCoreComponent->SetMaterial(0, WidgetMaterial);      // vtable +0x668
	PlayerCanInteractBoxComponent->OnComponentBeginOverlap.AddDynamic(this, &AA2SharedKioskActor::OnPlayerCanInteractBeginOverlap); // 0x1453e7240
	PlayerCanInteractBoxComponent->OnComponentEndOverlap.AddDynamic(this, &AA2SharedKioskActor::OnPlayerCanInteractEndOverlap);     // 0x1453e72e0
	PlayerCanInteractBoxComponent->SetGenerateOverlapEvents(true);
}

// native thunk 0x14533c570
void AA2SharedKioskActor::OnPlayerCanInteractBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{

	// impl 0x1454495a0
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (!IsValid(Pawn) || !Pawn->IsLocallyControlled() || OtherComp != Pawn->GetRootComponent()) // vtable +0x7D8, +0x1B0
	{
		return;
	}
	SetWidgetShown(true); // vtable +0x718
	if (bAffectsPawnWidgetInteraction)
	{
		Pawn->SetWidgetInteractionActive(true); // 0x1455c69e0
	}
	OnApproach.Broadcast(); // 0x14322ca20
}

// native thunk 0x14533c7d0
void AA2SharedKioskActor::OnPlayerCanInteractEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{

	// impl 0x145449700
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (!IsValid(Pawn) || !Pawn->IsLocallyControlled() || OtherComp != Pawn->GetRootComponent())
	{
		return;
	}
	SetWidgetShown(false);
	if (bAffectsPawnWidgetInteraction)
	{
		Pawn->SetWidgetInteractionActive(false);
	}
	OnLeave.Broadcast();
}

