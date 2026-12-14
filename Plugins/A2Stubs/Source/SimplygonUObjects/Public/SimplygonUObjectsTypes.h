// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "SimplygonUObjectsTypes.generated.h"

class UMaterialInterface;
class USimplygonMaterialCaster;

UENUM(BlueprintType)
enum class EAttributeTessellationDensityMode : uint8
{
	RelativeArea = 0,
	AbsoluteArea = 1,
	RelativeLength = 2,
	AbsoluteLength = 3,
	UserDefined = 4,
	OnScreenSize = 5,
};

UENUM(BlueprintType)
enum class EBillboardMode : uint8
{
	OuterShell = 0,
	Foliage = 1,
};

UENUM(BlueprintType)
enum class EBoneReductionTargetStopCondition : uint8
{
	Any = 0,
	All = 1,
};

UENUM(BlueprintType)
enum class EChartAggregatorMode : uint8
{
	TextureSizeProportions = 0,
	SurfaceArea = 1,
	OriginalPixelDensity = 2,
	UVSizeProportions = 3,
};

UENUM(BlueprintType)
enum class EComputeVisibilityMode : uint8
{
	DirectX = 0,
	Software = 1,
};

UENUM(BlueprintType)
enum class EDataCreationPreferences : uint8
{
	OnlyUseOriginalData = 0,
	PreferOriginalData = 1,
	PreferOptimizedResult = 2,
};

UENUM(BlueprintType)
enum class EDitherType : uint8
{
	NoDither = 0,
	FloydSteinberg = 1,
	JarvisJudiceNinke = 2,
	Sierra = 3,
};

UENUM(BlueprintType)
enum class EFillMode : uint8
{
	Interpolate = 0,
	NearestNeighbor = 1,
	NoFill = 2,
};

UENUM(BlueprintType)
enum class EFlipBackfacingMode : uint8
{
	PixelNormal = 0,
	FaceNormal = 1,
};

UENUM(BlueprintType)
enum class EGeometryDataFieldType : uint8
{
	Coords = 0,
	TexCoords = 1,
	Normals = 2,
	Tangents = 3,
	Bitangents = 4,
	Colors = 5,
	TriangleIds = 6,
	MaterialIds = 7,
	VertexIds = 8,
	UserVertexField = 9,
	UserCornerField = 10,
	UserTriangleField = 11,
	CustomField = 12,
};

UENUM(BlueprintType)
enum class EHemisphereUpVector : uint8
{
	PositiveX = 0,
	NegativeX = 1,
	PositiveY = 2,
	NegativeY = 3,
	PositiveZ = 4,
	NegativeZ = 5,
};

UENUM(BlueprintType)
enum class EHoleFilling : uint8
{
	Disabled = 0,
	Low = 1,
	Medium = 2,
	High = 3,
};

UENUM(BlueprintType)
enum class EImportComponent : uint8
{
	StaticMeshComponent = 0,
	InstancedStaticMeshComponent = 1,
};

UENUM(BlueprintType)
enum class ELODDistanceCalulationMethod : uint8
{
	Default = 0,
	ManualDistance = 1,
	ManualScreenSize = 2,
};

UENUM(BlueprintType)
enum class EOpacityChannelComponent : uint8
{
	Red = 0,
	Green = 1,
	Blue = 2,
	Alpha = 3,
};

UENUM(BlueprintType)
enum class EOutputColorSpace : uint8
{
	Undefined = 0,
	Linear = 1,
	sRGB = 2,
};

UENUM(BlueprintType)
enum class EOutputDDSCompressionType : uint8
{
	NoCompression = 255,
	BC1 = 0,
	BC2 = 1,
	BC3 = 2,
	BC4 = 3,
	BC5 = 4,
};

UENUM(BlueprintType)
enum class EOutputImageFileFormat : uint8
{
	BMP = 0,
	DDS = 1,
	JPEG = 2,
	PNG = 3,
	TGA = 4,
	TIFF = 5,
	EXR = 8,
};

UENUM(BlueprintType)
enum class EOutputOpacityType : uint8
{
	Opacity = 0,
	Transparency = 1,
};

UENUM(BlueprintType)
enum class EOutputPixelFormat : uint8
{
	R8G8B8A8 = 0,
	R8G8B8 = 1,
	R8 = 2,
	R16G16B16A16 = 3,
	R16G16B16 = 4,
	R16 = 5,
	R32G32B32A32F = 6,
};

UENUM(BlueprintType)
enum class EPartRemoverThresholdType : uint8
{
	PhysicalSize = 0,
	OnScreenSize = 1,
	PercentageOfSceneDiameter = 2,
};

UENUM(BlueprintType)
enum class EPipelineClass : uint8
{
	Invalid = 0,
	ReductionPipeline = 1,
	RemeshingPipeline = 2,
	AggregationPipeline = 3,
	BillboardCloudPipeline = 4,
	BillboardCloudVegetationPipeline = 5,
	FlipbookPipeline = 6,
	ImpostorFromSingleViewPipeline = 7,
	HighDensityMeshReductionPipeline = 8,
};

