// @reconstructed (CL 31419)
// UA2Button: a UButton-style content widget with a selected state (A2Button.cpp in shipping).
// NOTE: shipping builds an "A2SButton" (SButton subclass, A2Button.cpp:69) whose arguments add UseHoverStyle (+0x321 of the args);
// NOTE:   the editor build uses a plain SButton (deviation D-31419-A2SBUTTON), so UseHoverStyle has no effect here.
#include "UA2Button.h"
#include "UA2ButtonSlot.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/SNullWidget.h"
#include "Styling/DefaultStyleCache.h"

// ctor 0x14555a180 (Super = UContentWidget 0x1432130b0)
UA2Button::UA2Button(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	IsSelected = false;              // +0x5A5/+0x5A6 = 0
	UseSelectedColorForContents = false;
	WidgetStyle = UE::Slate::Private::FDefaultStyleCache::GetRuntime().GetButtonStyle(); // 0x1414b99b0 -> 0x141497760
	ColorAndOpacity = FLinearColor::White;  // +0x580
	BackgroundColor = FLinearColor::White;  // +0x590
	ClickMethod = EButtonClickMethod::DownAndUp; // +0x5A0/+0x5A1 = 0
	TouchMethod = EButtonTouchMethod::DownAndUp;
	PressMethod = EButtonPressMethod::DownAndUp; // +0x5A2 (zero-initialised; not written)
	IsFocusable = true;              // +0x5A3 = 1, +0x5A4 = 0
	UseHoverStyle = false;
	SelectedBackgroundColor = FLinearColor(0.f, 0.6938719749450684f, 1.f, 1.f); // +0x5A8 (0x148685010)
}

// native thunk 0x145598cd0
bool UA2Button::GetIsSelected() const
{
	return IsSelected; // +0x5A5 (read inline by the thunk)
}

// native thunk 0x145598cf0
bool UA2Button::GetUseSelectedColorForContents() const
{
	return UseSelectedColorForContents; // +0x5A6 (read inline by the thunk)
}

// native thunk 0x145598d10 (body inlined): pressed by the button or by the pointer
bool UA2Button::IsPressed() const
{
	return MyButton.IsValid() && MyButton->IsPressed(); // +0x608
}

// native thunk 0x145598d60 (body inlined)
void UA2Button::SetBackgroundColor(const FLinearColor& InBackgroundColor)
{
	BackgroundColor = InBackgroundColor; // +0x590
	if (MyButton.IsValid() && !IsSelected)
	{
		MyButton->SetBorderBackgroundColor(InBackgroundColor); // 0x14171ee30
	}
}

// native thunk 0x145598e20 (body inlined)
void UA2Button::SetClickMethod(EButtonClickMethod::Type InClickMethod)
{
	ClickMethod = InClickMethod; // +0x5A0
	if (MyButton.IsValid())
	{
		MyButton->SetClickMethod(InClickMethod); // SButton +0x358
	}
}

// native thunk 0x145598eb0 (body inlined)
void UA2Button::SetColorAndOpacity(const FLinearColor& InColorAndOpacity)
{
	ColorAndOpacity = InColorAndOpacity; // +0x580
	if (MyButton.IsValid())
	{
		MyButton->SetColorAndOpacity(InColorAndOpacity); // 0x141632f80
	}
}

// native thunk 0x145598f60, impl 0x145583010
void UA2Button::SetIsSelected(bool InIsSelected)
{
	IsSelected = InIsSelected; // +0x5A5
	ApplySelectionColors();
}

// native thunk 0x145598ff0 (body inlined)
void UA2Button::SetPressMethod(EButtonPressMethod::Type InPressMethod)
{
	PressMethod = InPressMethod; // +0x5A2
	if (MyButton.IsValid())
	{
		MyButton->SetPressMethod(InPressMethod); // SButton +0x35A
	}
}

// native thunk 0x145599080 (body inlined)
void UA2Button::SetSelectedBackgroundColor(const FLinearColor& InSelectedBackgroundColor)
{
	SelectedBackgroundColor = InSelectedBackgroundColor; // +0x5A8
	if (MyButton.IsValid() && IsSelected)
	{
		if (UseSelectedColorForContents)
		{
			MyButton->SetColorAndOpacity(InSelectedBackgroundColor);
		}
		else
		{
			MyButton->SetBorderBackgroundColor(InSelectedBackgroundColor);
		}
	}
}

// native thunk 0x145599160 (body inlined)
void UA2Button::SetStyle(const FButtonStyle& InStyle)
{
	WidgetStyle = InStyle; // +0x190
	if (MyButton.IsValid())
	{
		MyButton->SetButtonStyle(&WidgetStyle);
	}
}

// native thunk 0x145599230 (body inlined)
void UA2Button::SetTouchMethod(EButtonTouchMethod::Type InTouchMethod)
{
	TouchMethod = InTouchMethod; // +0x5A1
	if (MyButton.IsValid())
	{
		MyButton->SetTouchMethod(InTouchMethod); // SButton +0x359
	}
}

// native thunk 0x1455992c0, impl 0x145585750
void UA2Button::SetUseSelectedColorForContents(bool InUseSelectedColorForContents)
{
	UseSelectedColorForContents = InUseSelectedColorForContents; // +0x5A6
	ApplySelectionColors();
}

