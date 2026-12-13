// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145330a40); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454b2190); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145577f40): cited-game function CHANGED since CL 22284 (0x1454ba330); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145577f60): cited-game function CHANGED since CL 22284 (0x1454ba3a0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145577f80): cited-game function CHANGED since CL 22284 (0x1454ba420); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145577fa0): cited-game function CHANGED since CL 22284 (0x1454ba4a0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145577fc0): cited-game function CHANGED since CL 22284 (0x1454ba520); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145577fe0): cited-game function CHANGED since CL 22284 (0x1454ba5a0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145598700): cited-game function CHANGED since CL 22284 (0x1454d2910); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: done: all 9 UFUNCTIONs, NativeConstruct (binds ReportButton0..5 OnClicked), NativeTick (Super only, 0x145572930 is a jmp to the parent).
// NOTE: original file A2\Source\A2\Private\UI\ModerationPanelWidget.cpp (log lines 153, 172..232).
// NOTE: vtable verified (ictor 0x145382cb0 stores 0x1485fc5c8 region). Slots 150..162 are UUserWidget secondary-interface thunks, not game virtuals.
// NOTE: ctor is the implicit FObjectInitializer ctor (only members zeroed: bShouldRepaint, StoredPawnList).
#include "UModerationPanelWidget.h"
#include "AVRPawn.h"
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
// native thunk 0x145385060, impl 0x145577f40
void UModerationPanelWidget::OnReportButtonClicked0()
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}

// native thunk 0x145385080, impl 0x145577f60
void UModerationPanelWidget::OnReportButtonClicked1()
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}

// native thunk 0x1453850a0, impl 0x145577f80
void UModerationPanelWidget::OnReportButtonClicked2()
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}

// native thunk 0x1453850c0, impl 0x145577fa0
void UModerationPanelWidget::OnReportButtonClicked3()
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}

// native thunk 0x1453850e0, impl 0x145577fc0
void UModerationPanelWidget::OnReportButtonClicked4()
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}

// native thunk 0x145385100, impl 0x145577fe0
void UModerationPanelWidget::OnReportButtonClicked5()
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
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


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// native thunk 0x145385060, impl 0x145577f40
void UModerationPanelWidget::OnReportButtonClicked0()
{
	if (StoredPawnList[0])
	{
		AVRPawn::GetLocalPlayer(GetWorld())->Server_ReportOtherPlayer(StoredPawnList[0], 0);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("No user found to report"));
	}
}
// native thunk 0x145385080, impl 0x145577f60
void UModerationPanelWidget::OnReportButtonClicked1()
{
	if (StoredPawnList[1])
	{
		AVRPawn::GetLocalPlayer(GetWorld())->Server_ReportOtherPlayer(StoredPawnList[1], 0);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("No user found to report"));
	}
}
// native thunk 0x1453850a0, impl 0x145577f80
void UModerationPanelWidget::OnReportButtonClicked2()
{
	if (StoredPawnList[2])
	{
		AVRPawn::GetLocalPlayer(GetWorld())->Server_ReportOtherPlayer(StoredPawnList[2], 0);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("No user found to report"));
	}
}
// native thunk 0x1453850c0, impl 0x145577fa0
void UModerationPanelWidget::OnReportButtonClicked3()
{
	if (StoredPawnList[3])
	{
		AVRPawn::GetLocalPlayer(GetWorld())->Server_ReportOtherPlayer(StoredPawnList[3], 0);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("No user found to report"));
	}
}
// native thunk 0x1453850e0, impl 0x145577fc0
void UModerationPanelWidget::OnReportButtonClicked4()
{
	if (StoredPawnList[4])
	{
		AVRPawn::GetLocalPlayer(GetWorld())->Server_ReportOtherPlayer(StoredPawnList[4], 0);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("No user found to report"));
	}
}
// native thunk 0x145385100, impl 0x145577fe0
void UModerationPanelWidget::OnReportButtonClicked5()
{
	if (StoredPawnList[5])
	{
		AVRPawn::GetLocalPlayer(GetWorld())->Server_ReportOtherPlayer(StoredPawnList[5], 0);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("No user found to report"));
	}
}
#endif // CL 22284 reference (stubbed)