UENUM(BlueprintType)
enum class EReductionHeuristics : uint8
{
	Fast = 0,
	Consistent = 1,
};

UENUM(BlueprintType)
enum class EReductionPerformanceMode : uint8
{
	AllFeatures = 0,
	HighPerformance = 1,
};

UENUM(BlueprintType)
enum class EReductionTargetStopCondition : uint8
{
	Any = 0,
	All = 1,
};

UENUM(BlueprintType)
enum class ERemeshingMode : uint8
{
	Outside = 0,
	Inside = 1,
	Manual = 2,
};

UENUM(BlueprintType)
enum class ERemeshingTarget : uint8
{
	OnScreenSize = 0,
	MaxDeviation = 1,
};

UENUM(BlueprintType)
enum class ESeparateOverlappingChartsMode : uint8
{
	Disabled = 0,
	Enabled = 1,
	Auto = 2,
};

UENUM(BlueprintType)
enum class EShaderCodeInputMode : uint8
{
	Source = 0,
	Binary = 1,
};

UENUM(BlueprintType)
enum class ESimplygonMetaTagType : uint8
{
	None = 0,
	Process = 1,
	Occluder = 2,
	ClippingGeometry = 3,
	GeometryCameraPath = 4,
	ExcludeFromImposterGeneration = 5,
};

UENUM(BlueprintType)
enum class EStopCondition : uint8
{
	Any = 0,
	All = 1,
};

UENUM(BlueprintType)
enum class ESurfaceAreaScale : uint8
{
	LargestInstance = 0,
	SmallestInstance = 1,
	Average = 2,
};

UENUM(BlueprintType)
enum class ESurfaceTransferMode : uint8
{
	Fast = 0,
	Accurate = 1,
};

UENUM(BlueprintType)
enum class ESymmetryAxis : uint8
{
	X = 0,
	Y = 1,
	Z = 2,
};

UENUM(BlueprintType)
enum class ETangentCalculatorType : uint8
{
	OrthonormalRightHanded = 0,
	Autodesk3dsMax = 1,
	OrthonormalLeftHanded = 2,
	MikkTSpace = 3,
	ImplicitOrthonormalRightHandedCompatible = 4,
};

UENUM(BlueprintType)
enum class ETexCoordGeneratorType : uint8
{
	Parameterizer = 0,
	ChartAggregator = 1,
};

UENUM(BlueprintType)
enum class ETransformationSpace : uint8
{
	Global = 0,
	Local = 1,
	Tangent = 2,
	View = 3,
};

UENUM(BlueprintType)
enum class EVisibilityCameraMode : uint8
{
	Manual = 0,
	Sphere = 1,
	Hemisphere = 2,
};

UENUM(BlueprintType)
enum class EWeightsFromColorComponent : uint8
{
	Red = 0,
	Green = 1,
	Blue = 2,
	Alpha = 3,
};

UENUM(BlueprintType)
enum class EWeightsFromColorMode : uint8
{
	Standard = 0,
	High = 1,
	Low = 2,
};

UENUM(BlueprintType)
enum class EWorldPartitionFoliageMode : uint8
{
	Instancing = 0,
	Grouping = 1,
};

// size 0x30
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FAggregationSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 MergeGeometries : 1; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 EnableGeometryCulling : 1 = 0; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float GeometryCullingPrecision = 0.f; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 SubdivideGeometryBasedOnUVTiles : 1; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 SubdivisionTileSize = 0; // 0x000C
	UPROPERTY()
	int32 ProcessSelectionSetID = 0; // 0x0010
	UPROPERTY()
	FString ProcessSelectionSetName; // 0x0018
	UPROPERTY()
	uint8 KeepUnprocessedSceneMeshes : 1; // 0x0028
};

// size 0x20
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FAttributeTessellationSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 EnableAttributeTessellation : 1; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EAttributeTessellationDensityMode AttributeTessellationDensityMode = (EAttributeTessellationDensityMode)0; // 0x0001
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	ETransformationSpace TransformationSpace = (ETransformationSpace)0; // 0x0002
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float MaxAreaOfTessellatedValue = 0.f; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float MaxLengthOfTessellatedValue = 0.f; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 OnScreenSize = 0; // 0x000C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 OnlyAllowOneLevelOfDifference : 1; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 MinTessellationLevel = 0; // 0x0014
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 MaxTessellationLevel = 0; // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 MaxTotalValuesCount = 0; // 0x001C
};

// size 0x30
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FGenerateLightmapTexCoordSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 GenerateLightmapTexCoord : 1; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 LightmapTexCoordLevel = 0; // 0x0004
	UPROPERTY()
	FString LightmapTexCoordName; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EChartAggregatorMode ChartAggregatorMode = (EChartAggregatorMode)0; // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 TextureWidth = 0; // 0x001C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 TextureHeight = 0; // 0x0020
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 GutterSpace = 0; // 0x0024
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 SourceTexCoordLevel = 0; // 0x0028
};

