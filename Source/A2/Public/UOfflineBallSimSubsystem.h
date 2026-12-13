// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/WorldSubsystem.h"
#include "UOfflineBallSimSubsystem.generated.h"

class AA2RollbackManager;
class ABallSimManager;
class AVRPawn;
class UPropMovementComponent;

// shipping size 0x70
UCLASS(Blueprintable, BlueprintType)
class A2_API UOfflineBallSimSubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TWeakObjectPtr<AVRPawn> LocalPlayer; // 0x0044
	UPROPERTY()
	TWeakObjectPtr<ABallSimManager> BallSimManager; // 0x004C
	UPROPERTY()
	TWeakObjectPtr<AA2RollbackManager> RollbackManager; // 0x0054
	UPROPERTY()
	TArray<TWeakObjectPtr<UPropMovementComponent>> Props; // 0x0060

	/** shipping +0x30 (ctor 0x145382ee0): SimIndex of the local offline ball simulation (RefreshOfflineSimulation 0x14547ad70[22284]). */
	int32 OfflineSimIndex = -2;

	/** shipping 0x14547ad70[22284]: rebuilds the offline simulation from LocalPlayer and every prop that is not already in a networked sim. */
	void RefreshOfflineSimulation();
};
