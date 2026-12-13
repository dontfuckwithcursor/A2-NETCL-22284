// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x14539c130): owned function CHANGED since CL 22284 (0x145342f90); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14539c1e0): owned function CHANGED since CL 22284 (0x145343040); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14539c290): owned function CHANGED since CL 22284 (0x1453430f0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14539c330): owned function CHANGED since CL 22284 (0x145343190); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14539c3e0): owned function CHANGED since CL 22284 (0x145343240); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14539c5a0): owned function CHANGED since CL 22284 (0x145343400); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14539c650): owned function CHANGED since CL 22284 (0x1453434b0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14539c800): owned function CHANGED since CL 22284 (0x1453435e0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14539c9d0): owned function CHANGED since CL 22284 (0x145343840); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14539cb60): owned function CHANGED since CL 22284 (0x1453439d0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14539cc00): owned function CHANGED since CL 22284 (0x145343a70); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14539ccb0): owned function CHANGED since CL 22284 (0x145343b20); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14539ce70): owned function CHANGED since CL 22284 (0x145343ce0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14539cf20): owned function CHANGED since CL 22284 (0x145343d90); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14539cfd0): owned function CHANGED since CL 22284 (0x145343e40); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14539d110): owned function CHANGED since CL 22284 (0x145344010); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14539d1c0): owned function CHANGED since CL 22284 (0x145344150); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c2640); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c2860); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c2b00); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c2d30); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c2fd0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c36a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c3940); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c3c60); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145581b30): cited-game function CHANGED since CL 22284 (0x1454c4da0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c5270); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c54a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c5740); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c5df0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c6090); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c6290); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c8660); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c9140); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: complete (bin0 helper #2, 2026-12-05). All 28 native UFUNCTIONs, NativeConstruct (0x1455725b0), NativeTick (0x145572930: Super-only thunk).
// NOTE: ctor is the UHT default (logo indices 0, everything else null). The per-text setters are UScoreboardChildWidget's methods inlined
// NOTE: into a loop over ChildWidgets (offsets checked against the child's members), then bShouldRepaint = true.
// NOTE: Get*TeamColors return FSlateColor() (magenta 1,0,1,1) when the BG image is null. Shipping asymmetry kept: SetHomeTeamImage and
// NOTE: SetHomeTeamImageByLogoIndex invalidate their own panel without the IsVisible() check that the Away versions do.
#include "UTackleballScoreboardWidget.h"
#include "UScoreboardChildWidget.h"
#include "AScoreboard.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/InvalidationBox.h"
#include "Components/WidgetSwitcher.h"
#include "Components/WidgetComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/Texture2D.h"

void UTackleballScoreboardWidget::NativeConstruct()
{
	Super::NativeConstruct();
	bShouldRepaint = true;
}
void UTackleballScoreboardWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
}
// native thunk 0x14539b4b0, impl 0x14556c720
FSlateColor UTackleballScoreboardWidget::GetAwayTeamColors() const
{
	if (AwayBG)
	{
		return FSlateColor(AwayBG->GetColorAndOpacity());
	}
	return FSlateColor();
}

// native thunk 0x14539b4f0, impl 0x14556dca0
FSlateColor UTackleballScoreboardWidget::GetHomeTeamColors() const
{
	if (HomeBG)
	{
		return FSlateColor(HomeBG->GetColorAndOpacity());
	}
	return FSlateColor();
}

// native thunk 0x14539b930, impl 0x1455712a0
void UTackleballScoreboardWidget::InvalidateAndSetRepaint(UInvalidationBox* InvalidationBox)
{
	if (InvalidationBox)
	{
		InvalidationBox->InvalidateCache();
		bShouldRepaint = true;
	}
}

// native thunk 0x14539b9c0, impl 0x1455712d0
bool UTackleballScoreboardWidget::IsCountdownTextVisible()
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child->IsVisible() && Child->CountdownText)
		{
			return Child->CountdownText->IsVisible();
		}
	}
	return false;
}

// native thunk 0x14539be20, impl 0x14557cdc0
void UTackleballScoreboardWidget::RepaintScoreboard()
{
	Invalidate(EInvalidateWidgetReason::LayoutAndVolatility);
	bShouldRepaint = false;
}

