// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1453930c0): owned function CHANGED since CL 22284 (0x14533e4e0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145393170): owned function CHANGED since CL 22284 (0x14533e590); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145393220): owned function CHANGED since CL 22284 (0x14533e640); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453932c0): owned function CHANGED since CL 22284 (0x14533e780); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145393370): owned function CHANGED since CL 22284 (0x14533e830); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453936e0): owned function CHANGED since CL 22284 (0x14533eaa0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145393790): owned function CHANGED since CL 22284 (0x14533ec00); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145393840): owned function CHANGED since CL 22284 (0x14533ed60); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145393980): owned function CHANGED since CL 22284 (0x14533f070); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145393a80): owned function CHANGED since CL 22284 (0x14533f2b0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145393b20): owned function CHANGED since CL 22284 (0x14533f3f0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145393bd0): owned function CHANGED since CL 22284 (0x14533f4a0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145393f40): owned function CHANGED since CL 22284 (0x14533f710); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145393ff0): owned function CHANGED since CL 22284 (0x14533f870); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453940a0): owned function CHANGED since CL 22284 (0x14533f9d0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453941e0): owned function CHANGED since CL 22284 (0x14533fcf0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145394370): owned function CHANGED since CL 22284 (0x14533fe70); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c2580); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c27a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c29a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c2c70); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c2e70); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c3540); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c37e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c3b10); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c4b70); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c5110); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c53e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c55e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c5c90); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c5f30); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c61d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c87a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c9280); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done: all 25 UFUNCTIONs, NativeConstruct (slot 108, 0x145572570) and NativeTick (slot 110, 0x145572930, plain Super).
// NOTE: The real vtable is 0x14861ed80 (decomp/virtuals is wrong: the ctor was inlined). No native ctor body.
// NOTE: Findings: 0x1432a3c70 = UInvalidationBox::InvalidateCache; 0x1432a4270 = UWidget::IsVisible; 0x1432ecf30 = UWidget::Invalidate
// NOTE: (called with LayoutAndVolatility = InvalidateLayoutAndVolatility); 0x1432b92e0 = UTextBlock::SetColorAndOpacity;
// NOTE: 0x1432b92b0 = UImage::SetColorAndOpacity; 0x14329de80 = UImage::GetColorAndOpacity; 0x14329ee40 = UImage::GetDynamicMaterial;
// NOTE: 0x1432b9160 = UImage::SetBrushResourceObject; 0x143b17610 = UMaterialInstanceDynamic::SetScalarParameterValue;
// NOTE: 0x1432bade0 = UWidgetComponent::SetManuallyRedraw; 0x1432bd700 = UWidgetComponent::SetTickMode.
// NOTE: Shipping quirk kept: SetAwayTeamName checks HomePanel but invalidates AwayPanel.
#include "UScoreboardChildWidget.h"
#include "UTackleballScoreboardWidget.h"
#include "AScoreboard.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Components/InvalidationBox.h"
#include "Components/WidgetComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/Texture2D.h"

// slot 108, 0x145572570
void UScoreboardChildWidget::NativeConstruct()
{
	Super::NativeConstruct();
	bShouldRepaint = true;
}
// slot 110, 0x145572930 (tail-jumps to UUserWidget::NativeTick)
void UScoreboardChildWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
}
// native thunk 0x145392bd0
// impl 0x145571240
void UScoreboardChildWidget::InvalidateAndSetRepaint(UInvalidationBox* InvalidationBox)
{
	if (InvalidationBox)
	{
		InvalidationBox->InvalidateCache();
		bShouldRepaint = true;
	}
}

// native thunk 0x145393080
// impl 0x14557cd80
void UScoreboardChildWidget::RepaintScoreboard()
{
	InvalidateLayoutAndVolatility();
	bShouldRepaint = false;
}

// native thunk 0x1453930c0
// impl 0x1454c2580[22284]
void UScoreboardChildWidget::SetActiveMessageText(const FText& type)
{
	if (ActiveMessage && MainInvalidation)
	{
		ActiveMessage->SetText(type);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(MainInvalidation);
		}
	}
}

// native thunk 0x145393170
// impl 0x1454c27a0[22284]
void UScoreboardChildWidget::SetArenaNameText(const FText& type)
{
	if (ArenaName && MainInvalidation)
	{
		ArenaName->SetText(type);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(MainInvalidation);
		}
	}
}

// native thunk 0x145393220
// impl 0x1454c29a0[22284]
void UScoreboardChildWidget::SetAwayColor(const FSlateColor& Color)
{
	if (AwayPlayerCountText)
	{
		AwayPlayerCountText->SetColorAndOpacity(Color);
	}
	if (AwayRoundCountText)
	{
		AwayRoundCountText->SetColorAndOpacity(Color);
	}
	if (AwayBG)
	{
		AwayBG->SetColorAndOpacity(Color.GetSpecifiedColor());
	}
	if (AwayPanel && IsVisible())
	{
		InvalidateAndSetRepaint(AwayPanel);
	}
}

