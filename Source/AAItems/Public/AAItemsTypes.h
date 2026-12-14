// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "GameplayTagContainer.h"
#include "UObject/NoExportTypes.h"
#include "AAItemsTypes.generated.h"

class AActor;
class UMaterialInterface;
class UObject;
class USkinnedAsset;
class UStaticMesh;
class UTexture2D;
class UTexture2DArray;

UENUM(BlueprintType)
enum class EA2CatalogItemCategory : uint8
{
	Generic = 0,
	Cosmetic = 1,
	Bundle = 2,
	Metagame = 3,
	Count = 4,
};

UENUM(BlueprintType)
enum class EA2ItemFlag : uint8
{
	NoFlags = 0,
	AllowMultiple = 1,
	NeedsPhysics = 2,
	Wieldable = 4,
	DoNotSaveToPersistentData = 8,
};

UENUM(BlueprintType)
enum class EA2ItemSlot : uint8
{
	Chassis = 0,
	ChassisColorPrimary = 1,
	ChassisColorSecondary = 2,
	ChassisPattern = 3,
	ChassisEyes = 4,
	HeartballColor = 5,
	HeartballPattern = 6,
	ColorPalette = 7,
	ColorPreset = 8,
	Head = 9,
	Face = 10,
	BackLeft = 11,
	BackRight = 12,
	LeftForearm = 13,
	RightForearm = 14,
	LeftHand = 15,
	RightHand = 16,
	Badge = 17,
	PreferredTeam = 18,
	CurrentTeam = 19,
	LeftShoulder = 20,
	RightShoulder = 21,
	LeftForearmTool = 22,
	RightForearmTool = 23,
	Count = 24,
};

UENUM(BlueprintType)
enum class EA2ItemType : uint8
{
	Generic = 0,
	Color = 1,
	ColorPalette = 2,
	ColorPreset = 3,
	ChassisType = 4,
	ChassisPattern = 5,
	ChassisEyes = 6,
	HeartballPattern = 7,
	Wearable = 8,
	Badge = 9,
	Team = 10,
	Bundle = 11,
	Metagame = 12,
	Count = 13,
};

UENUM(BlueprintType)
enum class EA2WearableItemFlag : uint8
{
	NoFlags = 0,
};

// size 0x10
USTRUCT(BlueprintType)
struct AAITEMS_API FA2MetadataTableRowBase : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FName Id; // 0x0008
};

// size 0x88
USTRUCT(BlueprintType)
struct AAITEMS_API FA2DisplayableItemMetadata : public FA2MetadataTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSoftObjectPtr<UTexture2D> Icon; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSoftObjectPtr<UTexture2D> SmallIcon; // 0x0038
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSoftObjectPtr<UMaterialInterface> DisplayMaterial; // 0x0060
};

// size 0x20
USTRUCT(BlueprintType)
struct AAITEMS_API FA2ItemMetadataTableRowReference
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FDataTableRowHandle TableRowHandle; // 0x0000
};

// size 0xB8
USTRUCT(BlueprintType)
struct AAITEMS_API FA2CatalogItemMetadata : public FA2DisplayableItemMetadata
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EA2CatalogItemCategory ItemCategory = EA2CatalogItemCategory::Generic; // 0x0088
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FA2ItemMetadataTableRowReference ItemMetadataHandle; // 0x0090
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bPrivate = false; // 0x00B0
};

// size 0x58
USTRUCT(BlueprintType)
struct AAITEMS_API FA2ItemMetadataBase : public FA2MetadataTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FString DisplayName; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EA2ItemType ItemType = EA2ItemType::Generic; // 0x0020
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 Flags = 0; // 0x0024
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FGameplayTagContainer GameplayTagContainer; // 0x0028
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<FA2ItemMetadataTableRowReference> LinkedItems; // 0x0048
};

// size 0x30
USTRUCT(BlueprintType)
struct AAITEMS_API FA2ItemTextureArrayEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSoftObjectPtr<UTexture2DArray> TextureArray; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 TextureIndex = 0; // 0x0028
};

// size 0x88
USTRUCT(BlueprintType)
struct AAITEMS_API FA2ItemBadgeMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()
	/** 0x1446b1300: sets the base ItemType. */
	FA2ItemBadgeMetadata() { ItemType = EA2ItemType::Badge; }

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FA2ItemTextureArrayEntry TextureArrayEntry; // 0x0058
};

// size 0x88
USTRUCT(BlueprintType)
struct AAITEMS_API FA2ItemChassisEyesMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()
	/** 0x1446b1380: sets the base ItemType. */
	FA2ItemChassisEyesMetadata() { ItemType = EA2ItemType::ChassisEyes; }

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FA2ItemTextureArrayEntry TextureArrayEntry; // 0x0058
};

// size 0xD0
USTRUCT(BlueprintType)
struct AAITEMS_API FA2ItemChassisMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()
	/** 0x1446b1400: sets the base ItemType. */
	FA2ItemChassisMetadata() { ItemType = EA2ItemType::ChassisType; }

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSoftObjectPtr<USkinnedAsset> FirstPersonMesh; // 0x0058
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSoftObjectPtr<USkinnedAsset> ThirdPersonMesh; // 0x0080
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<UMaterialInterface> PrimaryMaterial; // 0x00A8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<UMaterialInterface> FadeMaterial; // 0x00B0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FName AnimAssetName; // 0x00B8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<float> LODDistances; // 0x00C0
};

