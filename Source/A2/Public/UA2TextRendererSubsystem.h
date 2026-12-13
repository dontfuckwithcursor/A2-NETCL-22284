// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/WorldSubsystem.h"
#include "UA2TextRendererSubsystem.generated.h"

class UAxTextRenderComponent;


// shipping size 0x50
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2TextRendererSubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	// FTickableGameObject overrides (interface vtable at +0x30: slot 0 Tick 0x145458710, slot 4 GetStatId 0x140fc6070)
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override;

	TArray<TObjectPtr<UAxTextRenderComponent>> TextRenderComponents; // shipping +0x40 (non-reflected; filled by the components, writer not reconstructed)
};
