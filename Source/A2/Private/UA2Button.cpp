#include "UA2Button.h"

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

// native thunk 0x145598d10
bool UA2Button::IsPressed() const
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x145598d60
void UA2Button::SetBackgroundColor(const FLinearColor& InBackgroundColor)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145598e20
void UA2Button::SetClickMethod(EButtonClickMethod::Type InClickMethod)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145598eb0
void UA2Button::SetColorAndOpacity(const FLinearColor& InColorAndOpacity)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145598f60
void UA2Button::SetIsSelected(bool InIsSelected)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145598ff0
void UA2Button::SetPressMethod(EButtonPressMethod::Type InPressMethod)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145599080
void UA2Button::SetSelectedBackgroundColor(const FLinearColor& InSelectedBackgroundColor)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145599160
void UA2Button::SetStyle(const FButtonStyle& InStyle)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145599230
void UA2Button::SetTouchMethod(EButtonTouchMethod::Type InTouchMethod)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1455992c0
void UA2Button::SetUseSelectedColorForContents(bool InUseSelectedColorForContents)
{
	// TODO: reconstruct from IDA
}