// size 0x88
USTRUCT(BlueprintType)
struct AAITEMS_API FA2ItemChassisPatternMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()
	/** 0x1446b1510: sets the base ItemType. */
	FA2ItemChassisPatternMetadata() { ItemType = EA2ItemType::ChassisPattern; }

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FA2ItemTextureArrayEntry TextureArrayEntry; // 0x0058
};

// size 0x68
USTRUCT(BlueprintType)
struct AAITEMS_API FA2ItemColorMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()
	/** 0x1446af720: sets the base ItemType. */
	FA2ItemColorMetadata() { ItemType = EA2ItemType::Color; }

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor Color = FLinearColor(1.f, 1.f, 1.f, 1.f); // 0x0058
};

// size 0x68
USTRUCT(BlueprintType)
struct AAITEMS_API FA2ItemColorPaletteMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()
	/** 0x1446af860: sets the base ItemType. */
	FA2ItemColorPaletteMetadata() { ItemType = EA2ItemType::ColorPalette; }

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<FA2ItemMetadataTableRowReference> ColorPalette; // 0x0058
};

// size 0x98
USTRUCT(BlueprintType)
struct AAITEMS_API FA2ItemColorPresetMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()
	/** 0x1446af990: sets the base ItemType. */
	FA2ItemColorPresetMetadata() { ItemType = EA2ItemType::ColorPreset; }

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor PrimaryColor = FLinearColor(1.f, 1.f, 1.f, 1.f); // 0x0058
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor SecondaryColor = FLinearColor(1.f, 1.f, 1.f, 1.f); // 0x0068
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor TertiaryColor = FLinearColor(1.f, 1.f, 1.f, 1.f); // 0x0078
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor EmissiveColor = FLinearColor(0.f, 1.f, 0.98400003f, 1.f); // 0x0088 (0x3f7be76d)
};

// size 0x88
USTRUCT(BlueprintType)
struct AAITEMS_API FA2ItemHeartballPatternMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()
	/** 0x1446b1590: sets the base ItemType. */
	FA2ItemHeartballPatternMetadata() { ItemType = EA2ItemType::HeartballPattern; }

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FA2ItemTextureArrayEntry TextureArrayEntry; // 0x0058
};

// size 0x58
USTRUCT(BlueprintType)
struct AAITEMS_API FA2ItemState
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FName ItemId; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString DisplayName; // 0x0008
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 Count = 0; // 0x0018
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bDefaultSet = false; // 0x001C
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bIsEquipped = false; // 0x001D
	UPROPERTY(BlueprintReadOnly, Category="A2")
	EA2ItemType ItemType = EA2ItemType::Generic; // 0x001E
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<EA2ItemSlot> SupportedSlots; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<FName> LinkedItemIds; // 0x0030
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 ItemFlags = 0; // 0x0040
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TSubclassOf<AActor> WieldableBehavior; // 0x0048
	UPROPERTY()
	TObjectPtr<UObject> InitContext; // 0x0050
};

// size 0xC8
USTRUCT(BlueprintType)
struct AAITEMS_API FA2ItemTeamMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()
	/** 0x1446b1610: sets the base ItemType. */
	FA2ItemTeamMetadata() { ItemType = EA2ItemType::Team; }

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor PrimaryColor = FLinearColor(1.f, 1.f, 1.f, 1.f); // 0x0058
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor SecondaryColor = FLinearColor(1.f, 1.f, 1.f, 1.f); // 0x0068
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor TertiaryColor = FLinearColor(1.f, 1.f, 1.f, 1.f); // 0x0078
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FA2ItemTextureArrayEntry TextureArrayEntry; // 0x0088
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FString TeamName; // 0x00B8
};

// size 0xE0
USTRUCT(BlueprintType)
struct AAITEMS_API FA2ItemWearableMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()
	/** 0x1446b16e0: sets the base ItemType. */
	FA2ItemWearableMetadata() { ItemType = EA2ItemType::Wearable; }

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSoftObjectPtr<UStaticMesh> FirstPersonMesh; // 0x0058
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSoftObjectPtr<UStaticMesh> ThirdPersonMesh; // 0x0080
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<UMaterialInterface> PrimaryMaterial; // 0x00A8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<UMaterialInterface> FadeMaterial; // 0x00B0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float MaxRenderDistanceInMeters = 40.f; // 0x00B8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bInheritChassisColor = false; // 0x00BC
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<FA2ItemMetadataTableRowReference> ItemSlotMetadata; // 0x00C0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EA2ItemSlot DefaultEquippedSlot = EA2ItemSlot::Count; // 0x00D0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSubclassOf<AActor> WieldableBehavior; // 0x00D8
};

// size 0x68
USTRUCT(BlueprintType)
struct AAITEMS_API FA2ItemWearableSlotToSocket : public FA2ItemMetadataBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EA2ItemSlot ItemSlot = EA2ItemSlot::Head; // 0x0058
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FName SocketName; // 0x005C
};

// size 0x68
USTRUCT(BlueprintType)
struct AAITEMS_API FA2OnlineBundleMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()
	/** 0x1446b0500: sets the base ItemType. */
	FA2OnlineBundleMetadata() { ItemType = EA2ItemType::Bundle; }

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<FA2ItemMetadataTableRowReference> CatalogItems; // 0x0058
};

