// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145368b50): cited-game function CHANGED since CL 22284 (0x145315fb0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x145315ffc); re-reconstruct from the 31419 binary
// NOTE: Complete: all 5 UFUNCTIONs. GenerateRandomLayout = 0x145368b50 (the thunk 0x145369fb0 move-assigns its result);
// NOTE:   SetColumnFill/SetRowFill share ONE thunk (0x14536b1d0 -> 0x145450210), so in shipping SetRowFill writes ColumnFill
// NOTE:   (copy-paste bug in the original; its parameter is even named ColumnNumber). Kept faithful.
// NOTE:   SetColumnWidthOverride (0x14536b5b0) / SetRowHeightOverride (0x14536c060) are inlined in their thunks.
// NOTE: Findings: 0x1453689f0 = FLayoutSettings size validation (pads Column/RowFill with the defaults, SetNumZeroed on the
// NOTE:   override arrays), mirrored here as the file-static ValidateLayoutSettings (FLayoutSettings is a shared generated struct).
// NOTE:   Shipping's FLayoutSettings default ctor sets DefaultColumnFill = 1.0f and DefaultRowFill = 0 (0x145315ffc[22284]), mirrored in A2Types.h.
#include "UDataTableLayoutSettingsBPFL.h"

namespace
{
	// shipping 0x1453689f0
	void ValidateLayoutSettings(FLayoutSettings& Settings)
	{
		for (int32 Index = Settings.ColumnFill.Num(); Index < Settings.NumColumns; ++Index)
		{
			Settings.ColumnFill.Add(Settings.DefaultColumnFill);
		}
		for (int32 Index = Settings.RowFill.Num(); Index < Settings.NumRows; ++Index)
		{
			Settings.RowFill.Add(Settings.DefaultRowFill);
		}
		Settings.ColumnWidthOverride.SetNumZeroed(Settings.NumColumns);
		Settings.RowHeightOverride.SetNumZeroed(Settings.NumRows);
	}
}

// native thunk 0x145369fb0, impl 0x145368b50
FLayoutSettings UDataTableLayoutSettingsBPFL::GenerateRandomLayout()
{
	FLayoutSettings Layout;
	Layout.DefaultColumnFill = 1.0f; // shipping FLayoutSettings default
	Layout.DefaultRowFill = 0.0f;

	Layout.NumColumns = FMath::RandRange(1, 20);
	Layout.NumRows = FMath::RandRange(1, 20);

	for (int32 Column = 0; Column < Layout.NumColumns; ++Column)
	{
		Layout.ColumnFill.Add(FMath::FRandRange(0.5f, 5.0f));
		if (FMath::RandRange(0, 5) > 4)
		{
			FLayoutGap Gap;
			Gap.TargetIndex = Column;
			Gap.Gap = FMath::FRandRange(10.0f, 200.0f);
			Layout.ColumnGaps.Add(Gap);
		}
	}

	for (int32 Row = 0; Row < Layout.NumRows; ++Row)
	{
		Layout.RowFill.Add(FMath::FRandRange(0.5f, 5.0f));
		if (FMath::RandRange(0, 5) > 4)
		{
			FLayoutGap Gap;
			Gap.TargetIndex = Row;
			Gap.Gap = FMath::FRandRange(10.0f, 200.0f);
			Layout.RowGaps.Add(Gap);
		}
	}

	return Layout;
}

// native thunk 0x14536b1d0, impl 0x145450210
FLayoutSettings UDataTableLayoutSettingsBPFL::SetColumnFill(const FLayoutSettings& Settings, int32 ColumnNumber, float FillValue)
{
	FLayoutSettings Result = Settings;
	ValidateLayoutSettings(Result);
	if (ColumnNumber >= 0 && ColumnNumber < Result.ColumnFill.Num())
	{
		Result.ColumnFill[ColumnNumber] = FillValue;
	}
	return Result;
}

// native thunk 0x14536b5b0 (body inlined)
FLayoutSettings UDataTableLayoutSettingsBPFL::SetColumnWidthOverride(const FLayoutSettings& Settings, int32 ColumnNumber, float OverrideSize)
{
	FLayoutSettings Result = Settings;
	ValidateLayoutSettings(Result);
	if (ColumnNumber >= 0 && ColumnNumber < Result.ColumnWidthOverride.Num())
	{
		Result.ColumnWidthOverride[ColumnNumber] = OverrideSize;
	}
	return Result;
}

// native thunk 0x14536b1d0: the SAME folded thunk/impl as SetColumnFill, so shipping writes ColumnFill here (original bug).
FLayoutSettings UDataTableLayoutSettingsBPFL::SetRowFill(const FLayoutSettings& Settings, int32 ColumnNumber, float FillValue)
{
	return SetColumnFill(Settings, ColumnNumber, FillValue);
}

// native thunk 0x14536c060 (body inlined)
FLayoutSettings UDataTableLayoutSettingsBPFL::SetRowHeightOverride(const FLayoutSettings& Settings, int32 RowNumber, float OverrideSize)
{
	FLayoutSettings Result = Settings;
	ValidateLayoutSettings(Result);
	if (RowNumber >= 0 && RowNumber < Result.RowHeightOverride.Num())
	{
		Result.RowHeightOverride[RowNumber] = OverrideSize;
	}
	return Result;
}
