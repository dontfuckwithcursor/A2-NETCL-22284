#include "UEventBoardWidget.h"
#include "Components/TextBlock.h"
#include "A2StationDashboardClient.h"

// 0x14556ea00 (3 callers): local "MM-DD hh:mm AM/PM" of a UTC time.
FString A2FormatEventStartTime(const FDateTime& StartTimeUTC)
{
	const FDateTime Local = StartTimeUTC + (FDateTime::Now() - FDateTime::UtcNow()); // 0x1410fb4e0 / 0x141105e50
	return FString::Printf(TEXT("%02d-%02d %02d:%02d %s"), Local.GetMonth(), Local.GetDay(), Local.GetHour12(), Local.GetMinute(),
		Local.GetHour() >= 12 ? TEXT("PM") : TEXT("AM"));
}

// 0x145581180
void UEventBoardWidget::SetEvents(TArray<FStationEventResponse> Events)
{
	UTextBlock* const Rows[3][4] = {
		{ Event0_Title, Event0_Description, Event0_StartTime, Event0_Duration },
		{ Event1_Title, Event1_Description, Event1_StartTime, Event1_Duration },
		{ Event2_Title, Event2_Description, Event2_StartTime, Event2_Duration },
	};
	for (int32 i = 0; i < 3; ++i)
	{
		switch (i)
		{
		case 0:
		case 1:
		case 2:
			if (Events.Num() > i)
			{
				const FStationEventResponse& Event = Events[i];
				Rows[i][0]->SetText(FText::FromString(Event.title));       // vtable +0x360
				Rows[i][1]->SetText(FText::FromString(Event.description));
				Rows[i][2]->SetText(FText::FromString(A2FormatEventStartTime(Event.start_time)));
				Rows[i][3]->SetText(FText::FromString(FString::Printf(TEXT("%.0f minutes"), Event.duration)));
			}
			else
			{
				Rows[i][0]->SetText(FText::GetEmpty()); // 0x141062670
				Rows[i][1]->SetText(FText::GetEmpty());
				Rows[i][2]->SetText(FText::GetEmpty());
				Rows[i][3]->SetText(FText::GetEmpty());
			}
			break;
		default:
			UE_LOG(LogA2StationDashboard, Warning, TEXT("EventBoardWidget::SetEventText() switch statement exceeded forloop")); // EventBoardWidget.cpp:90
			break;
		}
	}
}

// native thunk 0x145372110
void UEventBoardWidget::TestFunction()
{

	// impl 0x145590220
	Event0_Title->SetText(FText::FromString(FString("TestPlayerString"))); // vtable +0x360, 0x141060380
	UE_LOG(LogTemp, Error, TEXT("Test Function Fired")); // record 0x1486807a8 (EventBoardWidget.cpp:99)
}