// native thunk 0x1453932c0
// impl 0x1454c2c70[22284]
void UScoreboardChildWidget::SetAwayRoundCountText(const FText& type)
{
	if (AwayRoundCountText && TeamSizesPanel)
	{
		AwayRoundCountText->SetText(type);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(TeamSizesPanel);
		}
	}
}

// native thunk 0x145393370
// impl 0x1454c2e70[22284]
void UScoreboardChildWidget::SetAwayScore(const FText& score)
{
	if (AwayScore && AwayPanel)
	{
		AwayScore->SetText(score);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(AwayPanel);
		}
	}
}

// native thunk 0x145393550
// impl 0x145580280
void UScoreboardChildWidget::SetAwayTeamImage(UTexture2D* Texture)
{
	if (AwayTeamImage && MainInvalidation)
	{
		if (!StoredAwayResource)
		{
			StoredAwayResource = AwayTeamImage->GetBrush().GetResourceObject();
		}
		AwayTeamImage->SetBrushFromTexture(Texture, false);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(MainInvalidation);
		}
	}
}

// native thunk 0x145393660
// impl 0x145580460
void UScoreboardChildWidget::SetAwayTeamImageByLogoIndex(const uint8 Index)
{
	if (AwayTeamImage && MainInvalidation)
	{
		if (!AwayTeamImage->GetDynamicMaterial())
		{
			AwayTeamImage->SetBrushResourceObject(StoredAwayResource);
		}
		UMaterialInstanceDynamic* LogoMaterial = AwayTeamImage->GetDynamicMaterial();
		LogoMaterial->SetScalarParameterValue(FName(TEXT("LogoIndex")), (float)Index);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(MainInvalidation);
		}
	}
}

// native thunk 0x1453936e0
// impl 0x1454c3540[22284]
void UScoreboardChildWidget::SetAwayTeamName(const FText& name)
{
	if (AwayTeamNameText && HomePanel)
	{
		AwayTeamNameText->SetText(name);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(AwayPanel);
		}
	}
}

// native thunk 0x145393790
// impl 0x1454c37e0[22284]
void UScoreboardChildWidget::SetAwayTeamSize(const FText& size)
{
	if (AwayPlayerCountText && TeamSizesPanel)
	{
		AwayPlayerCountText->SetText(size);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(TeamSizesPanel);
		}
	}
}

// native thunk 0x145393840
// impl 0x1454c3b10[22284]
void UScoreboardChildWidget::SetCountdownText(const FText& time)
{
	if (CountdownText && CountdownInvalidationPanel)
	{
		CountdownText->SetText(time);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(CountdownInvalidationPanel);
		}
	}
}

// native thunk 0x1453938f0
// impl 0x145580e80
void UScoreboardChildWidget::SetCountdownTextVisibility(const bool bNewVisibility)
{
	if (CountdownText && CountdownInvalidationPanel)
	{
		CountdownText->SetVisibility(bNewVisibility ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Hidden);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(CountdownInvalidationPanel);
		}
	}
}

// native thunk 0x145393980
// impl 0x1454c4b70[22284]
void UScoreboardChildWidget::SetGoalInfo(const FText& goalInfo, const int32 TeamWhoScored)
{
	if (!GoalInfoText || !GoalInfoInvalidationPanel)
	{
		return;
	}
	GoalInfoText->SetText(goalInfo);
	if (TeamScoredImage)
	{
		UImage* SourceBG = nullptr;
		bool bHasTeam = false;
		if (TeamWhoScored == 0)
		{
			TeamScoredImage->SetBrushFromTexture(ParentWidget->CustomHomeTeamTexture ? ParentWidget->CustomHomeTeamTexture : ParentWidget->HomeTeamTexture, false);
			SourceBG = ParentWidget->HomeBG;
			bHasTeam = true;
		}
		else if (TeamWhoScored == 1)
		{
			TeamScoredImage->SetBrushFromTexture(ParentWidget->CustomAwayTeamTexture ? ParentWidget->CustomAwayTeamTexture : ParentWidget->AwayTeamTexture, false);
			SourceBG = ParentWidget->AwayBG;
			bHasTeam = true;
		}
		if (bHasTeam && TeamScoredBG)
		{
			TeamScoredBG->SetColorAndOpacity(SourceBG ? SourceBG->GetColorAndOpacity() : FLinearColor::White);
		}
	}
	if (IsVisible())
	{
		InvalidateAndSetRepaint(GoalInfoInvalidationPanel);
	}
}

