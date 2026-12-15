// @reconstructed CL 31419 (from raw disassembly)
#include "UGolfScoreboardWidget.h"
#include "UGolfScoreboardEntry.h"
#include "UGolfScoreManagerComponent.h"
#include "AVRPawn.h"
#include "Blueprint/WidgetTree.h"
#include "Components/PanelSlot.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"

// 0x1455753b0
void UGolfScoreboardWidget::UpdateScores(const TArray<FGolfPlayerScores>& PlayerScores, int32 HoleNumber)
{
	// every listed player id; the ones still here after the loop have left (TSet<int32> 0x1410b6690)
	TSet<int32> StalePlayers;
	for (const TPair<int32, UPanelSlot*>& Pair : ThisHoleSlots)
	{
		StalePlayers.Add(Pair.Key);
	}
	for (const TPair<int32, UPanelSlot*>& Pair : NotThisHoleSlots)
	{
		StalePlayers.Add(Pair.Key);
	}

	for (const FGolfPlayerScores& Entry : PlayerScores)
	{
		StalePlayers.Remove(Entry.PlayerID); // 0x1411d7b20
		const FString Name = AVRPawn::GetPlayerName(GetWorld(), Entry.PlayerID); // vtable +0x188, 0x1455b2a50
		const bool bThisHole = Entry.CurrentHole == HoleNumber;
		TMap<int32, UPanelSlot*>& Slots = bThisHole ? ThisHoleSlots : NotThisHoleSlots;
		TMap<int32, UPanelSlot*>& OtherSlots = bThisHole ? NotThisHoleSlots : ThisHoleSlots;
		UVerticalBox* List = bThisHole ? ThisHoleList : NotThisHoleList;
		UVerticalBox* OtherList = bThisHole ? NotThisHoleList : ThisHoleList;
		if (Slots.Contains(Entry.PlayerID))
		{
			if (UGolfScoreboardEntry* EntryWidget = Cast<UGolfScoreboardEntry>(Slots.FindChecked(Entry.PlayerID)->Content)) // slot +0x30
			{
				EntryWidget->UpdateScores(Name, Entry.HoleScores); // 0x145583760
			}
		}
		else if (OtherSlots.Contains(Entry.PlayerID))
		{
			// the player changed lists: the entry widget moves over
			UPanelSlot* OldSlot = OtherSlots.FindChecked(Entry.PlayerID);
			OtherSlots.Remove(Entry.PlayerID); // 0x141207300
			UWidget* Content = OldSlot->Content;
			OtherList->RemoveChild(Content); // 0x1432b6d80
			Slots.Add(Entry.PlayerID, List->AddChild(Content)); // 0x14328ebd0, 0x1411de620
			if (UGolfScoreboardEntry* EntryWidget = Cast<UGolfScoreboardEntry>(Content))
			{
				EntryWidget->UpdateScores(Name, Entry.HoleScores);
			}
		}
		else
		{
			// not null-checked in shipping
			UGolfScoreboardEntry* EntryWidget = CreateWidget<UGolfScoreboardEntry>(WidgetTree, EntryClass); // +0x278, +0x2E0, 0x1432e68e0
			EntryWidget->UpdateScores(Name, Entry.HoleScores);
			Slots.Add(Entry.PlayerID, List->AddChild(EntryWidget));
		}
	}

	for (const int32 PlayerID : StalePlayers)
	{
		if (ThisHoleSlots.Contains(PlayerID))
		{
			UGolfScoreboardEntry* EntryWidget = Cast<UGolfScoreboardEntry>(ThisHoleSlots.FindChecked(PlayerID)->Content);
			ThisHoleSlots.Remove(PlayerID);
			ThisHoleList->RemoveChild(EntryWidget);
		}
		if (NotThisHoleSlots.Contains(PlayerID))
		{
			UGolfScoreboardEntry* EntryWidget = Cast<UGolfScoreboardEntry>(NotThisHoleSlots.FindChecked(PlayerID)->Content);
			NotThisHoleSlots.Remove(PlayerID);
			NotThisHoleList->RemoveChild(EntryWidget);
		}
	}
}

// 0x145584240: a jump table on Pars.Num() - 1 falls through from ParN down to Par1 (UTextBlock::SetText vtable +0x360, FText::AsNumber 0x141055c40).
void UGolfScoreboardWidget::SetPars(TArray<int32> Pars)
{
	UTextBlock* const ParTexts[] = { Par1, Par2, Par3, Par4, Par5, Par6, Par7, Par8, Par9 };
	const int32 Count = Pars.Num();
	if (Count < 1 || Count > 9)
	{
		return;
	}
	for (int32 Index = Count - 1; Index >= 0; --Index)
	{
		ParTexts[Index]->SetText(FText::AsNumber(Pars[Index]));
	}
}