// size 0x30
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FGeometryCullingSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 UseClippingPlanes : 1; // 0x0000
	UPROPERTY()
	int32 ClippingPlaneSelectionSetID = 0; // 0x0004
	UPROPERTY()
	FString ClippingPlaneSelectionSetName; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 UseClippingGeometry : 1; // 0x0018
	UPROPERTY()
	int32 ClippingGeometrySelectionSetID = 0; // 0x001C
	UPROPERTY()
	FString ClippingGeometrySelectionSetName; // 0x0020
};

// size 0x38
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FChartAggregatorSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EChartAggregatorMode ChartAggregatorMode = (EChartAggregatorMode)0; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	ESurfaceAreaScale SurfaceAreaScale = (ESurfaceAreaScale)0; // 0x0001
	UPROPERTY()
	int32 OriginalTexCoordLevel = 0; // 0x0004
	UPROPERTY()
	FString OriginalTexCoordName; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 SeparateOverlappingCharts : 1; // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 SplitMirroredCharts : 1 = 0; // 0x0018
	UPROPERTY()
	FString OriginalChartProportionsChannel; // 0x0020
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 LockUVRotation : 1; // 0x0030
};

// size 0x4
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FInputMaterialSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 MaterialMapping = 0; // 0x0000
};

// size 0x10
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FOutputMaterialSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 TextureWidth = 0; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 TextureHeight = 0; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 MultisamplingLevel = 0; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 GutterSpace = 0; // 0x000C
};

// size 0x8
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FParameterizerSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float MaxStretch = 0.f; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float LargeChartsImportance = 0.f; // 0x0004
};

// size 0x98
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FMappingImageSettings
{
	GENERATED_BODY()

	UPROPERTY()
	uint8 GenerateMappingImage : 1; // 0x0000
	UPROPERTY()
	uint8 GenerateTexCoords : 1 = 0; // 0x0000
	UPROPERTY()
	uint8 GenerateTangents : 1 = 0; // 0x0000
	UPROPERTY()
	uint8 ReplaceMappingImages : 1 = 0; // 0x0000
	UPROPERTY()
	uint8 UseFullRetexturing : 1 = 0; // 0x0000
	UPROPERTY()
	uint8 ApplyNewMaterialIds : 1 = 0; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 UseAutomaticTextureSize : 1 = 0; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float AutomaticTextureSizeMultiplier = 0.f; // 0x0004
	UPROPERTY()
	uint8 ForcePower2Texture : 1; // 0x0008
	UPROPERTY()
	uint8 OnlyParameterizeInvalidUVs : 1 = 0; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 AllowTransparencyMapping : 1 = 0; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 MaximumLayers = 0; // 0x000C
	UPROPERTY()
	int32 TexCoordLevel = 0; // 0x0010
	UPROPERTY()
	FString TexCoordName; // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	ETexCoordGeneratorType TexCoordGeneratorType = (ETexCoordGeneratorType)0; // 0x0028
	UPROPERTY()
	ETangentCalculatorType TangentCalculatorType = (ETangentCalculatorType)0; // 0x0029
	UPROPERTY()
	uint8 OverrideTangentCalculator : 1; // 0x002A
	UPROPERTY()
	int32 OutputMaterialCount = 0; // 0x002C
	UPROPERTY()
	uint8 TangentCalculatorInvertV : 1; // 0x0030
	UPROPERTY()
	int32 InputMaterialCount = 0; // 0x0034
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FChartAggregatorSettings ChartAggregatorSettings; // 0x0038
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FParameterizerSettings ParameterizerSettings; // 0x0070
	UPROPERTY()
	TArray<FInputMaterialSettings> InputMaterialSettings; // 0x0078
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TArray<FOutputMaterialSettings> OutputMaterialSettings; // 0x0088
};

// size 0x18
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FSimplygonPipelineSettings
{
	GENERATED_BODY()

};

// size 0x28
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FVertexWeightSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 UseVertexWeightsInReducer : 1; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 UseVertexWeightsInTexcoordGenerator : 1 = 0; // 0x0000
	UPROPERTY()
	int32 WeightsFromColorLevel = 0; // 0x0004
	UPROPERTY()
	FString WeightsFromColorName; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EWeightsFromColorComponent WeightsFromColorComponent = (EWeightsFromColorComponent)0; // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float WeightsFromColorMultiplier = 0.f; // 0x001C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EWeightsFromColorMode WeightsFromColorMode = (EWeightsFromColorMode)0; // 0x0020
};

