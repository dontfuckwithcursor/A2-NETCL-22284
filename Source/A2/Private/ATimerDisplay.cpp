#include "ATimerDisplay.h"
#include "UGameTimeComponent.h"
#include "UAxTextRenderComponent.h"
#include "Components/StaticMeshComponent.h"


// 0x14542e990
ATimerDisplay::ATimerDisplay()
{
	PrimaryActorTick.bCanEverTick = true; // +0x3A |= 2
	TimerDisplayMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TimerDisplayMesh")); // +0x2A0
	SetRootComponent(TimerDisplayMesh);
	gameTimeText = CreateDefaultSubobject<UAxTextRenderComponent>(TEXT("A2GameTimeText")); // +0x2A8
	countdownTimeText = CreateDefaultSubobject<UAxTextRenderComponent>(TEXT("A2CountdownTimeText")); // +0x2B0
	gameTimeText->SetupAttachment(TimerDisplayMesh);
	countdownTimeText->SetupAttachment(TimerDisplayMesh);
	gameTimeComponent = CreateDefaultSubobject<UGameTimeComponent>(TEXT("GameTimeComponent")); // +0x2B8
	gameTimeComponent->SetupAttachment(RootComponent);
}

// slot 158, 0x145458600: Super (GetWorld() evaluated and discarded); with both texts and the game time component: the game clock text
// is refreshed when the clock value changed (storedGameTime +0x2C0), and the countdown text shows the countdown seconds ("%02d") while
// a countdown runs, hidden otherwise.
void ATimerDisplay::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	GetWorld();
	if (gameTimeText == nullptr || gameTimeComponent == nullptr || countdownTimeText == nullptr) // +0x2A8, +0x2B8, +0x2B0
	{
		return;
	}
	const float ClockMs = (float)gameTimeComponent->GetGameClockMs(); // 0x1453fb200
	if (ClockMs != storedGameTime)
	{
		storedGameTime = ClockMs;
		gameTimeText->SetText(gameTimeComponent->GetGameTime()); // 0x14381d5f0
	}
	if (gameTimeComponent->IsCountdownRunning())
	{
		countdownTimeText->SetVisibility(true, false); // 0x1437e13f0
		const double Seconds = FMath::Fmod(gameTimeComponent->GetCountdownClockMs() * 0.001, 60.0); // 0x1453a1160[22284] inlined
		countdownTimeText->SetText(FText::FromString(FString::Printf(TEXT("%02d"), (int32)Seconds)));
	}
	else
	{
		countdownTimeText->SetVisibility(false, false);
	}
}
