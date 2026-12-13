// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 33 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=same).
// NOTE: complete (bin0 helper #2, 2026-12-05). All 13 UFUNCTIONs, NativeConstruct (0x145572590), NativeTick (0x145572930: Super-only thunk).
// NOTE: ctor is the UHT default (bShouldRepaint = false). Identified: 0x1432a3c70 = UInvalidationBox::InvalidateCache, 0x1432b92e0 =
// NOTE: UTextBlock::SetColorAndOpacity, 0x1432ecf30 = UUserWidget::Invalidate(EInvalidateWidgetReason), UTextBlock vtable +864 = SetText, +712 = SetVisibility.
// NOTE: Several setters call Panel->InvalidateCache() once unchecked and then again via the inlined InvalidateAndSetRepaint (kept as shipped).
#include "UScoreboardUI.h"
#include "Components/TextBlock.h"
#include "Components/InvalidationBox.h"
#include "Components/Image.h"

void UScoreboardUI::NativeConstruct()
{
	Super::NativeConstruct();
	bShouldRepaint = true;
}

void UScoreboardUI::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
}

// native thunk 0x145397960, impl 0x145571270
void UScoreboardUI::InvalidateAndSetRepaint(UInvalidationBox* InvalidationBox)
{
	if (InvalidationBox)
	{
		InvalidationBox->InvalidateCache();
		bShouldRepaint = true;
	}
}

// native thunk 0x145397c90, impl 0x14557cda0
void UScoreboardUI::RepaintScoreboard()
{
	Invalidate(EInvalidateWidgetReason::LayoutAndVolatility);
	bShouldRepaint = false;
}

// native thunk 0x145397e20, impl 0x14557fcc0
void UScoreboardUI::SetAwayColor(const FSlateColor& color)
{
	AwayPlayerCountText->SetColorAndOpacity(color);
	AwayTeamNameText->SetColorAndOpacity(color);
	AwayPanel->InvalidateCache();
	InvalidateAndSetRepaint(AwayPanel);
}

// native thunk 0x145397ec0, impl 0x1455800e0
void UScoreboardUI::SetAwayScore(const FText& score)
{
	AwayScore->SetText(score);
	AwayPanel->InvalidateCache();
	InvalidateAndSetRepaint(AwayPanel);
}

// native thunk 0x145397f70, impl 0x145580750
void UScoreboardUI::SetAwayTeamName(const FText& name)
{
	if (AwayTeamNameText)
	{
		AwayTeamNameText->SetText(name);
		InvalidateAndSetRepaint(AwayPanel);
	}
}

// native thunk 0x145398020, impl 0x145580990
void UScoreboardUI::SetAwayTeamSize(const FText& size)
{
	AwayPlayerCountText->SetText(size);
	TeamSizesPanel->InvalidateCache();
	InvalidateAndSetRepaint(TeamSizesPanel);
}

// native thunk 0x145398150, impl 0x145580cf0
void UScoreboardUI::SetCountdownText(const FText& time)
{
	CountdownText->SetText(time);
	InvalidateAndSetRepaint(CountdownInvalidationPanel);
}

// native thunk 0x145398200, impl 0x145580ee0
void UScoreboardUI::SetCountdownTextVisibility(bool bNewVisibility)
{
	CountdownText->SetVisibility(bNewVisibility ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Hidden);
	InvalidateAndSetRepaint(CountdownInvalidationPanel);
}

// native thunk 0x1453983b0, impl 0x145581aa0
void UScoreboardUI::SetGoalInfo(const FText& goalInfo)
{
	GoalInfoText->SetText(goalInfo);
	InvalidateAndSetRepaint(GoalInfoInvalidationPanel);
}

// native thunk 0x145398580, impl 0x145582020
void UScoreboardUI::SetHomeColor(const FSlateColor& color)
{
	HomePlayerCountText->SetColorAndOpacity(color);
	HomeTeamNameText->SetColorAndOpacity(color);
	HomePanel->InvalidateCache();
	InvalidateAndSetRepaint(HomePanel);
}

// native thunk 0x145398620, impl 0x145582440
void UScoreboardUI::SetHomeScore(const FText& score)
{
	HomeScore->SetText(score);
	HomePanel->InvalidateCache();
	InvalidateAndSetRepaint(HomePanel);
}

// native thunk 0x1453986d0, impl 0x145582a90
void UScoreboardUI::SetHomeTeamName(const FText& name)
{
	if (HomeTeamNameText)
	{
		HomeTeamNameText->SetText(name);
		InvalidateAndSetRepaint(HomePanel);
	}
}

// native thunk 0x145398780, impl 0x145582cd0
void UScoreboardUI::SetHomeTeamSize(const FText& size)
{
	HomePlayerCountText->SetText(size);
	TeamSizesPanel->InvalidateCache();
	InvalidateAndSetRepaint(TeamSizesPanel);
}
