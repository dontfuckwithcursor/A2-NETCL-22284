// @reconstructed (CL 31419)
// UA2ButtonSlot is a copy of the engine's UButtonSlot: its vtable entries and setter thunks fold with UButtonSlot's code.
#include "UA2ButtonSlot.h"
#include "Components/Widget.h"
#include "Widgets/Input/SButton.h"

// ctor 0x14320ac10 (Super = UPanelSlot 0x143286800)
UA2ButtonSlot::UA2ButtonSlot(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	Padding = FMargin(4.f, 2.f);              // +0x38 (0x1474f0ab0 = 4,2,4,2)
	HorizontalAlignment = HAlign_Center;      // +0x48 = 0x0202
	VerticalAlignment = VAlign_Center;
}

// native thunk 0x143269450 (UButtonSlot::SetHorizontalAlignment)
void UA2ButtonSlot::SetHorizontalAlignment(EHorizontalAlignment InHorizontalAlignment)
{
	HorizontalAlignment = InHorizontalAlignment;
	if (Button.IsValid())
	{
		Button.Pin()->SetHAlign(InHorizontalAlignment);
	}
}

// native thunk 0x143269e00 (UButtonSlot::SetPadding)
void UA2ButtonSlot::SetPadding(const FMargin& InPadding)
{
	Padding = InPadding;
	if (Button.IsValid())
	{
		Button.Pin()->SetContentPadding(InPadding);
	}
}

// native thunk 0x14326ac20 (UButtonSlot::SetVerticalAlignment)
void UA2ButtonSlot::SetVerticalAlignment(EVerticalAlignment InVerticalAlignment)
{
	VerticalAlignment = InVerticalAlignment;
	if (Button.IsValid())
	{
		Button.Pin()->SetVAlign(InVerticalAlignment);
	}
}

// slot 87, 0x143252140 (UButtonSlot::SynchronizeProperties)
void UA2ButtonSlot::SynchronizeProperties()
{
	SetPadding(Padding);
	SetHorizontalAlignment(HorizontalAlignment);
	SetVerticalAlignment(VerticalAlignment);
}

// slot 88, 0x14325cc00 (UButtonSlot::ReleaseSlateResources)
void UA2ButtonSlot::ReleaseSlateResources(bool bReleaseChildren)
{
	Super::ReleaseSlateResources(bReleaseChildren);
	Button.Reset();
}

// 0x1455650c0
void UA2ButtonSlot::BuildSlot(TSharedRef<SButton> InButton)
{
	Button = InButton;
	InButton->SetContentPadding(Padding);
	InButton->SetHAlign(HorizontalAlignment);
	InButton->SetVAlign(VerticalAlignment);
	InButton->SetContent(Content ? Content->TakeWidget() : SNullWidget::NullWidget);
}
