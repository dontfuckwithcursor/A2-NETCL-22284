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
	/** CL 31419 shipping +0x40: set by AddProp / RemoveProp (the prop list changed); the subsystem tick rebuilds the offline sim from it. */
	bool bPropsDirty = false;
	UPROPERTY()
	TWeakObjectPtr<AVRPawn> LocalPlayer; // 0x0044
	UPROPERTY()
	TWeakObjectPtr<ABallSimManager> BallSimManager; // 0x004C
	UPROPERTY()
	TWeakObjectPtr<AA2RollbackManager> RollbackManager; // 0x0054
	UPROPERTY()
	TArray<TWeakObjectPtr<UPropMovementComponent>> Props; // 0x0060

	// TODO(31419 layout): CL 31419 is a UTickableWorldSubsystem of size 0x70 with no room for this member; find where the sim index lives now.
	/** shipping +0x30 (ctor 0x145382ee0): SimIndex of the local offline ball simulation (RefreshOfflineSimulation 0x14547ad70[22284]). */
	int32 OfflineSimIndex = -2;

	/** shipping 0x14547ad70[22284]: rebuilds the offline simulation from LocalPlayer and every prop that is not already in a networked sim. */
	void RefreshOfflineSimulation();
	/** CL 31419 0x1455466c0 (name INFERRED; caller AVRPawn::BeginPlay for the local pawn): LocalPlayer = Pawn, then bPropsDirty. */
	void SetLocalPlayer(AVRPawn* Pawn);
	/** CL 31419 0x145546740 (name INFERRED; caller AA2RollbackManager::BeginPlay): RollbackManager = Manager, then bPropsDirty. */
	void SetRollbackManager(AA2RollbackManager* Manager);
	/** CL 31419 0x1455466a0 (name INFERRED; caller ABallSimManager::BeginPlay): BallSimManager = Manager, then bPropsDirty. */
	void SetBallSimManager(ABallSimManager* Manager);
	/** CL 31419 0x1455550b0 (name INFERRED; caller AVRPawn::EndPlay): when LocalPlayer is Pawn, clear it and set bPropsDirty. */
	void ClearLocalPlayer(AVRPawn* Pawn);
	/** CL 31419 0x1455466e0: Props.Add, then bPropsDirty. */
	void AddProp(UPropMovementComponent* Prop);
	/** CL 31419 0x145555100: Props.Remove (every matching weak pointer), then bPropsDirty. */
	void RemoveProp(UPropMovementComponent* Prop);

	// FTickableGameObject (secondary vtable): GetStatId is the shared 0x140fc6070 in shipping.
	virtual TStatId GetStatId() const override;
	virtual void Tick(float DeltaTime) override; // 0x145552b90
};