// size 0x58
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FVisibilitySettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EVisibilityCameraMode VisibilityCameraMode = (EVisibilityCameraMode)0; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EHemisphereUpVector HemisphereUpVector = (EHemisphereUpVector)0; // 0x0001
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float HemisphereCoverageAngle = 0.f; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 HemisphereFidelity = 0; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 SphereFidelity = 0; // 0x000C
	UPROPERTY()
	int32 CameraSelectionSetID = 0; // 0x0010
	UPROPERTY()
	FString CameraSelectionSetName; // 0x0018
	UPROPERTY()
	int32 OccluderSelectionSetID = 0; // 0x0028
	UPROPERTY()
	FString OccluderSelectionSetName; // 0x0030
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 RemoveTrianglesNotOccludingOtherTriangles : 1; // 0x0040
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float FillNonVisibleAreaThreshold = 0.f; // 0x0044
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 ForceVisibilityCalculation : 1; // 0x0048
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 ConservativeMode : 1 = 0; // 0x0048
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 CullOccludedGeometry : 1 = 0; // 0x0048
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float VisibilityWeightsPower = 0.f; // 0x004C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 UseVisibilityWeightsInTexcoordGenerator : 1; // 0x0050
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 UseVisibilityWeightsInReducer : 1 = 0; // 0x0050
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 UseBackfaceCulling : 1 = 0; // 0x0050
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EComputeVisibilityMode ComputeVisibilityMode = (EComputeVisibilityMode)0; // 0x0051
};

// size 0x1F0
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FAggregationPipelineSettings : public FSimplygonPipelineSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FAggregationSettings AggregationSettings; // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVisibilitySettings VisibilitySettings; // 0x0048
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FGeometryCullingSettings GeometryCullingSettings; // 0x00A0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVertexWeightSettings VertexWeightSettings; // 0x00D0
	UPROPERTY()
	FAttributeTessellationSettings AttributeTessellationSettings; // 0x00F8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FMappingImageSettings MappingImageSettings; // 0x0118
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FGenerateLightmapTexCoordSettings GenerateLightmapTexCoordSettings; // 0x01B0
	UPROPERTY(EditAnywhere, Category="A2")
	TArray<TObjectPtr<USimplygonMaterialCaster>> MaterialPropertyCasters; // 0x01E0
};

// size 0x40
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FAmbientOcclusionCasterSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FString MaterialChannel; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FString OpacityChannel; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EOpacityChannelComponent OpacityChannelComponent = (EOpacityChannelComponent)0; // 0x0020
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EDitherType DitherType = (EDitherType)0; // 0x0021
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EFillMode FillMode = (EFillMode)0; // 0x0022
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 Dilation = 0; // 0x0024
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 UseMultisampling : 1; // 0x0028
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EOutputPixelFormat OutputPixelFormat = (EOutputPixelFormat)0; // 0x0029
	UPROPERTY()
	EOutputImageFileFormat OutputImageFileFormat = (EOutputImageFileFormat)0; // 0x002A
	UPROPERTY()
	EOutputDDSCompressionType OutputDDSCompressionType = (EOutputDDSCompressionType)0; // 0x002B
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 RaysPerPixel = 0; // 0x002C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float OcclusionFalloff = 0.f; // 0x0030
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float OcclusionMultiplier = 0.f; // 0x0034
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 UseSimpleOcclusionMode : 1; // 0x0038
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 FlipBackfacingNormals : 1 = 0; // 0x0038
};

// size 0x18
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FFoliageSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 MaintainLeafConnections : 1; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 SeparateTrunkAndFoliage : 1 = 0; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float SeparateFoliageTriangleRatio = 0.f; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 SeparateFoliageTriangleThreshold = 0; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float SeparateFoliageAreaThreshold = 0.f; // 0x000C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float SeparateFoliageSizeThreshold = 0.f; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float TrunkReductionRatio = 0.f; // 0x0014
};

// size 0x60
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FBillboardCloudSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EBillboardMode BillboardMode = (EBillboardMode)0; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float BillboardDensity = 0.f; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 MaxPlaneCount = 0; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float GeometricComplexity = 0.f; // 0x000C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 FavorVerticalPlanes : 1; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float OpacityCutoff = 0.f; // 0x0014
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FString OpacityChannel; // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EOpacityChannelComponent OpacityChannelComponent = (EOpacityChannelComponent)0; // 0x0028
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 TwoSided : 1; // 0x0029
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 UseVisibilityWeights : 1 = 0; // 0x0029
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector UpVector = FVector(ForceInit); // 0x0030
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FFoliageSettings FoliageSettings; // 0x0048
};

// size 0x140
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FBillboardCloudPipelineSettings : public FSimplygonPipelineSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FBillboardCloudSettings BillboardCloudSettings; // 0x0018
	UPROPERTY()
	FAttributeTessellationSettings AttributeTessellationSettings; // 0x0078
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FMappingImageSettings MappingImageSettings; // 0x0098
	UPROPERTY(EditAnywhere, Category="A2")
	TArray<TObjectPtr<USimplygonMaterialCaster>> MaterialPropertyCasters; // 0x0130
};

// size 0x140
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FBillboardCloudVegetationPipelineSettings : public FSimplygonPipelineSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FBillboardCloudSettings BillboardCloudSettings; // 0x0018
	UPROPERTY()
	FAttributeTessellationSettings AttributeTessellationSettings; // 0x0078
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FMappingImageSettings MappingImageSettings; // 0x0098
	UPROPERTY(EditAnywhere, Category="A2")
	TArray<TObjectPtr<USimplygonMaterialCaster>> MaterialPropertyCasters; // 0x0130
};

