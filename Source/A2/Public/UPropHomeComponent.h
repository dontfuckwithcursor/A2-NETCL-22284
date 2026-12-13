// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
// (mc helper #30) Added: default ctor, BeginPlay and TickComponent overrides.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UObject/NoExportTypes.h"
#include "UPropHomeComponent.generated.h"

class AActor;

// shipping size 0x178
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UPropHomeComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bShouldBeTicking = false; // 0x00A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EPropHomeDistanceMode distanceMode; // 0x00A9
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector homePoint; // 0x00B0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FRotator homeRotation; // 0x00C8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool disablePhysicsOnReset = false; // 0x00E0
	UPROPERTY()
	FVector startingPoint; // 0x00E8
	UPROPERTY()
	FRotator startingRotation; // 0x0100
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TSoftObjectPtr<AActor> homeActor; // 0x0118
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector homeOffset; // 0x0140
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool isHomeOffsetRelative = false; // 0x0158
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float resetOutOfBoundsDelay = 0.f; // 0x015C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float resetAfterReleasedDelay = 0.f; // 0x0160
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float minDistanceForReleasedReset = 0.f; // 0x0164
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float resetDistance = 0.f; // 0x0168
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bUseOutOfBoundsTimer = false; // 0x016C
	UPROPERTY()
	float outOfBoundsTimer = 0.f; // 0x0170
	UPROPERTY()
	float releasedTimer = 0.f; // 0x0174

	UFUNCTION(BlueprintCallable, Category="A2")
	void ReceivePropGrabbed(); // thunk 0x14538e4a0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ReceivePropReleased(); // thunk 0x14538e4c0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ResetToHome(); // thunk 0x14538e560

	UPropHomeComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
};
