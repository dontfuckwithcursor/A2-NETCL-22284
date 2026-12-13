// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Blueprint/UserWidget.h"
#include "UA2UniversalQuestKioskUserWidget.generated.h"

class UA2CommonButton;
class UA2QuestLineObject;
class UA2QuestObject;
class UA2RewardObject;
class UA2TaskObject;
class UBackgroundBlur;
class UButton;
class UCommonButtonBase;
class UCommonTextBlock;
class UListView;
class UOverlay;

// shipping size 0x3D8
UCLASS(Blueprintable, BlueprintType, EditInlineNew)
class A2_API UA2UniversalQuestKioskUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(Transient)
	TArray<TObjectPtr<UA2QuestLineObject>> QuestLineObjects; // 0x0328
	UPROPERTY(Transient)
	TArray<TObjectPtr<UA2QuestObject>> QuestObjects; // 0x0338
	UPROPERTY(Transient)
	TArray<TObjectPtr<UA2RewardObject>> RewardObjects; // 0x0348
	UPROPERTY(Transient)
	TArray<TObjectPtr<UA2TaskObject>> TaskObjects; // 0x0358
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UCommonButtonBase> BackButton; // 0x0368
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UA2CommonButton> InteractionButton; // 0x0370
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UCommonTextBlock> QuestDescriptionText; // 0x0378
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UCommonTextBlock> QuestLineText; // 0x0380
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UListView> QuestListView; // 0x0388
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UListView> QuestLineSelectionListView; // 0x0390
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UCommonTextBlock> QuestText; // 0x0398
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UListView> RewardListView; // 0x03A0
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UCommonTextBlock> TaskBestTimeText; // 0x03A8
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UListView> TaskListView; // 0x03B0
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UOverlay> TaskOverlay; // 0x03B8
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UBackgroundBlur> TaskOverlayBackgroundBlur; // 0x03C0
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UCommonTextBlock> TaskTitleText; // 0x03C8
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UButton> TodoButton; // 0x03D0

	UFUNCTION()
	void OnTodoClicked(); // thunk 0x145353ea0
};
