#include "AStationEventBoard.h"
#include "AStationDashboardManager.h"
#include "UEventBoardWidget.h"
#include "Components/TextBlock.h"
#include "AVRPawn.h"
#include "Components/BoxComponent.h"
#include "Components/WidgetComponent.h"
#include "Kismet/GameplayStatics.h"

// LogStationDashboardManager: shared shipping category 0x149d7c208 (declared in AStationDashboardManager.h).

// 0x145440b50
static AStationDashboardManager* FindStationDashboardManager(UWorld* World)
{
	return Cast<AStationDashboardManager>(UGameplayStatics::GetActorOfClass(World, AStationDashboardManager::StaticClass())); // 0x143909e20
}

// 0x14542df50
AStationEventBoard::AStationEventBoard()
{
	RootSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene"));
	RootComponent = RootSceneComponent;
	WidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("WidgetComponent"));
	WidgetComponent->SetupAttachment(RootComponent); // 0x1437e2330
	ProximityBoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("ProximityBoxComponent"));
	ProximityBoxComponent->SetupAttachment(RootComponent);
	PrimaryActorTick.bCanEverTick = false;          // +0x3A &= 0xF9
	PrimaryActorTick.bStartWithTickEnabled = false;
	bReplicates = true;                             // +0x67 |= 8
}

// slot 114, 0x145436a30
void AStationEventBoard::BeginPlay()
{
	Super::BeginPlay(); // 0x1434e8890
	ProximityBoxComponent->OnComponentBeginOverlap.AddDynamic(this, &AStationEventBoard::ProximityBoxOverlapped);
	GetWorld();
	if (WidgetComponent != nullptr)
	{
		EventBoardWidget = Cast<UEventBoardWidget>(WidgetComponent->GetUserWidgetObject()); // 0x1432a16b0
		if (UWorld* World = GetWorld())
		{
			DashboardManager = FindStationDashboardManager(World);
			if (DashboardManager != nullptr)
			{
				DashboardManager->OnStationEventsUpdated.AddUObject(this, &AStationEventBoard::OnStationEventsReceived); // 0x141e89a30
			}
			else
			{
				UE_LOG(LogStationDashboardManager, Error, TEXT("DashboardManager was not found")); // StationEventBoard.cpp:54
			}
		}
	}
}

// slot 115, 0x14543da10
void AStationEventBoard::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (DashboardManager != nullptr)
	{
		DashboardManager->OnStationEventsUpdated.RemoveAll(this); // 0x141101160
	}
	Super::EndPlay(EndPlayReason); // 0x1434f09d0
}

// native thunk 0x14539ba90
void AStationEventBoard::OnStationEventsReceived()
{

	// impl 0x14544a000
	UE_LOG(LogStationDashboardManager, Display, TEXT("StationEventBoard::OnStationEventsReceived")); // StationEventBoard.cpp:67
	if (DashboardManager == nullptr)
	{
		DashboardManager = FindStationDashboardManager(GetWorld());
	}
	if (IsValid(DashboardManager))
	{
		StationEvents = DashboardManager->GetStationEvents(); // 0x1454c07a0
	}
	if (WidgetComponent != nullptr && EventBoardWidget != nullptr)
	{
		EventBoardWidget->SetEvents(StationEvents); // 0x145581180
		WidgetComponent->RequestRedraw();          // vtable +0xAB0
	}
}

// native thunk 0x14539bab0
void AStationEventBoard::ProximityBoxOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{

	// impl 0x14544b7b0
	if (OtherActor != nullptr && OtherActor->IsA(AVRPawn::StaticClass()) && static_cast<AVRPawn*>(OtherActor)->IsLocallyControlled()
		&& WidgetComponent != nullptr && EventBoardWidget != nullptr)
	{
		EventBoardWidget->SetEvents(StationEvents);
		WidgetComponent->RequestRedraw();
	}
}

// native thunk 0x14539d9b0
void AStationEventBoard::TestFunction() const
{

	// impl 0x1454568a0
	UWorld* World = GetWorld();
	EventBoardWidget->Event0_Title->SetText(FText::FromString(FString::SanitizeFloat((float)World->TimeSeconds))); // World +0x6C0
	WidgetComponent->RequestRedraw();
	UE_LOG(LogTemp, Error, TEXT("AStationEventBoard::TestFunction")); // StationEventBoard.cpp:106
}

