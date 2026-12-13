// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/SlateWrapperTypes.h"
#include "GameFramework/Actor.h"
#include "Styling/SlateColor.h"
#include "ULuauPlugin.h"
#include "AScoreboard.generated.h"

class AModuleSlot;
class UAxTextRenderComponent;
class UGameTimeComponent;
class UMaterialInstance;
class UPrefabComponent;
class USceneComponent;
class UScoreComponent;
class UScoreboardUI;
class UStaticMeshComponent;
class UTackleballScoreboardWidget;
class UTexture2D;
class UTexture2DArray;
class UWidgetComponent;

// shipping size 0x390
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AScoreboard : public AActor, public ILuauPlugin
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bPlayersInArena = false; // 0x02A8
	UPROPERTY()
	FString StoredHomeTeamImageURL; // 0x02B0
	UPROPERTY()
	FString StoredAwayTeamImageURL; // 0x02C0
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	TObjectPtr<UTexture2D> HomeTeamImage; // 0x02D0
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	TObjectPtr<UTexture2D> AwayTeamImage; // 0x02D8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UTexture2DArray> TeamLogos2DArray; // 0x02E0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UMaterialInstance> DefaultLogosMaterial; // 0x02E8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UPrefabComponent> PrefabComponent; // 0x02F0
	UPROPERTY(VisibleDefaultsOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> SceneRoot; // 0x02F8
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UScoreboardUI> ScoreboardUI; // 0x0300
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTackleballScoreboardWidget> ScoreboardParentWidget; // 0x0308
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UWidgetComponent> WidgetComponent; // 0x0310
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> ScoreboardMesh; // 0x0318
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UAxTextRenderComponent> GameTimeText; // 0x0320
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UGameTimeComponent> GameTimeComponent; // 0x0328
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UScoreComponent> ScoreComponent; // 0x0330
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 StoredHomeScore = 0; // 0x0338
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 StoredAwayScore = 0; // 0x033C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FText StoredCountdownSeconds; // 0x0340
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float StoredGameTime = 0.f; // 0x0350
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 StoredHomeTeamSize = 0; // 0x0354
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 StoredAwayTeamSize = 0; // 0x0358

	UFUNCTION()
	void FetchAndSetTeamColorsFromModuleState(const AModuleSlot* Slot) const; // thunk 0x145392ac0
	UFUNCTION(BlueprintPure, Category="A2")
	FSlateColor GetAwayTeamColors() const; // thunk 0x145392b50
	UFUNCTION(BlueprintPure, Category="A2")
	FSlateColor GetHomeTeamColors() const; // thunk 0x145392b90
	UFUNCTION()
	void OnConfigChanged(); // thunk 0x145392c80
	UFUNCTION()
	void ResetGoalInfoText(); // thunk 0x1453930a0
	UFUNCTION(BlueprintPure, Category="A2")
	void SetAwayTeamColors(const FSlateColor& Color) const; // thunk 0x145393420
	UFUNCTION()
	void SetAwayTeamImage(UTexture2D* Texture) const; // thunk 0x1453934c0
	UFUNCTION()
	void SetAwayTeamImageByLogoIndex(uint8 Index) const; // thunk 0x1453935e0
	UFUNCTION(BlueprintPure, Category="A2")
	void SetHomeTeamColors(const FSlateColor& Color) const; // thunk 0x145393c80
	UFUNCTION()
	void SetHomeTeamImage(UTexture2D* Texture) const; // thunk 0x145393d20
	UFUNCTION()
	void SetHomeTeamImageByLogoIndex(uint8 Index) const; // thunk 0x145393e40
	UFUNCTION()
	void SetTeamImageFromURL(const int32 TeamIndex, const FString& URL) const; // thunk 0x145394290
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetWidgetIndex(const int32 Index); // thunk 0x145394420
	UFUNCTION(BlueprintCallable, Category="A2")
	void UpdateScoreboardGoalInfoText(const FText& GoalInfo, const int32 TeamWhoScored); // thunk 0x1453944d0
	UFUNCTION()
	void UpdateScoreboardTeamSizesText(const TArray<int32>& NewTeamSizes); // thunk 0x1453945d0
	UFUNCTION()
	void UpdateSideboardTeamRoster(const TArray<FString>& NewTeamRoster) const; // thunk 0x145394680
	UFUNCTION()
	void WidgetVisibilityChanged(ESlateVisibility NewVis); // thunk 0x145394750

	virtual void BeginPlay() override;                                      // 0x1453946b0[22284]
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // 0x14539e830[22284]
	virtual void Tick(float DeltaSeconds) override;                          // 0x1453c76a0[22284]

	AScoreboard(); // 0x1453e1520
};
