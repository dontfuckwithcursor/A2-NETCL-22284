// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/WorldSubsystem.h"
#include "UA2MassMinableSystem.generated.h"

class AA2MassMinableReplicator;
class UHierarchicalInstancedStaticMeshComponent;
class UMassEntityConfigAsset;

// shipping size 0xC0
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2MassMinableSystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY(Transient)
	TObjectPtr<UMassEntityConfigAsset> EntityConfig; // 0x0048
	UPROPERTY(Transient)
	TObjectPtr<AA2MassMinableReplicator> Root; // 0x0050
	UPROPERTY(Transient)
	uint64 NetworkID = 0; // 0x0058
	UPROPERTY(Transient)
	TArray<uint64> ReplicatedMinedNodes; // 0x0060
	UPROPERTY(Transient)
	TArray<uint64> ReplicatedCollectedNodes; // 0x0070
	UPROPERTY(Transient)
	TArray<TObjectPtr<UHierarchicalInstancedStaticMeshComponent>> ISMs; // 0x0080

	// FTickableGameObject (secondary vtable): GetStatId is the shared 0x140fc6070 in shipping.
	virtual TStatId GetStatId() const override;
	virtual void Tick(float DeltaTime) override; // 0x145486dd0
};