// native thunk 0x14539c130, impl 0x1454c2640[22284]
void UTackleballScoreboardWidget::SetActiveMessageText(const FText& Message)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetActiveMessageText(Message);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x14539c1e0, impl 0x1454c2860[22284]
void UTackleballScoreboardWidget::SetArenaNameText(const FText& ArenaName)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetArenaNameText(ArenaName);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x14539c290, impl 0x1454c2b00[22284]
void UTackleballScoreboardWidget::SetAwayColor(const FSlateColor& Color)
{
	if (AwayBG)
	{
		AwayBG->SetColorAndOpacity(Color.GetSpecifiedColor());
	}
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetAwayColor(Color);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x14539c330, impl 0x1454c2d30[22284]
void UTackleballScoreboardWidget::SetAwayRoundsWon(const FText& Rounds)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetAwayRoundCountText(Rounds);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x14539c3e0, impl 0x1454c2fd0[22284]
void UTackleballScoreboardWidget::SetAwayScore(const FText& score)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetAwayScore(score);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x14539c490, impl 0x145580310
void UTackleballScoreboardWidget::SetAwayTeamImage(UTexture2D* Texture)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		Child->SetAwayTeamImage(Texture);
	}
	CustomAwayTeamTexture = Texture;
	if (InvalidationPanel)
	{
		if (AwayTeamImage)
		{
			if (!StoredAwayResource)
			{
				StoredAwayResource = AwayTeamImage->GetBrush().GetResourceObject();
			}
			AwayTeamImage->SetBrushFromTexture(Texture, false);
		}
		if (IsVisible())
		{
			InvalidateAndSetRepaint(InvalidationPanel);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x14539c520, impl 0x145580520
void UTackleballScoreboardWidget::SetAwayTeamImageByLogoIndex(uint8 Index)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		Child->SetAwayTeamImageByLogoIndex(Index);
	}
	if (AwayTeamImage && InvalidationPanel)
	{
		if (!AwayTeamImage->GetDynamicMaterial())
		{
			AwayTeamImage->SetBrushResourceObject(StoredAwayResource);
		}
		UMaterialInstanceDynamic* LogoMaterial = AwayTeamImage->GetDynamicMaterial();
		LogoMaterial->SetScalarParameterValue(FName("LogoIndex"), (float)Index);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(InvalidationPanel);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x14539c5a0, impl 0x1454c36a0[22284]
void UTackleballScoreboardWidget::SetAwayTeamName(const FText& name)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetAwayTeamName(name);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x14539c650, impl 0x1454c3940[22284]
void UTackleballScoreboardWidget::SetAwayTeamSize(const FText& size)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetAwayTeamSize(size);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x14539c800, impl 0x1454c3c60[22284]
void UTackleballScoreboardWidget::SetCountdownText(const FText& time)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetCountdownText(time);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x14539c8b0, impl 0x145580f20
void UTackleballScoreboardWidget::SetCountdownTextVisibility(const bool bNewVisibility)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetCountdownTextVisibility(bNewVisibility);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x14539c9d0, impl 0x145581b30
void UTackleballScoreboardWidget::SetGoalInfo(const FText& goalInfo, int32 TeamWhoScored)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetGoalInfo(goalInfo, TeamWhoScored);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x14539cb60, impl 0x1454c5270[22284]
void UTackleballScoreboardWidget::SetHomeColor(const FSlateColor& Color)
{
	if (HomeBG)
	{
		HomeBG->SetColorAndOpacity(Color.GetSpecifiedColor());
	}
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetHomeColor(Color);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x14539cc00, impl 0x1454c54a0[22284]
void UTackleballScoreboardWidget::SetHomeRoundsWon(const FText& Rounds)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetHomeRoundCountText(Rounds);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x14539ccb0, impl 0x1454c5740[22284]
void UTackleballScoreboardWidget::SetHomeScore(const FText& score)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetHomeScore(score);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x14539cd60, impl 0x145582670
void UTackleballScoreboardWidget::SetHomeTeamImage(UTexture2D* Texture)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		Child->SetHomeTeamImage(Texture);
	}
	CustomHomeTeamTexture = Texture;
	if (InvalidationPanel)
	{
		if (HomeTeamImage)
		{
			if (!StoredHomeResource)
			{
				StoredHomeResource = HomeTeamImage->GetBrush().GetResourceObject();
			}
			HomeTeamImage->SetBrushFromTexture(Texture, false);
		}
		InvalidateAndSetRepaint(InvalidationPanel); // no IsVisible() check here in shipping (the Away version has one)
	}
	bShouldRepaint = true;
}

// native thunk 0x14539cdf0, impl 0x145582870
void UTackleballScoreboardWidget::SetHomeTeamImageByLogoIndex(uint8 Index)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		Child->SetHomeTeamImageByLogoIndex(Index);
	}
	if (HomeTeamImage && InvalidationPanel)
	{
		if (!HomeTeamImage->GetDynamicMaterial())
		{
			HomeTeamImage->SetBrushResourceObject(StoredHomeResource);
		}
		UMaterialInstanceDynamic* LogoMaterial = HomeTeamImage->GetDynamicMaterial();
		LogoMaterial->SetScalarParameterValue(FName("LogoIndex"), (float)Index);
		InvalidateAndSetRepaint(InvalidationPanel); // no IsVisible() check here in shipping (the Away version has one)
	}
	bShouldRepaint = true;
}

// native thunk 0x14539ce70, impl 0x1454c5df0[22284]
void UTackleballScoreboardWidget::SetHomeTeamName(const FText& name)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetHomeTeamName(name);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x14539cf20, impl 0x1454c6090[22284]
void UTackleballScoreboardWidget::SetHomeTeamSize(const FText& size)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetHomeTeamSize(size);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x14539cfd0, impl 0x1454c6290[22284]
void UTackleballScoreboardWidget::SetInactiveMessageText(const FText& InactiveMessage)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetInactiveMessageText(InactiveMessage);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x14539d080, impl 0x145583700
void UTackleballScoreboardWidget::SetManuallyRedraw(bool bManuallyRedraw)
{
	Scoreboard->WidgetComponent->SetManuallyRedraw(bManuallyRedraw);
	if (bManuallyRedraw)
	{
		Scoreboard->WidgetComponent->SetTickMode(ETickMode::Disabled);
		bShouldRepaint = true;
	}
	else
	{
		Scoreboard->WidgetComponent->SetTickMode(ETickMode::Automatic);
	}
}

// native thunk 0x14539d110, impl 0x1454c8660[22284]
void UTackleballScoreboardWidget::SetRoundType(const FText& name)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetRoundTypeText(name);
		}
	}
	bShouldRepaint = true;
}

// native thunk 0x14539d1c0, impl 0x1454c9140[22284]
void UTackleballScoreboardWidget::SetTotalRoundCount(const FText& name)
{
	for (UScoreboardChildWidget* Child : ChildWidgets)
	{
		if (Child)
		{
			Child->SetTotalRoundCountText(name);
		}
	}
	bShouldRepaint = true;
}

