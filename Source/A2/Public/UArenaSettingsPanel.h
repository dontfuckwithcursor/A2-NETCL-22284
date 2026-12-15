// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Blueprint/UserWidget.h"
#include "Engine/TimerHandle.h"
#include "NetVarRef.h"
#include "UArenaSettingsPanel.generated.h"

class AModuleSlot;
class UA2Button;
class UCheckBox;
class UTextBlock;

// shipping size 0x398
UCLASS(Blueprintable, BlueprintType, EditInlineNew)
class A2_API UArenaSettingsPanel : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable)
	FOnArenaSettingsChanged OnArenaSettingsChanged; // 0x02E0
	UPROPERTY()
	FTimerHandle SendChangesTimer; // 0x02F0
	UPROPERTY(BlueprintReadOnly, Transient, Instanced, Category="A2")
	TObjectPtr<UTextBlock> HomeTeamSizeVal; // 0x02F8
	UPROPERTY(BlueprintReadOnly, Transient, Instanced, Category="A2")
	TObjectPtr<UTextBlock> AwayTeamSizeVal; // 0x0300
	UPROPERTY(BlueprintReadOnly, Transient, Instanced, Category="A2")
	TObjectPtr<UTextBlock> MinutesText; // 0x0308
	UPROPERTY(BlueprintReadOnly, Transient, Instanced, Category="A2")
	TObjectPtr<UTextBlock> SecondsText; // 0x0310
	UPROPERTY(BlueprintReadOnly, Transient, Instanced, Category="A2")
	TObjectPtr<UA2Button> ButtonOneRound; // 0x0318
	UPROPERTY(BlueprintReadOnly, Transient, Instanced, Category="A2")
	TObjectPtr<UA2Button> ButtonThreeRound; // 0x0320
	UPROPERTY(BlueprintReadOnly, Transient, Instanced, Category="A2")
	TObjectPtr<UA2Button> ButtonFiveRound; // 0x0328
	UPROPERTY(BlueprintReadOnly, Transient, Instanced, Category="A2")
	TObjectPtr<UCheckBox> LosingTeamEjectedCheckbox; // 0x0330
	UPROPERTY(BlueprintReadOnly, Transient, Instanced, Category="A2")
	TObjectPtr<UCheckBox> ShuffleTeamsCheckbox; // 0x0338
	UPROPERTY(BlueprintReadOnly, Transient, Instanced, Category="A2")
	TObjectPtr<UCheckBox> UseClosedTeamVOIPCheckbox; // 0x0340
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 HomeTeamSize = 3; // 0x0348 (ctor 0x145355fc0)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 AwayTeamSize = 3; // 0x034C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 GameTimeMinutes = 5; // 0x0350
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 GameTimeSeconds = 0; // 0x0354
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 BestOfRounds = 1; // 0x0358
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bLosingTeamEjected = true; // 0x035C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bTeamsShuffleAfterRound = false; // 0x035D
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bUseClosedTeamVOIP = false; // 0x035E
	UPROPERTY()
	bool bUsesBestOf = false; // 0x035F
	UPROPERTY()
	TObjectPtr<AModuleSlot> ModuleSlot; // 0x0360
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FString SlotID = TEXT("Default"); // 0x0368
	// non-reflected, shipping +0x378..+0x397: config.allowArenaSettingsPanel bool subscription made by GetModuleSlot (0x14556edc0). Name INFERRED.
	FNetVarSubscriptionHandle AllowArenaSettingsPanelSubscription;
	// 0x1455949c0 (non-reflected; name from the subscription's debug string): OnArenaSettingsChanged.Broadcast(bAllowed)
	void ToggleArenaSettings(const bool& bAllowed);

	UFUNCTION(BlueprintCallable, Category="A2")
	void GetModuleSlot(); // thunk 0x1453575e0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ModifyAwayTeamSize(int32 Change); // thunk 0x145357d00
	UFUNCTION(BlueprintCallable, Category="A2")
	void ModifyBestOfRounds(int32 Amount); // thunk 0x145357d90
	UFUNCTION(BlueprintCallable, Category="A2")
	void ModifyClosedTeamVOIP(bool State); // thunk 0x145357e20
	UFUNCTION(BlueprintCallable, Category="A2")
	void ModifyGameTimeMinutes(int32 Minutes); // thunk 0x145357eb0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ModifyGameTimeSeconds(int32 Seconds); // thunk 0x145357f40
	UFUNCTION(BlueprintCallable, Category="A2")
	void ModifyHomeTeamSize(int32 Change); // thunk 0x145357fd0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ModifyLosingTeamEjected(bool State); // thunk 0x145358060
	UFUNCTION(BlueprintCallable, Category="A2")
	void ModifyShuffleAfterRound(bool State); // thunk 0x1453580f0
	UFUNCTION(BlueprintCallable, Category="A2")
	void UpdateSettings(); // thunk 0x145358cc0
	void ScheduleSendChanges(); // 0x14558f360 (non-reflected; called by every Modify*). Name INFERRED.
	void SendChanges();         // 0x14557e7a0 (non-reflected; the SendChangesTimer callback). Name INFERRED.
};