// size 0x58
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FBoneSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 UseBoneReducer : 1; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 BoneReductionTargetBoneRatioEnabled : 1 = 0; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float BoneReductionTargetBoneRatio = 0.f; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 BoneReductionTargetBoneCountEnabled : 1; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 BoneReductionTargetBoneCount = 0; // 0x000C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 BoneReductionTargetMaxDeviationEnabled : 1; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float BoneReductionTargetMaxDeviation = 0.f; // 0x0014
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 BoneReductionTargetOnScreenSizeEnabled : 1; // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 BoneReductionTargetOnScreenSize = 0; // 0x001C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EBoneReductionTargetStopCondition BoneReductionTargetStopCondition = (EBoneReductionTargetStopCondition)0; // 0x0020
	UPROPERTY()
	uint8 RemoveUnusedBones : 1; // 0x0021
	UPROPERTY()
	int32 LockBoneSelectionSetID = 0; // 0x0024
	UPROPERTY()
	FString LockBoneSelectionSetName; // 0x0028
	UPROPERTY()
	int32 RemoveBoneSelectionSetID = 0; // 0x0038
	UPROPERTY()
	FString RemoveBoneSelectionSetName; // 0x0040
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 LimitBonesPerVertex : 1; // 0x0050
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 MaxBonePerVertex = 0; // 0x0054
};

// size 0x30
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FColorCasterSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FString MaterialChannel; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FString OpacityChannel; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EOpacityChannelComponent OpacityChannelComponent = (EOpacityChannelComponent)0; // 0x0020
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EDitherType DitherType = (EDitherType)0; // 0x0021
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EFillMode FillMode = (EFillMode)0; // 0x0022
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 Dilation = 0; // 0x0024
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 UseMultisampling : 1; // 0x0028
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EOutputPixelFormat OutputPixelFormat = (EOutputPixelFormat)0; // 0x0029
	UPROPERTY()
	EOutputImageFileFormat OutputImageFileFormat = (EOutputImageFileFormat)0; // 0x002A
	UPROPERTY()
	EOutputDDSCompressionType OutputDDSCompressionType = (EOutputDDSCompressionType)0; // 0x002B
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 OutputSRGB : 1; // 0x002C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 BakeOpacityInAlpha : 1 = 0; // 0x002C
	UPROPERTY()
	uint8 SkipCastingIfNoInputChannel : 1 = 0; // 0x002C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EOutputOpacityType OutputOpacityType = (EOutputOpacityType)0; // 0x002D
};

// size 0x38
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FComputeCasterSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FString MaterialChannel; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FString OpacityChannel; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EOpacityChannelComponent OpacityChannelComponent = (EOpacityChannelComponent)0; // 0x0020
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EDitherType DitherType = (EDitherType)0; // 0x0021
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EFillMode FillMode = (EFillMode)0; // 0x0022
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 Dilation = 0; // 0x0024
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 UseMultisampling : 1; // 0x0028
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EOutputPixelFormat OutputPixelFormat = (EOutputPixelFormat)0; // 0x0029
	UPROPERTY()
	EOutputImageFileFormat OutputImageFileFormat = (EOutputImageFileFormat)0; // 0x002A
	UPROPERTY()
	EOutputDDSCompressionType OutputDDSCompressionType = (EOutputDDSCompressionType)0; // 0x002B
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EOutputColorSpace OutputColorSpace = (EOutputColorSpace)0; // 0x002C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 CastLayersFrontToBack : 1; // 0x002D
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 MaxCastLayers = 0; // 0x0030
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EShaderCodeInputMode ShaderCodeInputMode = (EShaderCodeInputMode)0; // 0x0034
};

// size 0x38
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FDisplacementCasterSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FString MaterialChannel; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FString OpacityChannel; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EOpacityChannelComponent OpacityChannelComponent = (EOpacityChannelComponent)0; // 0x0020
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EDitherType DitherType = (EDitherType)0; // 0x0021
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EFillMode FillMode = (EFillMode)0; // 0x0022
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 Dilation = 0; // 0x0024
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 UseMultisampling : 1; // 0x0028
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EOutputPixelFormat OutputPixelFormat = (EOutputPixelFormat)0; // 0x0029
	UPROPERTY()
	EOutputImageFileFormat OutputImageFileFormat = (EOutputImageFileFormat)0; // 0x002A
	UPROPERTY()
	EOutputDDSCompressionType OutputDDSCompressionType = (EOutputDDSCompressionType)0; // 0x002B
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float DistanceScaling = 0.f; // 0x002C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 GenerateScalarDisplacement : 1; // 0x0030
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 OutputToTessellatedAttributes : 1 = 0; // 0x0030
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 GenerateTangentSpaceDisplacement : 1 = 0; // 0x0030
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 NormalMapTexCoordLevel = 0; // 0x0034
};

