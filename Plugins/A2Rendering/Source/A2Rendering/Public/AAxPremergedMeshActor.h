// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2RenderingTypes.h"
#include "GameFramework/Actor.h"
#include "AAxPremergedMeshActor.generated.h"

class UA2WorldBatchingComponent;
class UStaticMeshComponent;

// shipping size 0x2B0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2RENDERING_API AAxPremergedMeshActor : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent; // 0x02A0
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UA2WorldBatchingComponent> WorldBatchingComponent; // 0x02A8
};
