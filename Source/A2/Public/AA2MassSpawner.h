// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AA2MassSpawner.generated.h"

class UMassEntityConfigAsset;

// shipping size 0x2E8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2MassSpawner : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UMassEntityConfigAsset> EntityConfig; // 0x02A0
	UPROPERTY(EditAnywhere, Category="A2")
	FA2MassMeshDef BuriedMesh; // 0x02A8
	UPROPERTY(EditAnywhere, Category="A2")
	FA2MassMeshDef VisibleMesh; // 0x02B8
	UPROPERTY(EditAnywhere, Category="A2")
	FA2MassMeshDef FloatingMesh; // 0x02C8
	UPROPERTY(EditAnywhere, Category="A2")
	FA2MassMeshDef RefinedMesh; // 0x02D8

	AA2MassSpawner(const FObjectInitializer& ObjectInitializer); // 0x145462480
};