// size 0x50
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FFlipbookSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 NumberOfViews = 0; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector ViewDirection = FVector(ForceInit); // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector UpVector = FVector(ForceInit); // 0x0020
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 NumberOfColumns = 0; // 0x0038
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 NumberOfRows = 0; // 0x003C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 FlipRowColumnOrder : 1; // 0x0040
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 OverrideFlipbookTextureWidth = 0; // 0x0044
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 PivotAroundOrigin : 1; // 0x0048
};

// size 0x130
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FFlipbookPipelineSettings : public FSimplygonPipelineSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FFlipbookSettings FlipbookSettings; // 0x0018
	UPROPERTY()
	FAttributeTessellationSettings AttributeTessellationSettings; // 0x0068
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FMappingImageSettings MappingImageSettings; // 0x0088
	UPROPERTY(EditAnywhere, Category="A2")
	TArray<TObjectPtr<USimplygonMaterialCaster>> MaterialPropertyCasters; // 0x0120
};

// size 0x80
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FGeometryDataCasterSettings
{
	GENERATED_BODY()

	UPROPERTY()
	FString MaterialChannel; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FString OpacityChannel; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EOpacityChannelComponent OpacityChannelComponent = (EOpacityChannelComponent)0; // 0x0020
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EDitherType DitherType = (EDitherType)0; // 0x0021
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EFillMode FillMode = (EFillMode)0; // 0x0022
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 Dilation = 0; // 0x0024
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 UseMultisampling : 1; // 0x0028
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EOutputPixelFormat OutputPixelFormat = (EOutputPixelFormat)0; // 0x0029
	UPROPERTY()
	EOutputImageFileFormat OutputImageFileFormat = (EOutputImageFileFormat)0; // 0x002A
	UPROPERTY()
	EOutputDDSCompressionType OutputDDSCompressionType = (EOutputDDSCompressionType)0; // 0x002B
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EGeometryDataFieldType GeometryDataFieldType = (EGeometryDataFieldType)0; // 0x002C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 GeometryDataFieldIndex = 0; // 0x0030
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 MappingLayerIndex = 0; // 0x0034
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector4 MappingInf; // 0x0040
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector4 MappingSup; // 0x0060
};

// size 0x28
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FHighDensityMeshReductionSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 OnScreenSizeEnabled : 1; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 OnScreenSize = 0; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 MaxDeviationEnabled : 1; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float MaxDeviation = 0.f; // 0x000C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EStopCondition StopCondition = (EStopCondition)0; // 0x0010
	UPROPERTY()
	FString ProcessSelectionSetName; // 0x0018
};

// size 0x40
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FHighDensityMeshReductionPipelineSettings : public FSimplygonPipelineSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FHighDensityMeshReductionSettings HighDensityMeshReductionSettings; // 0x0018
};

// size 0x60
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FImpostorFromSingleViewSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 UseTightFitting : 1; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float TightFittingDepthOffset = 0.f; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 TwoSided : 1; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector ViewDirection = FVector(ForceInit); // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float TexCoordPadding = 0.f; // 0x0028
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 UseOverrideCenterAndRadius : 1; // 0x002C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float OverrideRadius = 0.f; // 0x0030
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector OverrideCenter = FVector(ForceInit); // 0x0038
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float OverrideCenterX = 0.f; // 0x0050
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float OverrideCenterY = 0.f; // 0x0054
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float OverrideCenterZ = 0.f; // 0x0058
};

// size 0x140
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FImpostorFromSingleViewPipelineSettings : public FSimplygonPipelineSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FImpostorFromSingleViewSettings ImpostorFromSingleViewSettings; // 0x0018
	UPROPERTY()
	FAttributeTessellationSettings AttributeTessellationSettings; // 0x0078
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FMappingImageSettings MappingImageSettings; // 0x0098
	UPROPERTY(EditAnywhere, Category="A2")
	TArray<TObjectPtr<USimplygonMaterialCaster>> MaterialPropertyCasters; // 0x0130
};

// size 0x28
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FMaterialOutputSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TSoftObjectPtr<UMaterialInterface> ParentMaterialOverride; // 0x0000
};

// size 0xC
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FNormalCalculationSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 ReplaceNormals : 1; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 RepairInvalidNormals : 1 = 0; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float HardEdgeAngle = 0.f; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 ReplaceTangents : 1; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 ReorthogonalizeTangentSpace : 1 = 0; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 ScaleByArea : 1 = 0; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 ScaleByAngle : 1 = 0; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 SnapNormalsToFlatSurfaces : 1 = 0; // 0x0008
};

