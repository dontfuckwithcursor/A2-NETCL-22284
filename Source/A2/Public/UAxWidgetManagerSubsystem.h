// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/WorldSubsystem.h"
#include "UAxWidgetManagerSubsystem.generated.h"

class AAxWidgetCoreActor;
class AAxWidgetView;
class UAxWidgetCoreComponent;
class UUserWidget;

// shipping size 0x70
UCLASS(Blueprintable, BlueprintType)
class A2_API UAxWidgetManagerSubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TArray<TObjectPtr<AAxWidgetView>> WidgetViews; // 0x0040
	UPROPERTY()
	TArray<TObjectPtr<AAxWidgetCoreActor>> WidgetActors; // 0x0050
	UPROPERTY()
	TArray<TObjectPtr<UAxWidgetCoreComponent>> CoreWidgets; // 0x0060

	UFUNCTION()
	bool CheckIfWidgetAlreadyRegistered(UUserWidget* CoreWidget); // thunk 0x14535d440
	UFUNCTION()
	UAxWidgetCoreComponent* GetCoreWidget(UUserWidget* WidgetClass); // thunk 0x14535d620
	UFUNCTION()
	AAxWidgetCoreActor* RegisterCoreWidget(UUserWidget* Widget); // thunk 0x14535dca0
	UFUNCTION()
	UAxWidgetCoreComponent* SpawnAxWidget(const TSubclassOf<UUserWidget>& CoreWidget); // thunk 0x14535e4b0
	UFUNCTION()
	void UnregisterCoreWidget(UAxWidgetCoreComponent* Widget); // thunk 0x14535eb70

	// FTickableGameObject (secondary vtable): GetStatId is the shared 0x140fc6070 in shipping.
	virtual TStatId GetStatId() const override;
};
