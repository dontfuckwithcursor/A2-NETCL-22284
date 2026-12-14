// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2RenderingTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "UAxVisibilityRoomSubsystem.generated.h"

class AActor;

// shipping size 0x160
UCLASS(Blueprintable, BlueprintType)
class A2RENDERING_API UAxVisibilityRoomSubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY(Transient)
	TObjectPtr<AActor> DebugRenderActor; // 0x0158

	// FTickableGameObject (secondary vtable): GetStatId is the shared 0x140fc6070 in shipping.
	virtual TStatId GetStatId() const override;
	virtual void Tick(float DeltaTime) override; // 0x144ad7b20
};