// size 0x30
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FNormalCasterSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FString MaterialChannel; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FString OpacityChannel; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EOpacityChannelComponent OpacityChannelComponent = (EOpacityChannelComponent)0; // 0x0020
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EDitherType DitherType = (EDitherType)0; // 0x0021
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EFillMode FillMode = (EFillMode)0; // 0x0022
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 Dilation = 0; // 0x0024
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 UseMultisampling : 1; // 0x0028
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EOutputPixelFormat OutputPixelFormat = (EOutputPixelFormat)0; // 0x0029
	UPROPERTY()
	EOutputImageFileFormat OutputImageFileFormat = (EOutputImageFileFormat)0; // 0x002A
	UPROPERTY()
	EOutputDDSCompressionType OutputDDSCompressionType = (EOutputDDSCompressionType)0; // 0x002B
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 FlipBackfacingNormals : 1; // 0x002C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EFlipBackfacingMode FlipBackfacingMode = (EFlipBackfacingMode)0; // 0x002D
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 GenerateTangentSpaceNormals : 1; // 0x002E
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 FlipGreen : 1 = 0; // 0x002E
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 CalculateBitangentPerFragment : 1 = 0; // 0x002E
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 NormalizeInterpolatedTangentSpace : 1 = 0; // 0x002E
};

// size 0x30
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FOpacityCasterSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FString MaterialChannel; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FString OpacityChannel; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EOpacityChannelComponent OpacityChannelComponent = (EOpacityChannelComponent)0; // 0x0020
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EDitherType DitherType = (EDitherType)0; // 0x0021
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EFillMode FillMode = (EFillMode)0; // 0x0022
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 Dilation = 0; // 0x0024
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 UseMultisampling : 1; // 0x0028
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EOutputPixelFormat OutputPixelFormat = (EOutputPixelFormat)0; // 0x0029
	UPROPERTY()
	EOutputImageFileFormat OutputImageFileFormat = (EOutputImageFileFormat)0; // 0x002A
	UPROPERTY()
	EOutputDDSCompressionType OutputDDSCompressionType = (EOutputDDSCompressionType)0; // 0x002B
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 OutputSRGB : 1; // 0x002C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 OutputToTessellatedAttributes : 1 = 0; // 0x002C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EOutputOpacityType OutputOpacityType = (EOutputOpacityType)0; // 0x002D
};

// size 0xC
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FPartRemoverSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EPartRemoverThresholdType PartRemoverThresholdType = (EPartRemoverThresholdType)0; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float Threshold = 0.f; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 UseSurfaceArea : 1; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 UseVertexLocks : 1 = 0; // 0x0008
};

// size 0x88
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FReductionSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 ReductionTargetTriangleRatioEnabled : 1; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float ReductionTargetTriangleRatio = 0.f; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 ReductionTargetTriangleCountEnabled : 1; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 ReductionTargetTriangleCount = 0; // 0x000C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 ReductionTargetMaxDeviationEnabled : 1; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float ReductionTargetMaxDeviation = 0.f; // 0x0014
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 ReductionTargetOnScreenSizeEnabled : 1; // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 ReductionTargetOnScreenSize = 0; // 0x001C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EReductionPerformanceMode ReductionPerformanceMode = (EReductionPerformanceMode)0; // 0x0020
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EReductionTargetStopCondition ReductionTargetStopCondition = (EReductionTargetStopCondition)0; // 0x0021
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EReductionHeuristics ReductionHeuristics = (EReductionHeuristics)0; // 0x0022
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float GeometryImportance = 0.f; // 0x0024
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float MaterialImportance = 0.f; // 0x0028
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float TextureImportance = 0.f; // 0x002C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float ShadingImportance = 0.f; // 0x0030
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float GroupImportance = 0.f; // 0x0034
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float VertexColorImportance = 0.f; // 0x0038
	UPROPERTY()
	float EdgeSetImportance = 0.f; // 0x003C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float SkinningImportance = 0.f; // 0x0040
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float OutwardMoveMultiplier = 0.f; // 0x0044
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float InwardMoveMultiplier = 0.f; // 0x0048
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 LimitMaxEdgeLength : 1; // 0x004C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float MaxEdgeLength = 0.f; // 0x0050
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 KeepSymmetry : 1; // 0x0054
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 UseSymmetryQuadRetriangulator : 1 = 0; // 0x0054
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 UseAutomaticSymmetryDetection : 1 = 0; // 0x0054
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float SymmetryDetectionTolerance = 0.f; // 0x0058
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	ESymmetryAxis SymmetryAxis = (ESymmetryAxis)0; // 0x005C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float SymmetryOffset = 0.f; // 0x0060
	UPROPERTY()
	uint8 CreateGeomorphGeometry : 1; // 0x0064
	UPROPERTY()
	uint8 GenerateGeomorphData : 1 = 0; // 0x0064
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EDataCreationPreferences DataCreationPreferences = (EDataCreationPreferences)0; // 0x0065
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 UseHighQualityNormalCalculation : 1; // 0x0066
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 LockGeometricBorder : 1 = 0; // 0x0066
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 MergeGeometries : 1 = 0; // 0x0066
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 AllowDegenerateTexCoords : 1 = 0; // 0x0066
	UPROPERTY()
	int32 ProcessSelectionSetID = 0; // 0x0068
	UPROPERTY()
	FString ProcessSelectionSetName; // 0x0070
	UPROPERTY()
	uint8 KeepUnprocessedSceneMeshes : 1; // 0x0080
	UPROPERTY()
	uint8 PreserveQuadFlags : 1 = 0; // 0x0080
};

