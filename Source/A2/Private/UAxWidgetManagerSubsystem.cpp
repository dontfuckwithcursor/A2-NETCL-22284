#include "UAxWidgetManagerSubsystem.h"
#include "UAxWidgetCoreComponent.h"
#include "AAxWidgetCoreActor.h"
#include "Blueprint/UserWidget.h"
#include "Engine/World.h"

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

	// impl 0x14558e600: reuse a core widget of this class, else spawn a hidden AAxWidgetCoreActor carrying a new one
	if (CoreWidget.Get() == nullptr || *CoreWidget == nullptr)
	{
		return nullptr;
	}
	for (UAxWidgetCoreComponent* Existing : CoreWidgets)
	{
		if (Existing != nullptr && Existing->GetWidgetClass().Get() == CoreWidget.Get()) // UWidgetComponent::WidgetClass +0x568
		{
			return Existing;
		}
	}
	if (GetWorld() != nullptr) // 0x143f71200
	{
		FActorSpawnParameters SpawnParams; // 0x144016810
		AAxWidgetCoreActor* WidgetActor = Cast<AAxWidgetCoreActor>(GetWorld()->SpawnActor(AAxWidgetCoreActor::StaticClass(), nullptr, nullptr, SpawnParams)); // 0x143aabd40
		if (WidgetActor == nullptr)
		{
			return nullptr;
		}
		UAxWidgetCoreComponent* NewCoreWidget = NewObject<UAxWidgetCoreComponent>(WidgetActor);
		if (NewCoreWidget != nullptr)
		{
			NewCoreWidget->RegisterComponent();          // 0x143713e90
			NewCoreWidget->SetWidgetClass(*CoreWidget);  // 0x1432be2a0
			NewCoreWidget->AttachToComponent(WidgetActor->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform); // vtable +0x4B8, rules 0x149b21694
			WidgetActor->AxWidgetComponent = NewCoreWidget; // +0x2A8
			NewCoreWidget->SetVisibility(false, true);      // 0x1437e13f0
			WidgetActor->SetActorHiddenInGame(true);        // vtable +0x360
			NewCoreWidget->SetTickMode(ETickMode::Disabled); // 0x1432bd700
			NewCoreWidget->SetManuallyRedraw(true);          // 0x1432bade0
			CoreWidgets.Add(NewCoreWidget);
			return NewCoreWidget;
		}
	}
	UE_LOG(LogTemp, Warning, TEXT("AxWidgetManagerSubsystem: WidgetCore == null")); // record 0x1486802a8 (:77)
	return nullptr;
}

// native thunk 0x14535eb70
void UAxWidgetManagerSubsystem::UnregisterCoreWidget(UAxWidgetCoreComponent* Widget)
{

	// impl 0x145594f80
	CoreWidgets.Remove(Widget);
}

TStatId UAxWidgetManagerSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UAxWidgetManagerSubsystem, STATGROUP_Tickables);
}
