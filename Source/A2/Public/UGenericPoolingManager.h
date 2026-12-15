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

	// slot 91, 0x145578db0: fills one pool per AA2GameModeBase::PoolClasses entry (server and standalone only).
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;

	// 0x1455714e0 (name INFERRED): a pool exists for the object's class (ObjectPools.Contains(Object->GetClass()), hash probe 0x145559050).
	bool HasPoolFor(const TScriptInterface<IA2PoolingInterface>& Object) const;
	// 0x145579c00 (name from its log text: "AObjectPoolingManager::PutTrainingBallBackInPool", GenericPoolingManager.cpp:48..61).
	void PutTrainingBallBackInPool(const TScriptInterface<IA2PoolingInterface>& Object);
};
