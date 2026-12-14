// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2AsyncTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "UImGuiDebuggable.h"
#include "UA2AsyncSubsystem.generated.h"


// shipping size 0xC0
UCLASS(Blueprintable, BlueprintType)
class A2ASYNC_API UA2AsyncSubsystem : public UTickableWorldSubsystem, public IImGuiDebuggable
{
	GENERATED_BODY()

public:

	// FTickableGameObject (secondary vtable): GetStatId is the shared 0x140fc6070 in shipping.
	virtual TStatId GetStatId() const override;
	virtual void Tick(float DeltaTime) override; // 0x14469c0a0
};
