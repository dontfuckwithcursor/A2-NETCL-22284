// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AA2WieldableToolBase.h"
#include "OnlineSubsystemMothershipTypes.h"
#include "UObject/NoExportTypes.h"
#include "AA2IntegrityTool.generated.h"

class AActor;
class USceneCaptureComponent2D;
class USceneComponent;
class UTextureRenderTarget2D;

// shipping size 0x340
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2IntegrityTool : public AA2WieldableToolBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> SceneComponent; // 0x02C8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneCaptureComponent2D> SceneCaptureComponent2D; // 0x02D0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	float AutoCaptureTimer = 0.f; // 0x02D8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float AutoCaptureDelay = 0.f; // 0x02DC
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TMap<FName, EA2SettingsAndSafetyPlayerSortType> NameToPlayerSortTypes; // 0x02E0

	UFUNCTION(BlueprintCallable, Category="A2")
	TArray<AActor*> CollectFrustumActors(const FMatrix& ViewProjectionMatrix); // thunk 0x1453225e0
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool DeletePhoto(const FString& CompleteFilePath); // thunk 0x1453227b0
	UFUNCTION(BlueprintPure, Category="A2")
	static bool FindReportCategoryByName(const TArray<FNameReportCategoryPair>& Pairs, const FName& FindName, EReportCategory& OutCategory); // thunk 0x145322890
	UFUNCTION(BlueprintCallable, Category="A2")
	static TArray<FIntegrityPhotoData> GetPhotoPage(const FString& FilePath, int32 PageIndex, int32 PageSize, bool& OutIsLastPage); // thunk 0x145322b30
	UFUNCTION(BlueprintCallable, Category="A2")
	TArray<FIntegrityCapturedActor> GetProjectedFrustumActors(); // thunk 0x145322e60
	UFUNCTION(BlueprintPure, Category="A2")
	static TArray<EReportCategory> GetReportCategoryArray(const TArray<FNameReportCategoryPair>& Pairs); // thunk 0x145322ee0
	UFUNCTION(BlueprintPure, Category="A2")
	static TArray<FName> GetReportNameArray(const TArray<FNameReportCategoryPair>& Pairs); // thunk 0x145323060
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SavePhoto(UTextureRenderTarget2D* RenderTarget, const FString& FilePath, const FString& FileName); // thunk 0x145324010
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SaveTimeStampedPhoto(UTextureRenderTarget2D* RenderTarget, const FString& FilePath); // thunk 0x145324140
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetPlayerSortingType(const EA2SettingsAndSafetyPlayerSortType Type); // thunk 0x145324210
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void UpdatePlayerEntries(const TArray<FA2SettingsAndSafetyPlayerEntry>& Entries);
	UFUNCTION()
	void UpdatePlayers(const TArray<FA2SettingsAndSafetyPlayerEntry>& NewClientVersionOfServerOnlySettingsAndSafety); // thunk 0x145324290
	UFUNCTION()
	void UpdatePlayersIfWidgetShown(const TArray<FA2SettingsAndSafetyPlayerEntry>& SettingsAndSafetyPlayerEntries); // thunk 0x145324340

	AA2IntegrityTool(); // 0x14555c1e0 (AA2WieldableToolBase's ctor inlined)
	virtual void BeginPlay() override; // slot 114, 0x145563420
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 115, 0x14556a640
};
