// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 5 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=same).
// NOTE: Done: SetText (0x1454522d0). The real vtable is 0x1485c45c0 and has no overrides besides the destructor.
#include "UDataTableEntry.h"
#include "Components/TextBlock.h"

// native thunk 0x14536c520
// impl 0x1454522d0
void UDataTableEntry::SetText(const FString& Text)
{
	textBlock->SetText(FText::FromString(Text));
}
