// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Blueprint/UserWidget.h"
#include "Styling/SlateColor.h"
#include "UScoreboardChildWidget.generated.h"

class UImage;
class UInvalidationBox;
class UObject;
class UTackleballScoreboardWidget;
class UTextBlock;
class UTexture2D;

// shipping size 0x3E8
UCLASS(Blueprintable, BlueprintType, EditInlineNew)
class A2_API UScoreboardChildWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY()
	TObjectPtr<UObject> StoredHomeResource; // 0x02E0
	UPROPERTY()
	TObjectPtr<UObject> StoredAwayResource; // 0x02E8
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UInvalidationBox> MainInvalidation; // 0x02F0
	UPROPERTY(Instanced)
	TObjectPtr<UTackleballScoreboardWidget> ParentWidget; // 0x02F8
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> HomeTeamNameText; // 0x0300
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> AwayTeamNameText; // 0x0308
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> HomePlayerCountText; // 0x0310
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> AwayPlayerCountText; // 0x0318
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> CountdownText; // 0x0320
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> GoalInfoText; // 0x0328
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> HomeScore; // 0x0330
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> AwayScore; // 0x0338
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> RoundTypeText; // 0x0340
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> TotalRoundCountText; // 0x0348
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> HomeRoundCountText; // 0x0350
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> AwayRoundCountText; // 0x0358
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> ActiveMessage; // 0x0360
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> ArenaName; // 0x0368
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> InactiveGameMessage; // 0x0370
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> HomeTeamRosterText; // 0x0378
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> AwayTeamRosterText; // 0x0380
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UImage> TeamScoredImage; // 0x0388
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UImage> TeamScoredBG; // 0x0390
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UImage> HomeTeamImage; // 0x0398
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UImage> HomeBG; // 0x03A0
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UImage> AwayTeamImage; // 0x03A8
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UImage> AwayBG; // 0x03B0
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UInvalidationBox> HomePanel; // 0x03B8
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UInvalidationBox> AwayPanel; // 0x03C0
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UInvalidationBox> TeamSizesPanel; // 0x03C8
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UInvalidationBox> CountdownInvalidationPanel; // 0x03D0
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UInvalidationBox> GoalInfoInvalidationPanel; // 0x03D8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bShouldRepaint = false; // 0x03E0

	UFUNCTION(BlueprintCallable, Category="A2")
	void InvalidateAndSetRepaint(UInvalidationBox* InvalidationBox); // thunk 0x145392bd0
	UFUNCTION(BlueprintCallable, Category="A2")
	void RepaintScoreboard(); // thunk 0x145393080
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetActiveMessageText(const FText& type); // thunk 0x1453930c0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetArenaNameText(const FText& type); // thunk 0x145393170
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetAwayColor(const FSlateColor& Color); // thunk 0x145393220
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetAwayRoundCountText(const FText& type); // thunk 0x1453932c0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetAwayScore(const FText& score); // thunk 0x145393370
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetAwayTeamImage(UTexture2D* Texture); // thunk 0x145393550
	UFUNCTION()
	void SetAwayTeamImageByLogoIndex(const uint8 Index); // thunk 0x145393660
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetAwayTeamName(const FText& name); // thunk 0x1453936e0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetAwayTeamSize(const FText& size); // thunk 0x145393790
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetCountdownText(const FText& time); // thunk 0x145393840
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetCountdownTextVisibility(const bool bNewVisibility); // thunk 0x1453938f0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetGoalInfo(const FText& goalInfo, const int32 TeamWhoScored); // thunk 0x145393980
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetHomeColor(const FSlateColor& Color); // thunk 0x145393a80
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetHomeRoundCountText(const FText& Type); // thunk 0x145393b20
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetHomeScore(const FText& score); // thunk 0x145393bd0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetHomeTeamImage(UTexture2D* Texture); // thunk 0x145393db0
	UFUNCTION()
	void SetHomeTeamImageByLogoIndex(const uint8 Index); // thunk 0x145393ec0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetHomeTeamName(const FText& name); // thunk 0x145393f40
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetHomeTeamSize(const FText& size); // thunk 0x145393ff0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetInactiveMessageText(const FText& type); // thunk 0x1453940a0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetManuallyRedraw(const bool bManuallyRedraw); // thunk 0x145394150
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetRoundTypeText(const FText& type); // thunk 0x1453941e0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetTotalRoundCountText(const FText& Type); // thunk 0x145394370

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
};
