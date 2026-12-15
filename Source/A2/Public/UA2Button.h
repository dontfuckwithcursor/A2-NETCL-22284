// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ContentWidget.h"
#include "Styling/SlateTypes.h"
#include "Types/SlateEnums.h"
#include "UObject/NoExportTypes.h"
#include "UA2Button.generated.h"

class SButton;


// shipping size 0x620
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2Button : public UContentWidget
{
	GENERATED_BODY()

public:
	UA2Button(const FObjectInitializer& ObjectInitializer); // 0x14555a180
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FButtonStyle WidgetStyle; // 0x0190
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor ColorAndOpacity; // 0x0580
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor BackgroundColor; // 0x0590
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TEnumAsByte<EButtonClickMethod::Type> ClickMethod; // 0x05A0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TEnumAsByte<EButtonTouchMethod::Type> TouchMethod; // 0x05A1
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TEnumAsByte<EButtonPressMethod::Type> PressMethod; // 0x05A2
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool IsFocusable = false; // 0x05A3
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool UseHoverStyle = false; // 0x05A4
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool IsSelected = false; // 0x05A5
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool UseSelectedColorForContents = false; // 0x05A6
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor SelectedBackgroundColor; // 0x05A8
	UPROPERTY(BlueprintAssignable)
	FOnA2ButtonClickedEvent OnClicked; // 0x05B8
	UPROPERTY(BlueprintAssignable)
	FOnA2ButtonPressedEvent OnPressed; // 0x05C8
	UPROPERTY(BlueprintAssignable)
	FOnA2ButtonReleasedEvent OnReleased; // 0x05D8
	UPROPERTY(BlueprintAssignable)
	FOnA2ButtonHoverEvent OnHovered; // 0x05E8
	UPROPERTY(BlueprintAssignable)
	FOnA2ButtonHoverEvent OnUnhovered; // 0x05F8

	UFUNCTION(BlueprintPure, Category="A2")
	bool GetIsSelected() const; // thunk 0x145598cd0
	UFUNCTION(BlueprintPure, Category="A2")
	bool GetUseSelectedColorForContents() const; // thunk 0x145598cf0
	UFUNCTION(BlueprintPure, Category="A2")
	bool IsPressed() const; // thunk 0x145598d10
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetBackgroundColor(const FLinearColor& InBackgroundColor); // thunk 0x145598d60
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetClickMethod(EButtonClickMethod::Type InClickMethod); // thunk 0x145598e20
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetColorAndOpacity(const FLinearColor& InColorAndOpacity); // thunk 0x145598eb0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetIsSelected(bool InIsSelected); // thunk 0x145598f60
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetPressMethod(EButtonPressMethod::Type InPressMethod); // thunk 0x145598ff0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetSelectedBackgroundColor(const FLinearColor& InSelectedBackgroundColor); // thunk 0x145599080
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetStyle(const FButtonStyle& InStyle); // thunk 0x145599160
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetTouchMethod(EButtonTouchMethod::Type InTouchMethod); // thunk 0x145599230
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetUseSelectedColorForContents(bool InUseSelectedColorForContents); // thunk 0x1455992c0

	// UObject / UWidget / UPanelWidget overrides (CL 31419 vtable)
	virtual void PostLoad() override; // slot 20, 0x145579590
	virtual void ReleaseSlateResources(bool bReleaseChildren) override; // slot 87, 0x14557bb80
	virtual void SynchronizeProperties() override; // slot 94, 0x1455900f0
#if WITH_ACCESSIBILITY
	virtual TSharedPtr<SWidget> GetAccessibleWidget() const override; // slot 98, 0x14556bd60
#endif

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override; // slot 96, 0x14557a250
	virtual UClass* GetSlotClass() const override; // slot 100, 0x145570770
	virtual void OnSlotAdded(UPanelSlot* InSlot) override; // slot 101, 0x145578120
	virtual void OnSlotRemoved(UPanelSlot* InSlot) override; // slot 102, 0x145578160

	/** Slate handlers bound in RebuildWidget (0x145586040 / 0x145586110 / 0x145586140 / 0x1455860e0 / 0x145586170). */
	FReply SlateHandleClicked();
	void SlateHandlePressed();
	void SlateHandleReleased();
	void SlateHandleHovered();
	void SlateHandleUnhovered();

	/** Content / background colours for the current selection state (shared by SetIsSelected 0x145583010 and SynchronizeProperties). */
	void ApplySelectionColors();

	/** shipping +0x608 (non-reflected): the Slate button. Shipping builds an "A2SButton" (SButton subclass, A2Button.cpp:69); see D-31419-A2SBUTTON. */
	TSharedPtr<SButton> MyButton;
};
