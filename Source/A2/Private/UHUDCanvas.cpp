// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// NOTE: CL 31419: ctor 0x14537dbd0, NativeTick (slot 110) 0x14547de00, OnPlayerOutOfBounds/ReturnedToBounds 0x14547ec20/0x14547ec60, HUD text
//       helpers 0x145484fa0/0x145484770/0x145484930/0x145484030 (called by APlayerRenderer::UpdateLocalHUD 0x1454dccd0).
// NOTE: NativeConstruct (slot 108) only tail-jumps to UUserWidget::NativeConstruct.
#include "UHUDCanvas.h"
#include "Components/Image.h"
#include "Components/ProgressBar.h"
#include "Components/SizeBox.h"

// 0x145492540
void UHUDCanvas::SetThrusterWarning(bool bActive, float Duration)
{
	bThrusterWarningActive = bActive; // +0x3D4
	if (bActive)
	{
		ThrusterLockImage->SetVisibility(ESlateVisibility::SelfHitTestInvisible);   // +0x3B8, vtable +0x2C8
		ThrusterWarningSizeBox->SetVisibility(ESlateVisibility::SelfHitTestInvisible); // +0x3C8
		ThrusterWarningProgressBar->SetPercent(0.0f); // +0x3C0, 0x1432bbc20
		ThrusterWarningDuration = Duration; // +0x3D0
	}
	else
	{
		ThrusterLockImage->SetVisibility(ESlateVisibility::Collapsed);
		ThrusterWarningSizeBox->SetVisibility(ESlateVisibility::Collapsed);
	}
}
#include "Components/Border.h"
#include "Components/Image.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Engine/World.h"
#include "TimerManager.h"

// Boost meter fill colours (CL 22284 RedBoostColor/BlueBoostColor members; CL 31419 .data globals 0x1496f9550 / 0x1496f9540).
static FLinearColor RedBoostColor(1.0f, 0.0f, 0.1f, 1.0f);
static FLinearColor BlueBoostColor(0.0f, 0.487426996f, 1.0f, 1.0f);

// slot 108
void UHUDCanvas::NativeConstruct()
{
	Super::NativeConstruct();
}

// ctor 0x14537dbd0 (UUserWidget(const FObjectInitializer&) first)
UHUDCanvas::UHUDCanvas(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	IntermittentMessagePeriod = 30.f; // +0x318
	TowBotDestroyedColor = FLinearColor(1.0f, 0.0f, 0.0f, 1.0f); // +0x348 (0x147408c90)
	TowBotDestroyedText = FText::FromString(FString("HOLD A/X TO REQUEST RES-Q BOT")); // +0x358 (FString temp -> FText 0x141060380)
	TowBotDestroyedMouseAndKeyboardText = FText::FromString(FString("HOLD J TO REQUEST RES-Q BOT")); // +0x368
	TowBotGrabbedColor = FLinearColor(0.0f, 1.0f, 0.0f, 1.0f); // +0x378 (0x147408ca0)
	TowBotGrabbedText = FText::FromString(FString("HOLD ON TO RES-Q BOT")); // +0x388
	TowBotReleasedColor = FLinearColor(1.0f, 1.0f, 0.0f, 1.0f); // +0x398 (0x147408cc0)
	TowBotReleasedText = FText::FromString(FString("GRAB RES-Q BOT TO RECOVER")); // +0x3A8
}

// vtable slot 110, 0x14547de00
void UHUDCanvas::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime); // 0x1432f1430
	if (bThrusterWarningActive) // +0x3D4
	{
		ThrusterWarningProgressBar->SetPercent(ThrusterWarningProgressBar->GetPercent() + InDeltaTime / ThrusterWarningDuration); // +0x3C0, +0x3D0
	}
}

// native thunk 0x14537fc00, impl 0x14547ec20
void UHUDCanvas::OnPlayerOutOfBounds(AVRPawn* PlayerPawn)
{
	if (!bReturnMessageShown) // +0x338
	{
		ReturnBorder->SetVisibility(ESlateVisibility::HitTestInvisible); // +0x320, vtable +0x2C8
		bReturnMessageShown = true;
		ShowReturnMessage(); // 0x14547fc80
	}
}

// native thunk 0x14537fc90, impl 0x14547ec60
void UHUDCanvas::OnPlayerReturnedToBounds(AVRPawn* PlayerPawn)
{
	ReturnBorder->SetVisibility(ESlateVisibility::Collapsed);
	bReturnMessageShown = false;
}

// 0x145484fa0
void UHUDCanvas::SetSpeedText(const FText& Text)
{
	SpeedTextBlock->SetText(Text); // +0x300, vtable +0x360
}

// 0x145484770
void UHUDCanvas::SetPacketLossText(const FText& Text, bool bVisible, bool bWarning)
{
	PacketLossText->SetVisibility(bVisible ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Hidden); // +0x2F8, (b + 1) * 2
	PacketLossText->SetColorAndOpacity(FSlateColor(bWarning ? FLinearColor(1.0f, 0.0f, 0.0f, 1.0f) : FLinearColor(1.0f, 1.0f, 1.0f, 1.0f))); // 0x1432b92e0
	PacketLossText->SetText(Text);
}

// 0x145484930
void UHUDCanvas::SetNetDebugText(const FText& Text, bool bVisible)
{
	NetDebugText->SetVisibility(bVisible ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Hidden); // +0x2F0
	NetDebugText->SetText(Text);
}

// 0x145484030
void UHUDCanvas::UpdateBoostMeter(float BoostPercentage)
{
	BoostMeterBar->SetPercent(BoostPercentage); // +0x2E0, 0x1432bbc20
	if (BoostMeterBar->GetPercent() > 0.33000001f && BoostPercentage < 0.33000001f) // 0x1432a0cf0
	{
		BoostMeterBar->SetFillColorAndOpacity(RedBoostColor); // 0x1432b9c00
	}
	else if (BoostMeterBar->GetPercent() < 0.33000001f && BoostPercentage > 0.33000001f)
	{
		BoostMeterBar->SetFillColorAndOpacity(BlueBoostColor);
	}
}

// 0x145484740
void UHUDCanvas::SetMicMutedIconVisible(bool bMuted)
{
	MuteMicImage->SetVisibility(bMuted ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed); // vtable +0x2C8, no null check
}

// 0x14547fc80 (callers OnPlayerOutOfBounds and one more). Nothing unless the out-of-bounds flag (+0x338) is set.
void UHUDCanvas::ShowReturnMessage()
{
	if (!bReturnMessageShown)
	{
		return;
	}
	ReturnText->SetText(TowBotDestroyedText); // +0x340 vtable +0x360, FText +0x358
	ReturnText->SetColorAndOpacity(FSlateColor(TowBotDestroyedColor)); // 0x1432b92e0, +0x348 (ColorUseRule Specified)
	bReturnMessageShown = true;
	// GetWorld (vtable +0x188) -> GetTimerManager 0x144029540 -> InternalSetTimer 0x143fb9430 (looping, first delay 0)
	GetWorld()->GetTimerManager().SetTimer(ReturnMessageTimer, this, &UHUDCanvas::FlashReturnMessage, IntermittentMessagePeriod, true, 0.0f); // +0x310, +0x318
}

// 0x14547cb40
void UHUDCanvas::FlashReturnMessage()
{
	if (bReturnMessageShown)
	{
		PlayAnimation(ReturnFlashAndFade, 0.0f, 1, EUMGSequencePlayMode::Forward, 1.0f, false); // 0x1432f7f70, +0x328
	}
}

