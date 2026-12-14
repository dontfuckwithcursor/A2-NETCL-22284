// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SimplygonUObjectsTypes.h"
#include "StandinActorTypes.generated.h"

class AStandInMeshActor;
class UMaterialInterface;
class UStaticMesh;
class UTexture2D;

UENUM(BlueprintType)
enum class ESourceTexCoordMode : uint8
{
	Auto = 0,
	Manual = 1,
};

// size 0xC
USTRUCT(BlueprintType)
struct STANDINACTOR_API FAxStandinLODMiscSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	ELODDistanceCalulationMethod LODSpecificationMethod = (ELODDistanceCalulationMethod)0; // 0x0000
	UPROPERTY()
	bool bOverrideLODDistance = false; // 0x0001
	UPROPERTY(EditAnywhere, Category="A2")
	float LODDistance = 0.f; // 0x0004
	UPROPERTY(EditAnywhere, Category="A2")
	float LODScreenSize = 0.f; // 0x0008
};

// size 0x8
USTRUCT(BlueprintType)
struct STANDINACTOR_API FStandinLightmapSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 LightmapResolution = 0; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 LightmapIndex = 0; // 0x0004
};

// size 0x1C
USTRUCT(BlueprintType)
struct STANDINACTOR_API FNearStandinLightmapSettings : public FStandinLightmapSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bGenerateLightmapTexCoords = false; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 TexCoordResolution = 0; // 0x000C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 TexCoordGutterSpace = 0; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EChartAggregatorMode TexCoordPackerMode = (EChartAggregatorMode)0; // 0x0014
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	ESourceTexCoordMode SourceTexCoordMode = (ESourceTexCoordMode)0; // 0x0015
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 SourceTexCoordIndex = 0; // 0x0018
};

// size 0x40
USTRUCT(BlueprintType)
struct STANDINACTOR_API FStandinProxyEntry
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, Category="A2")
	TLazyObjectPtr<AStandInMeshActor> StandinActor; // 0x0000
	UPROPERTY(VisibleAnywhere, Category="A2")
	TObjectPtr<UStaticMesh> StaticMesh; // 0x0018
	UPROPERTY(VisibleAnywhere, Category="A2")
	TObjectPtr<UMaterialInterface> Material; // 0x0020
	UPROPERTY(VisibleAnywhere, Category="A2")
	TArray<TObjectPtr<UTexture2D>> Textures; // 0x0028
	UPROPERTY(VisibleAnywhere, Category="A2")
	FName Key; // 0x0038
};

