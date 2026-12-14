#include "UAxWidgetManagerSubsystem.h"
#include "UAxWidgetCoreComponent.h"
#include "AAxWidgetCoreActor.h"
#include "Blueprint/UserWidget.h"

// native thunk 0x14535d440
bool UAxWidgetManagerSubsystem::CheckIfWidgetAlreadyRegistered(UUserWidget* CoreWidget)
{

	// impl 0x145565400: a widget view whose core widget already uses this widget's class
	if (CoreWidget == nullptr)
	{
		return false;
	}
	for (AAxWidgetCoreActor* WidgetActor : WidgetActors)
	{
		if (WidgetActor->AxWidgetComponent != nullptr && WidgetActor->AxWidgetComponent->GetWidgetClass().Get() == CoreWidget->GetClass()) // +0x2A8, +0x568
		{
			return true;
		}
	}
	return false;
}

// native thunk 0x14535d620
UAxWidgetCoreComponent* UAxWidgetManagerSubsystem::GetCoreWidget(UUserWidget* WidgetClass)
{

	// impl 0x14556c920: the core widget whose widget class is the given widget's class (WidgetClass is not null-checked past the log)
	if (WidgetClass == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("AxWidgetManagerSubsystem: WidgetClass is null")); // record 0x148680408 (:112)
	}
	for (UAxWidgetCoreComponent* CoreWidget : CoreWidgets)
	{
		if (WidgetClass->GetClass() == CoreWidget->GetWidgetClass().Get()) // UWidgetComponent::WidgetClass +0x568
		{
			return CoreWidget;
		}
	}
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

	// impl 0x145594f80
	CoreWidgets.Remove(Widget);
}

