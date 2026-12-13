// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145330a40); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454b2190); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145598700): cited-game function CHANGED since CL 22284 (0x1454d2910); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: done: all 9 UFUNCTIONs, NativeConstruct (binds ReportButton0..5 OnClicked), NativeTick (Super only, 0x145572930 is a jmp to the parent).
// NOTE: original file A2\Source\A2\Private\UI\ModerationPanelWidget.cpp (log lines 153, 172..232).
// NOTE: vtable verified (ictor 0x145382cb0 stores 0x1485fc5c8 region). Slots 150..162 are UUserWidget secondary-interface thunks, not game virtuals.
// NOTE: ctor is the implicit FObjectInitializer ctor (only members zeroed: bShouldRepaint, StoredPawnList).
#include "UModerationPanelWidget.h"
#include "AVRPawn.h"
#include "A2Log.h"
#include "UA2PlayerModerationComponent.h"
#include "Components/Button.h"
#include "Components/HorizontalBox.h"
#include "Components/InvalidationBox.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"

// slot 108, 0x145572240
void UModerationPanelWidget::NativeConstruct()
{
	Super::NativeConstruct();

	// shipping binds without null checks
	ReportButton0->OnClicked.AddDynamic(this, &UModerationPanelWidget::OnReportButtonClicked0);
	ReportButton1->OnClicked.AddDynamic(this, &UModerationPanelWidget::OnReportButtonClicked1);
	ReportButton2->OnClicked.AddDynamic(this, &UModerationPanelWidget::OnReportButtonClicked2);
	ReportButton3->OnClicked.AddDynamic(this, &UModerationPanelWidget::OnReportButtonClicked3);
	ReportButton4->OnClicked.AddDynamic(this, &UModerationPanelWidget::OnReportButtonClicked4);
	ReportButton5->OnClicked.AddDynamic(this, &UModerationPanelWidget::OnReportButtonClicked5);
}
// slot 110, 0x145572930 (tail-jumps to UUserWidget::NativeTick)
void UModerationPanelWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
}
// 0x14557cde0
void UModerationPanelWidget::ReportPlayer(AVRPawn* Pawn, EReportCategory Category)
{
	AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld()); // vtable +0x188, 0x1455b2170
	UA2PlayerModerationComponent* Moderation = LocalPawn->FindComponentByClass<UA2PlayerModerationComponent>(); // vtable +0x6F0
	if (Moderation == nullptr)
	{
		UE_LOG(LogA2Moderation, Error, TEXT("No ModerationComponent found")); // ModerationPanelWidget.cpp:188
		return;
	}
	if (Pawn == nullptr)
	{
		UE_LOG(LogA2Moderation, Error, TEXT("No pawn found to report")); // ModerationPanelWidget.cpp:193
		return;
	}
	Moderation->Server_ReportPlayer(Pawn, Category, FString(TEXT(""))); // 0x1453286c0
}

// native thunk 0x145385060, impl 0x145577f40
void UModerationPanelWidget::OnReportButtonClicked0()
{
	ReportPlayer(StoredPawnList[0], EReportCategory::Other); // 0x14557cde0, category 11
}

// native thunk 0x145385080, impl 0x145577f60
void UModerationPanelWidget::OnReportButtonClicked1()
{
	ReportPlayer(StoredPawnList[1], EReportCategory::Other); // 0x14557cde0, category 11
}

// native thunk 0x1453850a0, impl 0x145577f80
void UModerationPanelWidget::OnReportButtonClicked2()
{
	ReportPlayer(StoredPawnList[2], EReportCategory::Other); // 0x14557cde0, category 11
}

// native thunk 0x1453850c0, impl 0x145577fa0
void UModerationPanelWidget::OnReportButtonClicked3()
{
	ReportPlayer(StoredPawnList[3], EReportCategory::Other); // 0x14557cde0, category 11
}

// native thunk 0x1453850e0, impl 0x145577fc0
void UModerationPanelWidget::OnReportButtonClicked4()
{
	ReportPlayer(StoredPawnList[4], EReportCategory::Other); // 0x14557cde0, category 11
}

// native thunk 0x145385100, impl 0x145577fe0
void UModerationPanelWidget::OnReportButtonClicked5()
{
	ReportPlayer(StoredPawnList[5], EReportCategory::Other); // 0x14557cde0, category 11
}

// native thunk 0x145385930, impl 0x1455902a0
void UModerationPanelWidget::TestFunction()
{
	PlayerName0->SetText(FText::FromString(FString(TEXT("TestPlayerString"))));
}

// native thunk 0x145385950, impl 0x145598700
void UModerationPanelWidget::UpdateTicketHoldersList(TArray<AVRPawn*>& PawnList, TArray<FString>& PlayerNameList)
{
	if (PawnList.Num() != PlayerNameList.Num())
	{
		return;
	}

	StoredPawnList = PawnList;

	auto UpdateSlot = [&PlayerNameList](UTextBlock* PlayerName, UButton* ReportButton, int32 Index)
	{
		if (PlayerName && ReportButton)
		{
			if (PlayerNameList.Num() > Index)
			{
				PlayerName->SetText(FText::FromString(PlayerNameList[Index]));
				PlayerName->SetVisibility(ESlateVisibility::Visible);
				ReportButton->SetVisibility(ESlateVisibility::Visible);
			}
			else
			{
				PlayerName->SetText(FText::GetEmpty());
				PlayerName->SetVisibility(ESlateVisibility::Hidden);
				ReportButton->SetVisibility(ESlateVisibility::Hidden);
			}
		}
	};

	for (int32 i = 0; i < 6; ++i)
	{
		switch (i)
		{
		case 0: UpdateSlot(PlayerName0, ReportButton0, 0); break;
		case 1: UpdateSlot(PlayerName1, ReportButton1, 1); break;
		case 2: UpdateSlot(PlayerName2, ReportButton2, 2); break;
		case 3: UpdateSlot(PlayerName3, ReportButton3, 3); break;
		case 4: UpdateSlot(PlayerName4, ReportButton4, 4); break;
		case 5: UpdateSlot(PlayerName5, ReportButton5, 5); break;
		default:
			UE_LOG(LogTemp, Warning, TEXT("More players than available slots in ModerationPanel"));
			break;
		}
	}
}



#if 0 // CL 31419: the CL 22284 reconstruction below has no 31419 counterpart under the same name
       // (UFUNCTION/type renamed or removed). Kept as reference for the 31419 equivalent; not compiled.
// native thunk 0x145330a40[22284], impl 0x1454b2190[22284]
void UModerationPanelWidget::InvalidateAndSetRepaint(UInvalidationBox* InvalidationBox)
{
	if (InvalidationBox)
	{
		InvalidationBox->InvalidateCache(); // 0x1432a3c70
		bShouldRepaint = true;
	}
}
#endif // CL 22284 reference
