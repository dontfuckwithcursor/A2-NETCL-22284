// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "ABoostPickup.generated.h"

class AVRPawn;
class UStaticMeshComponent;

// shipping size 0x2B8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ABoostPickup : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float BoostGiven = 0.f; // 0x02A0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bCanEverBatch = false; // 0x02A4
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float CooldownDelay = 0.f; // 0x02A8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> mesh; // 0x02B0

	UFUNCTION(BlueprintCallable, Category="A2")
	void SetActorVisibility(const bool bNewVisibility); // thunk 0x145364950
	UFUNCTION(BlueprintCallable, Category="A2")
	bool TryCollectBoost(AVRPawn* Player); // thunk 0x145365780

	ABoostPickup();

	virtual void SetActorHiddenInGame(bool bNewHidden) override;

	bool bActorVisible = true; // shipping +0x298
	bool bHiddenRequested = true; // shipping +0x299
};
