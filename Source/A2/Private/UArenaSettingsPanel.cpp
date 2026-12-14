#include "UArenaSettingsPanel.h"
#include "Engine/World.h"
#include "TimerManager.h"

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
	ScheduleSendChanges(); // 0x14558f360
}

// native thunk 0x145357d90
void UArenaSettingsPanel::ModifyBestOfRounds(int32 Amount)
{

	// impl 0x145571f80
	BestOfRounds = FMath::Max(FMath::Min(Amount, 7), 1); // +0x358
	if (BestOfRounds > 1)
	{
		bUsesBestOf = true; // +0x35F
	}
	ScheduleSendChanges(); // 0x14558f360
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
	ScheduleSendChanges(); // 0x14558f360
}

// native thunk 0x145357f40
void UArenaSettingsPanel::ModifyGameTimeSeconds(int32 Seconds)
{

	// impl 0x145572010
	GameTimeSeconds = ((Seconds + GameTimeSeconds) % 61 + 61) % 61;
	ScheduleSendChanges(); // 0x14558f360
}

// native thunk 0x145357fd0
void UArenaSettingsPanel::ModifyHomeTeamSize(int32 Change)
{

	// impl 0x145572070
	HomeTeamSize = ((Change - 1 + HomeTeamSize) % 75 + 75) % 75 + 1;
	ScheduleSendChanges(); // 0x14558f360
}

// native thunk 0x145358060
void UArenaSettingsPanel::ModifyLosingTeamEjected(bool State)
{

	// impl 0x1455720d0
	bLosingTeamEjected = State;
	ScheduleSendChanges(); // 0x14558f360
}

// native thunk 0x1453580f0
void UArenaSettingsPanel::ModifyShuffleAfterRound(bool State)
{

	// impl 0x1455720e0
	bTeamsShuffleAfterRound = State;
	ScheduleSendChanges(); // 0x14558f360
}

// native thunk 0x145358cc0
void UArenaSettingsPanel::UpdateSettings()
{
	// TODO: reconstruct from IDA
}

// 0x14558f360 (non-reflected): batches setting edits into one send, 10 s after the first change
void UArenaSettingsPanel::ScheduleSendChanges()
{
	UWorld* World = GetWorld(); // vtable +0x188
	if (World == nullptr)
	{
		return;
	}
	FTimerManager& TimerManager = GetWorld()->GetTimerManager(); // 0x144029540
	if (TimerManager.TimerExists(SendChangesTimer) && !TimerManager.IsTimerPaused(SendChangesTimer)) // +0x2F0, FindTimer 0x143fada60 (status != Paused)
	{
		return;
	}
	World->GetTimerManager().SetTimer(SendChangesTimer, FTimerDelegate::CreateUObject(this, &UArenaSettingsPanel::SendChanges), 10.0f, false, -1.0f); // 0x143fb9430
}

// 0x14557e7a0 (non-reflected)
void UArenaSettingsPanel::SendChanges()
{
	// TODO(ida31419 0x14557e7a0): reconstruct from the 31419 binary (sends the edited settings).
}
