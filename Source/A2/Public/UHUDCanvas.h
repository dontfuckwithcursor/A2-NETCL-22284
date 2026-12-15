// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Blueprint/UserWidget.h"
#include "UObject/NoExportTypes.h"
#include "UHUDCanvas.generated.h"

class AVRPawn;
class UBorder;
class UImage;
class UProgressBar;
class USizeBox;
class UTextBlock;
class UWidgetAnimation;

// shipping size 0x3D8
UCLASS(Blueprintable, BlueprintType, EditInlineNew)
class A2_API UHUDCanvas : public UUserWidget
{
	GENERATED_BODY()
public:
	UHUDCanvas(const FObjectInitializer& ObjectInitializer); // ctor 0x14537dbd0
	UPROPERTY(BlueprintReadOnly, Transient, Instanced, Category="A2")
	TObjectPtr<UProgressBar> BoostMeterBar; // 0x02E0
	UPROPERTY(BlueprintReadOnly, Transient, Instanced, Category="A2")
	TObjectPtr<UImage> MuteMicImage; // 0x02E8
	UPROPERTY(BlueprintReadOnly, Transient, Instanced, Category="A2")
	TObjectPtr<UTextBlock> NetDebugText; // 0x02F0

protected:
	virtual void NativeConstruct() override;
public:
	UPROPERTY(BlueprintReadOnly, Transient, Instanced, Category="A2")
	TObjectPtr<UTextBlock> PacketLossText; // 0x02F8
	UPROPERTY(BlueprintReadOnly, Transient, Instanced, Category="A2")
	TObjectPtr<UTextBlock> SpeedTextBlock; // 0x0300
	UPROPERTY(BlueprintReadOnly, Transient, Instanced, Category="A2")
	TObjectPtr<UTextBlock> QuestTextBlock; // 0x0308
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float IntermittentMessagePeriod = 0.f; // 0x0318
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UBorder> ReturnBorder; // 0x0320
	UPROPERTY(Transient)
	TObjectPtr<UWidgetAnimation> ReturnFlashAndFade; // 0x0328
	UPROPERTY(Transient)
	TObjectPtr<UWidgetAnimation> ReturnRestore; // 0x0330
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UTextBlock> ReturnText; // 0x0340
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FLinearColor TowBotDestroyedColor; // 0x0348
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FText TowBotDestroyedText; // 0x0358
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FText TowBotDestroyedMouseAndKeyboardText; // 0x0368
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FLinearColor TowBotGrabbedColor; // 0x0378
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FText TowBotGrabbedText; // 0x0388
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FLinearColor TowBotReleasedColor; // 0x0398
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FText TowBotReleasedText; // 0x03A8
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UImage> ThrusterLockImage; // 0x03B8
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UProgressBar> ThrusterWarningProgressBar; // 0x03C0
	UPROPERTY(Transient, Instanced)
	TObjectPtr<USizeBox> ThrusterWarningSizeBox; // 0x03C8

	UFUNCTION()
	void OnPlayerOutOfBounds(AVRPawn* PlayerPawn); // thunk 0x14537fc00
	UFUNCTION()
	void OnPlayerReturnedToBounds(AVRPawn* PlayerPawn); // thunk 0x14537fc90

	/** shipping 0x145484740 (name INFERRED): MuteMicImage (+0x2E8) SelfHitTestInvisible while the mic is muted, else Collapsed. */
	void SetMicMutedIconVisible(bool bMuted);

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override; // vtable slot 110, 0x14547de00

	// CL 31419 non-reflected helpers (the CL 22284 SetSpeedText UFUNCTION and the boost colour members are gone). Names INFERRED.
	/** 0x145484fa0: SpeedTextBlock (+0x300) text. */
	void SetSpeedText(const FText& Text);
	/** 0x145484770: PacketLossText (+0x2F8): SelfHitTestInvisible / Hidden, red (bWarning) or white, then the text. */
	void SetPacketLossText(const FText& Text, bool bVisible, bool bWarning);
	/** 0x145484930: NetDebugText (+0x2F0): SelfHitTestInvisible / Hidden, then the text. */
	void SetNetDebugText(const FText& Text, bool bVisible);
	/** 0x145484030: BoostMeterBar (+0x2E0) percent; red when it falls below 0.33, blue when it rises above. */
	void UpdateBoostMeter(float BoostPercentage);

	FTimerHandle ReturnMessageTimer;    // shipping +0x310 (set by 0x14547fc80)
	bool bReturnMessageShown = false;   // shipping +0x338
	float ThrusterWarningDuration = 0.f; // shipping +0x3D0
	bool bThrusterWarningActive = false; // shipping +0x3D4
	/** 0x145492540 (name INFERRED; UA2PreventQuestCheatingComponent): shows the thruster lock and its countdown bar for Duration, or hides both. */
	void SetThrusterWarning(bool bActive, float Duration);
	/** 0x14547fc80 (name INFERRED): shows the RES-Q bot return text and starts the IntermittentMessagePeriod timer (ReturnMessageTimer). */
	void ShowReturnMessage();
	/** 0x14547cb40 (name INFERRED; ReturnMessageTimer callback): replays ReturnFlashAndFade while the player is still out of bounds. */
	void FlashReturnMessage();
};
