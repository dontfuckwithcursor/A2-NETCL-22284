#include "UA2ModerationSubsystem.h"

// native thunk 0x145322440
void UA2ModerationSubsystem::BanPlayerFromFleet(const APawn* InstigatingPlayer, const APawn* PlayerBeingBanned, const int32 BanDurationMinutes, const FString& Reason, const EReportCategory Category)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1453226e0
void UA2ModerationSubsystem::DelayedKick(APlayerController* TargetPlayerController, const FString& Reason)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145322a20
FString UA2ModerationSubsystem::GetLastKickMessageAndClear()
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x1453231f0
void UA2ModerationSubsystem::KickPlayer(const APawn* InstigatingPlayer, const APawn* PlayerBeingKicked, const FString& Reason)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145323310
void UA2ModerationSubsystem::KickPlayerServer(const APawn* PlayerBeingKicked, const FString& Reason, const bool bAlsoCreateReport)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145323430
void UA2ModerationSubsystem::MuteAllPlayersForAll(const APawn* InstigatingPlayer, const bool bMute)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145323500
void UA2ModerationSubsystem::MutePlayerForAll(const APawn* InstigatingPlayer, const APawn* PlayerBeingMuted, const bool bMute, const FString& Reason)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145323eb0
void UA2ModerationSubsystem::ReportPlayer(const APawn* InstigatingPlayer, const APawn* PlayerBeingReported, const EReportCategory Category, const FString& Reason)
{
	// TODO: reconstruct from IDA
}

