// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UObject/NoExportTypes.h"
#include "ADebugBallPhysics.generated.h"

class USphereComponent;

// shipping size 0x2F0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ADebugBallPhysics : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector MoveDelta; // 0x02A0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<USphereComponent> SphereComponent; // 0x02B8
	UPROPERTY()
	FSafeMoveUtil SafeMoveUtil; // 0x02C0

	UFUNCTION()
	void DoMove(); // thunk 0x145369ea0

	virtual void BeginPlay() override; // slot 114, 0x1453ea7c0


protected:
	FVector StartLocation = FVector::ZeroVector; // shipping +0x2D0 (non-reflected; DoMove resets the actor here before sweeping)

	ADebugBallPhysics(); // 0x1453e0530
};
