// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AA2RollbackManager.generated.h"

class UOfflineBallSimSubsystem;

// shipping size 0x310
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2RollbackManager : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(Transient)
	TObjectPtr<UOfflineBallSimSubsystem> OfflineBallSimSubsystem; // 0x02A8

	AA2RollbackManager(); // 0x1454e4840
	virtual void BeginPlay() override; // CL 31419 shipping override

	/** CL 31419 shipping +0x2A1 (non-reflected, name INFERRED): cleared by BeginPlay. */
	bool bRollbackActive = false;
	/** CL 31419 shipping +0x2A2 (non-reflected, name INFERRED): BeginPlay sets it on clients and in standalone. */
	bool bRunsLocalSimulation = false;
	/** CL 31419 shipping +0x2B0 / +0x2B8 (non-reflected): the player rollback clock (seconds not yet simulated, current command frame). */
	double TimeAccumulator = 0.0;
	int32 Frame = 0;
	/** CL 31419 0x1454ead60 (name from its log record): shifts the clock; past 0.2 s the frame is re-derived from the total time. */
	void AddTimeOffset(double Offset);
};
