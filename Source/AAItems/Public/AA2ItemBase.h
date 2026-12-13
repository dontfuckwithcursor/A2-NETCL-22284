// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAItemsTypes.h"
#include "GameFramework/Actor.h"
#include "AA2ItemBase.generated.h"


// shipping size 0x2A0
UCLASS(Blueprintable, BlueprintType, Abstract, Config=Engine)
class AAITEMS_API AA2ItemBase : public AActor
{
	GENERATED_BODY()

public:
	// Shipping overrides all four with the shared EMPTY body 0x140faad80 (no Super call); see the NOTE in the .cpp.
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // slot 62
	virtual void BeginPlay() override;                                           // slot 114
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;     // slot 115
	virtual void PreInitializeComponents() override;                             // slot 163
};
