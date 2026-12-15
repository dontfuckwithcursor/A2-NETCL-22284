// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/PanelSlot.h"
#include "Layout/Margin.h"
#include "Types/SlateEnums.h"
#include "UA2ButtonSlot.generated.h"

class SButton;


// shipping size 0x60
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2ButtonSlot : public UPanelSlot
{
	GENERATED_BODY()

public:
	UA2ButtonSlot(const FObjectInitializer& ObjectInitializer); // 0x14320ac10 (folds with UButtonSlot's ctor)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FMargin Padding; // 0x0038
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TEnumAsByte<EHorizontalAlignment> HorizontalAlignment; // 0x0048
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TEnumAsByte<EVerticalAlignment> VerticalAlignment; // 0x0049

	UFUNCTION(BlueprintCallable, Category="A2")
	void SetHorizontalAlignment(EHorizontalAlignment InHorizontalAlignment); // thunk 0x143269450
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetPadding(const FMargin& InPadding); // thunk 0x143269e00
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetVerticalAlignment(EVerticalAlignment InVerticalAlignment); // thunk 0x14326ac20

	// CL 31419: identical code to UButtonSlot (the vtable entries and the three setters fold with the engine's UButtonSlot).
	virtual void SynchronizeProperties() override; // slot 87, 0x143252140 (UButtonSlot)
	virtual void ReleaseSlateResources(bool bReleaseChildren) override; // slot 88, 0x14325cc00 (UButtonSlot)
	/** 0x1455650c0: builds the button's single slot. */
	void BuildSlot(TSharedRef<SButton> InButton);

private:
	/** shipping +0x50 (non-reflected) */
	TWeakPtr<SButton> Button;
};
