// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "SandboxEngineTypes.h"
#include "ULuauBehavior.h"
#include "UProgressionBallSpawner.generated.h"


// shipping size 0x4A0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UProgressionBallSpawner : public ULuauBehavior
{
	GENERATED_BODY()

public:
	UProgressionBallSpawner(); // 0x1454e6320
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FDespawnBallDelegate);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FSpawnBallDelegate);
	UPROPERTY(BlueprintAssignable)
	FSpawnBallDelegate FSpawnBall; // 0x0450
	UPROPERTY(BlueprintAssignable)
	FDespawnBallDelegate FDespawnBall; // 0x0460
	UPROPERTY()
	TArray<FProgressionQuestReference> TargetQuests; // 0x0470
	// slot 192, 0x1454f8c60 (CL 31419): registers the networked UPROPERTYs below with the class registry (FLuauBehaviorNetworkedProperties).
	virtual void LuauSlot192_RegisterNetworkedProperties(FLuauBehaviorNetworkedProperties& Out) override;
	// slot 197, 0x1454ffbc0: quest listeners on every valid TargetQuests entry (running ones counted as active), then the ball state.
	virtual void LuauSlot197_OnServerDataChanged() override;

	// Non-reflected (ctor 0x1454e6320 zeroes them). Names INFERRED.
	bool bBallSpawned = false;          // +0x480 FSpawnBall has been broadcast (FDespawnBall clears it)
	TArray<FGuid> ActiveQuests;         // +0x488 the target quests running on this client (one entry per start)

	// Inlined at the end of slot 197 and of both quest lambdas (0x1454e9c60 / 0x1454ea020): FSpawnBall when the first quest is active,
	// FDespawnBall when none is. Name INFERRED.
	void UpdateBallState();
};
