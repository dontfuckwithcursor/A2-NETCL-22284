#include "UAxWidgetManagerSubsystem.h"

// native thunk 0x14535d440
bool UAxWidgetManagerSubsystem::CheckIfWidgetAlreadyRegistered(UUserWidget* CoreWidget)
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x14535d620
UAxWidgetCoreComponent* UAxWidgetManagerSubsystem::GetCoreWidget(UUserWidget* WidgetClass)
{
	// TODO: reconstruct from IDA
	return nullptr;
}

// native thunk 0x14535dca0
AAxWidgetCoreActor* UAxWidgetManagerSubsystem::RegisterCoreWidget(UUserWidget* Widget)
{

	// impl 0x14557ac70 (CL 31419): registration is gone; only the log is left
	if (Widget != nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("AxWidgetManagerSubsystem: Registered a core widget")); // record 0x148680378 (:87)
	}
	return nullptr;
}

// native thunk 0x14535e4b0
UAxWidgetCoreComponent* UAxWidgetManagerSubsystem::SpawnAxWidget(const TSubclassOf<UUserWidget>& CoreWidget)
{
	// TODO: reconstruct from IDA
	return nullptr;
}

// native thunk 0x14535eb70
void UAxWidgetManagerSubsystem::UnregisterCoreWidget(UAxWidgetCoreComponent* Widget)
{
	// TODO: reconstruct from IDA
}

