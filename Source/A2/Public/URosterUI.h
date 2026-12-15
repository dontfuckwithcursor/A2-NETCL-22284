// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Blueprint/UserWidget.h"
#include "URosterUI.generated.h"

class ARosterParent;
class UButton;
class URichTextBlock;
class UTextBlock;

// shipping size 0x318
UCLASS(Blueprintable, BlueprintType, EditInlineNew)
class A2_API URosterUI : public UUserWidget
{
	GENERATED_BODY()


protected:
	virtual void NativeConstruct() override;
public:
	// CL 31419 non-reflected page writers (names INFERRED), called by ARosterParent::RefreshRosterPage with the page's [Start, End).
	void SetNameList(const TArray<FA2RosterEntry>& Entries, int32 Start, int32 End);     // 0x145583d90 -> NameListRichTextBlock
	void SetLocationList(const TArray<FA2RosterEntry>& Entries, int32 Start, int32 End); // 0x145583150 -> LocationListRichTextBlock
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UButton> BackPageButton; // 0x02E0
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UButton> ForwardPageButton; // 0x02E8
	UPROPERTY(Transient, Instanced)
	TObjectPtr<URichTextBlock> LocationListRichTextBlock; // 0x02F0
	UPROPERTY(Transient, Instanced)
	TObjectPtr<URichTextBlock> NameListRichTextBlock; // 0x02F8
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UTextBlock> PlayerCountAndPageText; // 0x0300
	UPROPERTY(BlueprintReadOnly, Transient, Category="A2")
	TObjectPtr<ARosterParent> RosterParent; // 0x0308
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UTextBlock> TitleText; // 0x0310
};
