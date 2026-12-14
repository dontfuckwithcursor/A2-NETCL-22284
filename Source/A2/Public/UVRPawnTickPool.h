// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UAxActorTickPool.h"
#include "UVRPawnTickPool.generated.h"


// shipping size 0x48
UCLASS(Blueprintable, BlueprintType)
class A2_API UVRPawnTickPool : public UAxActorTickPool
{
	GENERATED_BODY()

public:
	virtual UClass* GetActorClass() const override; // 0x1453a2c30 (thunk to AVRPawn::StaticClass)
};
