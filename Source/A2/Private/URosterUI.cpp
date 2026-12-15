// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145338fe0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x14533a390); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x14533a510); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x14533a750); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c6b80); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c7400); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c7c30); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: done: SetLocations (0x1454c6b80[22284]), SetNames (0x1454c7400[22284]), SetPlayerCount (0x1454c7c30[22284]).
// NOTE: sub_1432F5140(this, 5) = UWidget invalidate with LayoutAndVolatility, i.e. InvalidateLayoutAndVolatility().
// NOTE: NativeConstruct (slot 108, 0x145539a10) only jumps to UUserWidget::NativeConstruct (0x1432ed790). The ctor (0x145390e00) only sets vtables.
#include "URosterUI.h"
#include "Components/TextBlock.h"
#include "Components/RichTextBlock.h"
#include "ARosterParent.h"


void URosterUI::NativeConstruct()
{
	Super::NativeConstruct();
}

// 0x145583d90 (CL 31419, name INFERRED): one rich-text line per entry in [Start, End). Row 0 is always the local player.
void URosterUI::SetNameList(const TArray<FA2RosterEntry>& Entries, int32 Start, int32 End)
{
	FString Text;
	for (int32 i = Start; i < End; ++i)
	{
		const FA2RosterEntry& Entry = Entries[i];
		if (i == 0)
		{
			Text += (Entry.bParty ? FString("<LocalPlayerParty>") : FString("<LocalPlayer>")) + Entry.PlayerName + FString("</>\n");
		}
		else if (Entry.bParty)
		{
			Text += FString("<Party>") + Entry.PlayerName + FString("</>\n");
		}
		else if (Entry.bFriend)
		{
			Text += FString("<Friend>") + Entry.PlayerName + FString("</>\n");
		}
		else
		{
			Text += Entry.PlayerName + FString("\n");
		}
	}
	NameListRichTextBlock->SetText(FText::FromString(MoveTemp(Text))); // +0x2F8, vtable +0x360
}

// 0x145583150 (CL 31419, name INFERRED): as SetNameList, with each entry's Location.
void URosterUI::SetLocationList(const TArray<FA2RosterEntry>& Entries, int32 Start, int32 End)
{
	FString Text;
	for (int32 i = Start; i < End; ++i)
	{
		const FA2RosterEntry& Entry = Entries[i];
		if (i == 0)
		{
			Text += (Entry.bParty ? FString("<LocalPlayerParty>") : FString("<LocalPlayer>")) + Entry.ZoneName + FString("</>\n");
		}
		else if (Entry.bParty)
		{
			Text += FString("<Party>") + Entry.ZoneName + FString("</>\n");
		}
		else if (Entry.bFriend)
		{
			Text += FString("<Friend>") + Entry.ZoneName + FString("</>\n");
		}
		else
		{
			Text += Entry.ZoneName + FString("\n");
		}
	}
	LocationListRichTextBlock->SetText(FText::FromString(MoveTemp(Text))); // +0x2F0
}

#if 0 // CL 31419: the CL 22284 reconstruction below has no 31419 counterpart under the same name
       // (UFUNCTION/type renamed or removed). Kept as reference for the 31419 equivalent; not compiled.
// native thunk 0x14533a390[22284]
void URosterUI::SetLocations(const FString& Locations)
{
	InvalidateLayoutAndVolatility();
	LocationList->SetText(FText::FromString(Locations));
}
// native thunk 0x14533a510[22284]
void URosterUI::SetNames(const FString& Names)
{
	InvalidateLayoutAndVolatility();
	NameList->SetText(FText::FromString(Names));
}
// native thunk 0x14533a750[22284]
void URosterUI::SetPlayerCount(uint32 Count)
{
	InvalidateLayoutAndVolatility();
	PlayerCount->SetText(FText::FromString(FString(TEXT("Drifters: ")) + FString::FromInt(Count)));
}
#endif // CL 22284 reference
