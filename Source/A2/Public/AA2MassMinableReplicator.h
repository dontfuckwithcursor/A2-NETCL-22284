// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UObject/NoExportTypes.h"
#include "AA2MassMinableReplicator.generated.h"

class UA2MassAttractorComponent;

// shipping size 0x2A0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2MassMinableReplicator : public AActor
{
	GENERATED_BODY()

public:
	AA2MassMinableReplicator(const FObjectInitializer& ObjectInitializer); // 0x145462410

	UFUNCTION(NetMulticast, Reliable)
	void Broadcast_CreateNode(uint64 ID, const FVector& Position, int32 Amount); // thunk 0x145493d40
	UFUNCTION(NetMulticast, Reliable)
	void Broadcast_NotifyNodesCollected(const TArray<uint64>& IDs); // thunk 0x145493e50
	UFUNCTION(NetMulticast, Reliable)
	void Broadcast_NotifyNodesMined(const TArray<uint64>& IDs); // thunk 0x145493ef0
	UFUNCTION(NetMulticast, Reliable)
	void Broadcast_NotifyScan(const UA2MassAttractorComponent* Attractor, int32 Mode, const FVector& Position, float Radius, float Duration); // thunk 0x145493f90

	virtual void BeginPlay() override; // CL 31419 shipping override
};
