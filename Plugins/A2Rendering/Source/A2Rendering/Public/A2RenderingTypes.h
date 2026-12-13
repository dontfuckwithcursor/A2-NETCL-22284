// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "A2RenderingTypes.generated.h"

class UMaterialInstanceDynamic;
class UMaterialInterface;

UENUM(BlueprintType)
enum EA2WorldBatchingCompabitility : int
{
	Compatible = 0,
	BatchingDisabled = 1,
	NotStatic = 2,
	NoMesh = 3,
	NotInGlobalBuffer = 4,
	TooManyVertices = 5,
	HasOverriddenVertexColors = 6,
	WrongLightmapUVIndex = 7,
	NotOpaque = 8,
	TwoSided = 9,
	UsesCustomData = 10,
	UsesPerInstanceRandom = 11,
	UsesWorldPositionOffset = 12,
	UsesLightmapDirectionality = 13,
	NotSurfaceMaterial = 14,
	MaterialRenderPipelineSettings = 15,
	MissingLightmapLODs = 16,
	NullMaterial = 17,
};

// size 0x18
USTRUCT(BlueprintType)
struct A2RENDERING_API FA2WorldBatchingMaterialMapping
{
	GENERATED_BODY()

	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> MID; // 0x0008
};

// size 0x18
USTRUCT(BlueprintType)
struct A2RENDERING_API FA2WorldBatchingMeshSection
{
	GENERATED_BODY()

	UPROPERTY()
	uint32 VertexIndexOffset = 0; // 0x0000
	UPROPERTY()
	uint32 StartIndex = 0; // 0x0004
	UPROPERTY()
	uint16 NumTriangles = 0; // 0x0008
	UPROPERTY()
	TObjectPtr<UMaterialInterface> Material; // 0x0010
};

// size 0x18
USTRUCT(BlueprintType)
struct A2RENDERING_API FA2WorldBatchingMeshLOD
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FA2WorldBatchingMeshSection> MeshSections; // 0x0000
	UPROPERTY()
	float ScreenSize = 0.f; // 0x0010
	UPROPERTY()
	int32 TriangleCount = 0; // 0x0014
};

// size 0x50
USTRUCT(BlueprintType)
struct A2RENDERING_API FA2WorldBatchingSubMesh
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FA2WorldBatchingMeshLOD> LODs; // 0x0000
	UPROPERTY()
	FBoxSphereBounds Bounds; // 0x0010
	UPROPERTY()
	float MaxDrawDistance = 0.f; // 0x0048
};

