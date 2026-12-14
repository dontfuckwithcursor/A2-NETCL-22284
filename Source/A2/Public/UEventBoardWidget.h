// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Blueprint/UserWidget.h"
#include "UEventBoardWidget.generated.h"

class UTextBlock;
class UVerticalBox;

// shipping size 0x360
UCLASS(Blueprintable, BlueprintType, EditInlineNew)
class A2_API UEventBoardWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UVerticalBox> EventList; // 0x02E0
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UVerticalBox> Event0; // 0x02E8
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> Event0_Title; // 0x02F0
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> Event0_Description; // 0x02F8
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> Event0_StartTime; // 0x0300
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> Event0_Duration; // 0x0308
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UVerticalBox> Event1; // 0x0310
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> Event1_Title; // 0x0318
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> Event1_Description; // 0x0320
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> Event1_StartTime; // 0x0328
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> Event1_Duration; // 0x0330
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UVerticalBox> Event2; // 0x0338
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> Event2_Title; // 0x0340
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> Event2_Description; // 0x0348
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> Event2_StartTime; // 0x0350
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTextBlock> Event2_Duration; // 0x0358

	UFUNCTION(BlueprintCallable, Category="A2")
	void TestFunction(); // thunk 0x145372110

	// 0x145581180 (native; "SetEventText" in its log): fills Event0..Event2 from Events, empty text for missing entries.
	void SetEvents(TArray<FStationEventResponse> Events);
};
