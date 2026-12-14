// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UAxSpectatorVisibilityComponent.generated.h"


// shipping size 0xB0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UAxSpectatorVisibilityComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	bool bEditorTestMode = false; // 0x00A8

	virtual void BeginPlay() override; // slot 118, 0x145526120
};
