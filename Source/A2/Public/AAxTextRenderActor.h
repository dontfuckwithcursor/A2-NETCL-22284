// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AAxTextRenderActor.generated.h"

class UAxTextRenderComponent;

// shipping size 0x2A8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AAxTextRenderActor : public AActor
{
	GENERATED_BODY()

public:
	// ctor 0x145464e80 (InternalConstructor 0x14534a9e0 forwards the initializer)
	AAxTextRenderActor(const FObjectInitializer& ObjectInitializer);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UAxTextRenderComponent> TextRender; // 0x02A0
};
