// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UObject/NoExportTypes.h"
#include "UA2RollbackProp.generated.h"

class ABallSimManager;
class ADiscEntity;

// shipping size 0x200
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2RollbackProp : public UActorComponent
{
	GENERATED_BODY()

public:
	UA2RollbackProp(); // 0x14551fac0
	UPROPERTY(Transient)
	bool bNeedsRollbackResim = false; // 0x00A8
	UPROPERTY(Transient)
	TObjectPtr<ADiscEntity> Disc; // 0x00B0
	UPROPERTY(Transient)
	FBallSimBallState State; // 0x00B8
	UPROPERTY(Transient)
	FVector LastSimPosition; // 0x0190
	UPROPERTY(Transient)
	FQuat LastSimRotation; // 0x01B0
	UPROPERTY(Transient)
	TArray<FBallSimBallState> PastStates; // 0x01D0
	UPROPERTY(Transient)
	TObjectPtr<ABallSimManager> BallSimManager; // 0x01F0
	/** shipping +0x1F8 (non-reflected; cleared by BeginPlay 0x145525fc0). Name INFERRED. */
	bool bUnknown1F8 = false;

	virtual void BeginPlay() override; // slot 118, 0x145525fc0
};
