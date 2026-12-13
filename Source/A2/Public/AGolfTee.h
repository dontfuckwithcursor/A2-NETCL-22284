// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AGolfTee.generated.h"

class ADiscEntity;
class UPhysicalComponent;
class USceneComponent;

// shipping size 0x2F0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AGolfTee : public AActor
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSetArrowVisibleDelegate, bool, Enabled);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FGolfTeeDelegate, AGolfTee*, Tee);
	UPROPERTY(BlueprintAssignable)
	FGolfTeeDelegate OnTeeActivated; // 0x02A0
	UPROPERTY(BlueprintAssignable)
	FGolfTeeDelegate OnTeeDeactivated; // 0x02B0
	UPROPERTY(BlueprintAssignable)
	FOnSetArrowVisibleDelegate OnSetArrowVisible; // 0x02C0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> BallSpawnPoint; // 0x02D0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSubclassOf<ADiscEntity> BallType; // 0x02D8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<ADiscEntity> Ball; // 0x02E0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UPhysicalComponent> physicalComponent; // 0x02E8

	UFUNCTION(Client, Reliable, BlueprintCallable, Category="A2")
	void Client_OnBallSpawned(ADiscEntity* NewBall); // thunk 0x143936e10
	UFUNCTION(BlueprintCallable, Category="A2")
	void DeactivateBall(); // thunk 0x14537a240
	UFUNCTION(BlueprintCallable, Category="A2")
	void ResetBallToTee(); // thunk 0x14537b660
	UFUNCTION()
	void SetEnableArrowIndicator(bool Active); // thunk 0x14537b7a0

	AGolfTee();
};