// size 0x14
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FRepairSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 UseTJunctionRemover : 1; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float TJuncDist = 0.f; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 UseWelding : 1; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 WeldOnlyBorderVertices : 1 = 0; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 WeldOnlyWithinMaterial : 1 = 0; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 WeldOnlyWithinSceneNode : 1 = 0; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 WeldOnlyBetweenSceneNodes : 1 = 0; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float WeldDist = 0.f; // 0x000C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 ProgressivePasses = 0; // 0x0010
};

// size 0x270
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FReductionPipelineSettings : public FSimplygonPipelineSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FReductionSettings ReductionSettings; // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FRepairSettings RepairSettings; // 0x00A0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FNormalCalculationSettings NormalCalculationSettings; // 0x00B4
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVisibilitySettings VisibilitySettings; // 0x00C0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FBoneSettings BoneSettings; // 0x0118
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVertexWeightSettings VertexWeightSettings; // 0x0170
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FPartRemoverSettings PartRemoverSettings; // 0x0198
	UPROPERTY()
	FAttributeTessellationSettings AttributeTessellationSettings; // 0x01A4
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FMappingImageSettings MappingImageSettings; // 0x01C8
	UPROPERTY(EditAnywhere, Category="A2")
	TArray<TObjectPtr<USimplygonMaterialCaster>> MaterialPropertyCasters; // 0x0260
};

// size 0x58
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FRemeshingSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	ERemeshingTarget RemeshingTarget = (ERemeshingTarget)0; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 OnScreenSize = 0; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float MaxDeviation = 0.f; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 MaxDerivedOnScreenSize = 0; // 0x000C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	ERemeshingMode RemeshingMode = (ERemeshingMode)0; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EHoleFilling HoleFilling = (EHoleFilling)0; // 0x0011
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float RemeshingModeManualPositionX = 0.f; // 0x0014
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float RemeshingModeManualPositionY = 0.f; // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float RemeshingModeManualPositionZ = 0.f; // 0x001C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	ESurfaceTransferMode SurfaceTransferMode = (ESurfaceTransferMode)0; // 0x0020
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float HardEdgeAngle = 0.f; // 0x0024
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 TransferNormals : 1; // 0x0028
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 TransferColors : 1 = 0; // 0x0028
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 LimitMaxEdgeLength : 1 = 0; // 0x0028
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float MaxEdgeLength = 0.f; // 0x002C
	UPROPERTY()
	uint8 PopulateAttributeTessellationDisplacement : 1; // 0x0030
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float GeometricalAccuracy = 0.f; // 0x0034
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float TopologicalAccuracy = 0.f; // 0x0038
	UPROPERTY()
	int32 ProcessSelectionSetID = 0; // 0x003C
	UPROPERTY()
	FString ProcessSelectionSetName; // 0x0040
	UPROPERTY()
	uint8 KeepUnprocessedSceneMeshes : 1; // 0x0050
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 ForceSoftEdgesWithinTextureCharts : 1 = 0; // 0x0050
};

// size 0x218
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FRemeshingPipelineSettings : public FSimplygonPipelineSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FRemeshingSettings RemeshingSettings; // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FBoneSettings BoneSettings; // 0x0070
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FGeometryCullingSettings GeometryCullingSettings; // 0x00C8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVisibilitySettings VisibilitySettings; // 0x00F8
	UPROPERTY()
	FAttributeTessellationSettings AttributeTessellationSettings; // 0x0150
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FMappingImageSettings MappingImageSettings; // 0x0170
	UPROPERTY(EditAnywhere, Category="A2")
	TArray<TObjectPtr<USimplygonMaterialCaster>> MaterialPropertyCasters; // 0x0208
};

// size 0x48
USTRUCT(BlueprintType)
struct SIMPLYGONUOBJECTS_API FVertexColorCasterSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FString MaterialChannel; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FString OpacityChannel; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EOpacityChannelComponent OpacityChannelComponent = (EOpacityChannelComponent)0; // 0x0020
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EDitherType DitherType = (EDitherType)0; // 0x0021
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EFillMode FillMode = (EFillMode)0; // 0x0022
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 Dilation = 0; // 0x0024
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 UseMultisampling : 1; // 0x0028
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EOutputPixelFormat OutputPixelFormat = (EOutputPixelFormat)0; // 0x0029
	UPROPERTY()
	EOutputImageFileFormat OutputImageFileFormat = (EOutputImageFileFormat)0; // 0x002A
	UPROPERTY()
	EOutputDDSCompressionType OutputDDSCompressionType = (EOutputDDSCompressionType)0; // 0x002B
	UPROPERTY()
	int32 OutputColorLevel = 0; // 0x002C
	UPROPERTY()
	FString OutputColorName; // 0x0030
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float ColorSpaceEdgeThreshold = 0.f; // 0x0040
};

