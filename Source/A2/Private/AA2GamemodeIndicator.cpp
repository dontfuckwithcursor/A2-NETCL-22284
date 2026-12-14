#include "AA2GamemodeIndicator.h"
#include "AGamemodesTracker.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "UA2GamemodeOptimizerComponent.h"
#include "UAxTextRenderComponent.h"

// 0x1453df8f0
AA2GamemodeIndicator::AA2GamemodeIndicator()
{
	PrimaryActorTick.bCanEverTick = true; // +0x3A |= 2
	BoardUpdateRate = 5.f;
	OptimizerComponent = CreateDefaultSubobject<UA2GamemodeOptimizerComponent>(TEXT("A2GamemodeOptimizer"));
	GamemodeDisplayText = CreateDefaultSubobject<UAxTextRenderComponent>(TEXT("GamemodeDisplayText"));
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Gamemode Display Root"));
	GamemodeDisplayText->SetupAttachment(RootComponent);
	RootComponent->Mobility = EComponentMobility::Static; // +0x197
	GamemodeDisplayText->Mobility = EComponentMobility::Static;
}

// slot 114, 0x1453e9eb0
void AA2GamemodeIndicator::BeginPlay()
{
	Super::BeginPlay(); // 0x1434e8890
	if (GamemodeDisplayText != nullptr)
	{
		GamemodeDisplayText->SetText(FText::FromString(FString(""))); // 0x141060380, 0x14381d5f0
	}
	FindGamemodesTracker();
	if (UWorld* World = GetWorld())
	{
		UpdateBoard();
		World->GetTimerManager().SetTimer(UpdateBoardTimerHandle, FTimerDelegate::CreateUObject(this, &AA2GamemodeIndicator::UpdateBoard), BoardUpdateRate, true, -1.f); // 0x143fb9430
	}
	SetActorTickEnabled(true); // vtable +0x480
}

// slot 157, 0x14541ba40
void AA2GamemodeIndicator::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds); // 0x143511db0
	if (GetWorldTimerManager().IsTimerActive(UpdateBoardTimerHandle)) // 0x143fada60, Status != Paused
	{
		SetActorTickEnabled(false);
	}
}

// 0x1453f9050
void AA2GamemodeIndicator::FindGamemodesTracker()
{
	TArray<AActor*> Trackers;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AGamemodesTracker::StaticClass(), Trackers); // 0x143909fa0
	for (AActor* Actor : Trackers)
	{
		if (AGamemodesTracker* Tracker = Cast<AGamemodesTracker>(Actor))
		{
			GamemodesTracker = Tracker; // +0x2C0
		}
	}
}

// native thunk 0x14531acb0
void AA2GamemodeIndicator::UpdateBoard()
{

	// impl 0x145420880
	if (GamemodeDisplayText == nullptr || GamemodeDisplayText->bCulledByTextRenderer) // +0x57A
	{
		return;
	}
	if (GamemodesTracker == nullptr)
	{
		FindGamemodesTracker();
		return;
	}
	if (ArenasToDisplay.Num() <= 0)
	{
		UE_LOG(LogTemp, Display, TEXT("A2Gamemode: Board has no slotID entries")); // :56
		return;
	}
	const TArray<FGamemodeInfo> Infos = AGamemodesTracker::GlobalGetGamemodesInfo();
	FString BoardText("");
	for (const FGamemodeInfo Info : Infos)
	{
		if (!ArenasToDisplay.Contains(Info.slotID))
		{
			continue;
		}
		FString DisplayName = Info.VisibleName;
		FString SlotName = Info.slotID;
		const FString Name = DisplayName.Len() <= 0 ? FString::Printf(TEXT("[%s]"), *SlotName) : MoveTemp(DisplayName);
		BoardText += FString::Printf(TEXT("%s: %d / %d \n"), *Name, Info.currentPlayers, Info.maxPlayers);
	}
	GamemodeDisplayText->SetText(FText::FromString(BoardText)); // 0x141060460
}

