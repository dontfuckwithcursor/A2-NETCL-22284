// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AA2IKPoseableMesh.generated.h"

class UPoseableMeshComponent;

// shipping size 0x2A8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2IKPoseableMesh : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(Instanced)
	TObjectPtr<UPoseableMeshComponent> MeshComponent; // 0x02A0

	AA2IKPoseableMesh(const FObjectInitializer& ObjectInitializer); // 0x1453b75c0
};
