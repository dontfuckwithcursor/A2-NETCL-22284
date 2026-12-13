// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAFileWatcherTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "UFileWatcherSubsystem.generated.h"


// shipping size 0x40
UCLASS(Blueprintable, BlueprintType)
class AAFILEWATCHER_API UFileWatcherSubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual TStatId GetStatId() const override { return TStatId(); }

public:
	// FTickableGameObject (secondary vtable 0x14811e310 at +0x30)
	virtual void Tick(float DeltaTime) override; // 0x1447deb30
};
