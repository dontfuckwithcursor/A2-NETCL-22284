// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/WorldSubsystem.h"
#include "UAxMoverSubsystem.generated.h"

class AAxMover;

// shipping size 0x58
UCLASS(Blueprintable, BlueprintType)
class A2_API UAxMoverSubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY()
	float ServerWorldTime = 0.f; // 0x0040
	UPROPERTY()
	TArray<TObjectPtr<AAxMover>> Movers; // 0x0048

	// FTickableGameObject (secondary vtable)
	virtual void Tick(float DeltaTime) override; // 0x145487340
	virtual TStatId GetStatId() const override;
};
