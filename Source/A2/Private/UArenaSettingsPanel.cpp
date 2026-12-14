#include "UArenaSettingsPanel.h"

// native thunk 0x1453575e0
void UArenaSettingsPanel::GetModuleSlot()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145357d00
void UArenaSettingsPanel::ModifyAwayTeamSize(int32 Change)
{

	// impl 0x145571f20
	AwayTeamSize = ((Change - 1 + AwayTeamSize) % 75 + 75) % 75 + 1; // wraps in [1, 75]
	RefreshSettingsDisplay(); // 0x14558f360
}

// native thunk 0x145357d90
void UArenaSettingsPanel::ModifyBestOfRounds(int32 Amount)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145357e20
void UArenaSettingsPanel::ModifyClosedTeamVOIP(bool State)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145357eb0
void UArenaSettingsPanel::ModifyGameTimeMinutes(int32 Minutes)
{

	// impl 0x145571fb0
	GameTimeMinutes = ((Minutes + GameTimeMinutes) % 61 + 61) % 61; // wraps in [0, 60]
	RefreshSettingsDisplay(); // 0x14558f360
}

// native thunk 0x145357f40
void UArenaSettingsPanel::ModifyGameTimeSeconds(int32 Seconds)
{

	// impl 0x145572010
	GameTimeSeconds = ((Seconds + GameTimeSeconds) % 61 + 61) % 61;
	RefreshSettingsDisplay(); // 0x14558f360
}

// native thunk 0x145357fd0
void UArenaSettingsPanel::ModifyHomeTeamSize(int32 Change)
{

	// impl 0x145572070
	HomeTeamSize = ((Change - 1 + HomeTeamSize) % 75 + 75) % 75 + 1;
	RefreshSettingsDisplay(); // 0x14558f360
}

// native thunk 0x145358060
void UArenaSettingsPanel::ModifyLosingTeamEjected(bool State)
{

	// impl 0x1455720d0
	bLosingTeamEjected = State;
	RefreshSettingsDisplay(); // 0x14558f360
}

// native thunk 0x1453580f0
void UArenaSettingsPanel::ModifyShuffleAfterRound(bool State)
{

	// impl 0x1455720e0
	bTeamsShuffleAfterRound = State;
	RefreshSettingsDisplay(); // 0x14558f360
}

// native thunk 0x145358cc0
void UArenaSettingsPanel::UpdateSettings()
{
	// TODO: reconstruct from IDA
}

// 0x14558f360 (non-reflected)
void UArenaSettingsPanel::RefreshSettingsDisplay()
{
	// TODO(ida31419 0x14558f360): reconstruct from the 31419 binary (refreshes the panel texts from the settings).
}
