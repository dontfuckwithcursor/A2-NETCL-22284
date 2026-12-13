// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/WorldSubsystem.h"
#include "UObject/NoExportTypes.h"
#include "UGenericPoolingManager.generated.h"

class AActor;
class UA2PoolingInterface;

// shipping size 0x80
UCLASS(Blueprintable, BlueprintType)
class A2_API UGenericPoolingManager : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TMap<TSubclassOf<AActor>, FA2ObjectPool> ObjectPools; // 0x0030

	UFUNCTION(BlueprintCallable, Category="A2")
	TScriptInterface<IA2PoolingInterface> RequestObjectAtLocation(TSubclassOf<AActor> BlueprintClass, const FVector& Location, const FRotator& Rotation); // thunk 0x145376440
};
