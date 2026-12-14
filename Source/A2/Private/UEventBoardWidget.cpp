#include "UEventBoardWidget.h"
#include "Components/TextBlock.h"

// native thunk 0x145372110
void UEventBoardWidget::TestFunction()
{

	// impl 0x145590220
	Event0_Title->SetText(FText::FromString(FString("TestPlayerString"))); // vtable +0x360, 0x141060380
	UE_LOG(LogTemp, Error, TEXT("Test Function Fired")); // record 0x1486807a8 (EventBoardWidget.cpp:99)
}