// Shared tail of 0x145583010 / 0x145585750 / 0x1455900f0: the selected colour goes to the contents or to the background.
void UA2Button::ApplySelectionColors()
{
	if (!MyButton.IsValid())
	{
		return;
	}
	MyButton->SetColorAndOpacity((UseSelectedColorForContents && IsSelected) ? SelectedBackgroundColor : ColorAndOpacity);
	MyButton->SetBorderBackgroundColor((!UseSelectedColorForContents && IsSelected) ? SelectedBackgroundColor : BackgroundColor);
}

// slot 20, shipping 0x145579590: older assets carry a plain panel slot; replace it with a UA2ButtonSlot.
void UA2Button::PostLoad()
{
	Super::PostLoad(); // 0x1432aa860
	if (GetChildrenCount() > 0)
	{
		if (UPanelSlot* PanelSlot = GetContentSlot())
		{
			if (Cast<UA2ButtonSlot>(PanelSlot) == nullptr)
			{
				UA2ButtonSlot* ButtonSlot = NewObject<UA2ButtonSlot>(this);
				ButtonSlot->Content = GetContentSlot()->Content;
				ButtonSlot->Content->Slot = ButtonSlot;
				Slots[0] = ButtonSlot;
			}
		}
	}
}

// slot 87, shipping 0x14557bb80
void UA2Button::ReleaseSlateResources(bool bReleaseChildren)
{
	Super::ReleaseSlateResources(bReleaseChildren); // 0x1432b5e90
	MyButton.Reset();
}

// slot 94, shipping 0x1455900f0
void UA2Button::SynchronizeProperties()
{
	Super::SynchronizeProperties(); // 0x1432c3f40
	if (!MyButton.IsValid())
	{
		return;
	}
	MyButton->SetButtonStyle(&WidgetStyle);
	ApplySelectionColors();
	MyButton->SetClickMethod(ClickMethod); // SButton +0x358
	MyButton->SetTouchMethod(TouchMethod); // +0x359
	MyButton->SetPressMethod(PressMethod); // +0x35A
}

#if WITH_ACCESSIBILITY
// slot 98, shipping 0x14556bd60
TSharedPtr<SWidget> UA2Button::GetAccessibleWidget() const
{
	return MyButton;
}
#endif

// slot 96, shipping 0x14557a250
TSharedRef<SWidget> UA2Button::RebuildWidget()
{
	MyButton = SNew(SButton) // "A2SButton" in shipping (D-31419-A2SBUTTON)
		.OnClicked(BIND_UOBJECT_DELEGATE(FOnClicked, SlateHandleClicked))      // args +0x220
		.OnPressed(BIND_UOBJECT_DELEGATE(FSimpleDelegate, SlateHandlePressed)) // +0x230
		.OnReleased(BIND_UOBJECT_DELEGATE(FSimpleDelegate, SlateHandleReleased)) // +0x240
		.OnHovered_UObject(this, &UA2Button::SlateHandleHovered)              // +0x250
		.OnUnhovered_UObject(this, &UA2Button::SlateHandleUnhovered)          // +0x260
		.ButtonStyle(&WidgetStyle)                                           // +0x1B8
		.ClickMethod(ClickMethod)                                            // +0x270
		.TouchMethod(TouchMethod)                                            // +0x274
		.PressMethod(PressMethod)                                            // +0x278
		.IsFocusable(IsFocusable);                                           // +0x320
	if (GetChildrenCount() > 0)
	{
		Cast<UA2ButtonSlot>(GetContentSlot())->BuildSlot(MyButton.ToSharedRef()); // 0x1455650c0
	}
	return MyButton.ToSharedRef();
}

// slot 100, shipping 0x145570770
UClass* UA2Button::GetSlotClass() const
{
	return UA2ButtonSlot::StaticClass();
}

// slot 101, shipping 0x145578120
void UA2Button::OnSlotAdded(UPanelSlot* InSlot)
{
	if (MyButton.IsValid())
	{
		CastChecked<UA2ButtonSlot>(InSlot)->BuildSlot(MyButton.ToSharedRef());
	}
}

// slot 102, shipping 0x145578160
void UA2Button::OnSlotRemoved(UPanelSlot* InSlot)
{
	if (MyButton.IsValid())
	{
		MyButton->SetContent(SNullWidget::NullWidget); // SButton vtable +0x248
	}
}

// 0x145586040
FReply UA2Button::SlateHandleClicked()
{
	OnClicked.Broadcast(); // +0x5B8
	return FReply::Handled();
}

// 0x145586110
void UA2Button::SlateHandlePressed()
{
	OnPressed.Broadcast(); // +0x5C8
}

// 0x145586140
void UA2Button::SlateHandleReleased()
{
	OnReleased.Broadcast(); // +0x5D8
}

// 0x1455860e0
void UA2Button::SlateHandleHovered()
{
	OnHovered.Broadcast(); // +0x5E8
}

// 0x145586170
void UA2Button::SlateHandleUnhovered()
{
	OnUnhovered.Broadcast(); // +0x5F8
}
