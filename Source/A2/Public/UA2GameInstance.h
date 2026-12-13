// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/GameInstance.h"
#include "UObject/NoExportTypes.h"
#include "ConvexVolume.h"
#include "Engine/Scene.h"
#include "Camera/CameraTypes.h"
#include "UA2GameInstance.generated.h"

class APawn;
class UA2DataAssetSubsystem;
class UDataTable;
class ULevelEditorConfiguration;
class UMaterialInterface;
class UStaticMesh;

// shipping size 0xCC0
UCLASS(Blueprintable, BlueprintType, Transient)
class A2_API UA2GameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	// Non-reflected members (shipping offsets)
	FDelegateHandle SessionSubsystemDelegateHandle; // shipping +0x1C0
	// 0x1453ec500[22284] (name inferred): bound in Init to UA2SessionSubsystem::OnA2SessionJoinComplete via AddUObject. On success it
	// browses to the session's ConnectString (A2GameInstance.cpp:151).
	void HandleSessionJoinComplete(bool bWasSuccessful, const FA2SessionSearchResult& JoinedSession);
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UStaticMesh> KeypadButtonMesh; // 0x01C0
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UMaterialInterface> KeypadButtonOffMaterial; // 0x01C8
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UMaterialInterface> KeypadButtonOnMaterial; // 0x01D0
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UDataTable> CosmeticMeshMetadataTable; // 0x01D8
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UDataTable> CosmeticMaterialMetadataTable; // 0x01E0
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UDataTable> ItemCatalogMetadataTable; // 0x01E8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<APawn> LevelEditorPawn; // 0x01F0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<ULevelEditorConfiguration> LevelEditorConfiguration; // 0x01F8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString CurrentServerName; // 0x0200
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<UA2DataAssetSubsystem> DataAssetSubsystem; // 0x0210

	UFUNCTION(BlueprintPure, Category="A2")
	float ComputeSphereScreenRadiusSquared(const FVector& SphereOrigin, const float SphereRadius) const; // thunk 0x145319270
	UFUNCTION(BlueprintPure, Category="A2")
	float ComputeSphereScreenSize(const FVector& SphereOrigin, const float SphereRadius) const; // thunk 0x145319360
	UFUNCTION(BlueprintPure, Category="A2")
	bool IsLocationInViewFrustum(const FVector& Location) const; // thunk 0x145319b60
	UFUNCTION(BlueprintPure, Category="A2")
	bool IsSphereInViewFrustum(const FVector& Center, float Radius) const; // thunk 0x145319c00

	UA2GameInstance();

	virtual void Init() override;
	virtual void Shutdown() override;
	virtual void StartGameInstance() override;
	virtual TSubclassOf<AGameModeBase> OverrideGameModeClass(TSubclassOf<AGameModeBase> GameModeClass, const FString& MapName, const FString& Options, const FString& Portal) const override;
	virtual void ReturnToMainMenu() override;

	FConvexVolume ViewFrustum; // shipping +0x210 (local view frustum cache used by the IsXInViewFrustum helpers)
	FVector ViewOrigin = FVector::ZeroVector; // shipping +0x410
	// Unnamed non-reflected members initialised by the ctor (0x14542f1d0); usage not identified yet, names are offsets.
	float UnknownFloat428 = 90.f; // shipping +0x428 (ctor 0x14542f1d0 stores 90.0f)
	uint8 Pad_042C[0x4] = {};
	// shipping +0x430..+0xC28: the local player camera manager's cached view (APlayerCameraManager::GetCameraCacheView, vtable +0x750),
	// copied every frame by 0x145438ad0 from UA2GameViewportClient::FinalizeViews. Layout matches FMinimalViewInfo exactly (Location +0x430,
	// Rotation +0x448, FOV +0x460, OrthoWidth +0x468, AspectRatio +0x484, the bitfield +0x490, PostProcessSettings +0x4A0, OffCenterProjectionOffset
	// +0xB90, PreviousViewTransform +0xBA0 (set flag +0xC00), CameraToViewTarget +0xC10). Name INFERRED.
	FMinimalViewInfo CachedCameraView;
	// 0x145438ad0: CachedCameraView = View (field-wise copy). Name INFERRED.
	void CacheCameraView(const FMinimalViewInfo& View);
	FMatrix ProjectionMatrix = FMatrix::Identity; // shipping +0xC30
};
