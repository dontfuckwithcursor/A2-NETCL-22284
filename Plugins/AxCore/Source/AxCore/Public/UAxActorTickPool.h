// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AxCoreTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "UAxActorTickPool.generated.h"

class AActor;
class UObject;

// shipping size 0x48
UCLASS(Blueprintable, BlueprintType)
class AXCORE_API UAxActorTickPool : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY(Transient)
	TArray<TObjectPtr<AActor>> Entries; // 0x0030
	UPROPERTY(Transient)
	TObjectPtr<UClass> ActorClass; // 0x0040
};
