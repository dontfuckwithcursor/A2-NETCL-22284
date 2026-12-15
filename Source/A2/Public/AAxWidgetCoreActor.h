// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AAxWidgetCoreActor.generated.h"

class UAxWidgetCoreComponent;
class UUserWidget;

// shipping size 0x2B0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AAxWidgetCoreActor : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Instanced, Category="A2")
	TObjectPtr<UUserWidget> WidgetType; // 0x02A0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UAxWidgetCoreComponent> AxWidgetComponent; // 0x02A8

	AAxWidgetCoreActor(); // 0x14555d470
};
