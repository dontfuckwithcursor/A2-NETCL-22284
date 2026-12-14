// @reconstructed
// Shipping: /Script/Engine (A2's engine fork). Hosted in A2EngineFork and redirected (CONFIG_DIFFS D3b, CODE_DEVIATIONS D-31419-AXLEVELTRANSFORM).
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AxLevelTransform.generated.h"

class ULevelStreaming;

// shipping size 0x2C0 (StaticClass 0x143437c10). Placed in a persistent level: in game worlds, every streaming level whose
// world name contains one of LevelNamePatterns is added to the world with this actor's transform (0x14367a670 / 0x14367b000).
UCLASS()
class A2ENGINEFORK_API AAxLevelTransform : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	TArray<FString> LevelNamePatterns; // 0x2A0

	struct FAppliedLevel
	{
		ULevelStreaming* LevelStreaming = nullptr;
		int64 Unused = 0;
	};
	TArray<FAppliedLevel> AppliedLevels; // 0x2B0

	// 0x14367a670: called (shipping: by the engine, from the streaming level just before UWorld::AddToWorld) for LevelStreaming.
	static void OnLevelAboutToBeAdded(ULevelStreaming* LevelStreaming);

	// 0x14367b000
	void ApplyTo(FAppliedLevel& Entry);
};

// shipping size 0x2A0 (no reflected members)
UCLASS(Transient, NotPlaceable)
class A2ENGINEFORK_API AAxLevelTransformEditorParent : public AActor
{
	GENERATED_BODY()
};
