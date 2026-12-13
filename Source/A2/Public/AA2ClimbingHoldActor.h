// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UA2CosmeticInterface.h"
#include "UObject/NoExportTypes.h"
#include "AA2ClimbingHoldActor.generated.h"

class UA2CosmeticLoadout;
class UStaticMeshComponent;

// shipping size 0x2B8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2ClimbingHoldActor : public AActor, public IA2CosmeticInterface
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<UA2CosmeticLoadout> CosmeticLoadout; // 0x02A8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent; // 0x02B0

	UFUNCTION(BlueprintPure, Category="A2")
	UA2CosmeticLoadout* GetCosmeticLoadout() const; // thunk 0x145314140
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetBatchedClimbingHoldColor(const FLinearColor& Color); // thunk 0x1453156a0

	AA2ClimbingHoldActor();
};