// native thunk 0x145393a80
// impl 0x1454c5110[22284]
void UScoreboardChildWidget::SetHomeColor(const FSlateColor& Color)
{
	if (HomePlayerCountText)
	{
		HomePlayerCountText->SetColorAndOpacity(Color);
	}
	if (HomeRoundCountText)
	{
		HomeRoundCountText->SetColorAndOpacity(Color);
	}
	if (HomeBG)
	{
		HomeBG->SetColorAndOpacity(Color.GetSpecifiedColor());
	}
	if (HomePanel && IsVisible())
	{
		InvalidateAndSetRepaint(HomePanel);
	}
}

// native thunk 0x145393b20
// impl 0x1454c53e0[22284]
void UScoreboardChildWidget::SetHomeRoundCountText(const FText& Type)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}

// native thunk 0x145393bd0
// impl 0x1454c55e0[22284]
void UScoreboardChildWidget::SetHomeScore(const FText& score)
{
	if (HomeScore && HomePanel)
	{
		HomeScore->SetText(score);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(HomePanel);
		}
	}
}

// native thunk 0x145393db0
// impl 0x1455825e0
void UScoreboardChildWidget::SetHomeTeamImage(UTexture2D* Texture)
{
	if (HomeTeamImage && MainInvalidation)
	{
		if (!StoredHomeResource)
		{
			StoredHomeResource = HomeTeamImage->GetBrush().GetResourceObject();
		}
		HomeTeamImage->SetBrushFromTexture(Texture, false);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(MainInvalidation);
		}
	}
}

// native thunk 0x145393ec0
// impl 0x1455827b0
void UScoreboardChildWidget::SetHomeTeamImageByLogoIndex(const uint8 Index)
{
	if (HomeTeamImage && MainInvalidation)
	{
		if (!HomeTeamImage->GetDynamicMaterial())
		{
			HomeTeamImage->SetBrushResourceObject(StoredHomeResource);
		}
		UMaterialInstanceDynamic* LogoMaterial = HomeTeamImage->GetDynamicMaterial();
		LogoMaterial->SetScalarParameterValue(FName(TEXT("LogoIndex")), (float)Index);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(MainInvalidation);
		}
	}
}

// native thunk 0x145393f40
// impl 0x1454c5c90[22284]
void UScoreboardChildWidget::SetHomeTeamName(const FText& name)
{
	if (HomeTeamNameText && HomePanel)
	{
		HomeTeamNameText->SetText(name);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(HomePanel);
		}
	}
}

// native thunk 0x145393ff0
// impl 0x1454c5f30[22284]
void UScoreboardChildWidget::SetHomeTeamSize(const FText& size)
{
	if (HomePlayerCountText && TeamSizesPanel)
	{
		HomePlayerCountText->SetText(size);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(TeamSizesPanel);
		}
	}
}

// native thunk 0x1453940a0
// impl 0x1454c61d0[22284]
void UScoreboardChildWidget::SetInactiveMessageText(const FText& type)
{
	if (InactiveGameMessage && GoalInfoInvalidationPanel)
	{
		InactiveGameMessage->SetText(type);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(GoalInfoInvalidationPanel);
		}
	}
}

// native thunk 0x145394150
// impl 0x145583690
void UScoreboardChildWidget::SetManuallyRedraw(const bool bManuallyRedraw)
{
	if (ParentWidget)
	{
		ParentWidget->Scoreboard->WidgetComponent->SetManuallyRedraw(bManuallyRedraw);
		if (bManuallyRedraw)
		{
			ParentWidget->Scoreboard->WidgetComponent->SetTickMode(ETickMode::Disabled);
			ParentWidget->bShouldRepaint = true;
		}
		else
		{
			ParentWidget->Scoreboard->WidgetComponent->SetTickMode(ETickMode::Automatic);
		}
	}
}

// native thunk 0x1453941e0
// impl 0x1454c87a0[22284]
void UScoreboardChildWidget::SetRoundTypeText(const FText& type)
{
	if (RoundTypeText && TeamSizesPanel)
	{
		RoundTypeText->SetText(type);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(TeamSizesPanel);
		}
	}
}

// native thunk 0x145394370
// impl 0x1454c9280[22284]
void UScoreboardChildWidget::SetTotalRoundCountText(const FText& Type)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}



#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// native thunk 0x145393b20
// impl 0x1454c53e0[22284]
void UScoreboardChildWidget::SetHomeRoundCountText(const FText& Type)
{
	if (HomeRoundCountText && TeamSizesPanel)
	{
		HomeRoundCountText->SetText(type);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(TeamSizesPanel);
		}
	}
}
// native thunk 0x145394370
// impl 0x1454c9280[22284]
void UScoreboardChildWidget::SetTotalRoundCountText(const FText& Type)
{
	if (TotalRoundCountText && TeamSizesPanel)
	{
		TotalRoundCountText->SetText(type);
		if (IsVisible())
		{
			InvalidateAndSetRepaint(TeamSizesPanel);
		}
	}
}
#endif // CL 22284 reference (stubbed)
