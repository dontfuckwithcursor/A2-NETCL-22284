#include "UA2ModerationSubsystem.h"
#include "A2Log.h"
#include "Engine/World.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/GameSession.h"
#include "GameFramework/PlayerController.h"
#include "TimerManager.h"

// CL 31419 (client binary): the server check is inlined into every moderation entry point and, in this target, always fails.
// The server-side bodies are not in the shipping image; only the two error logs are.
static bool IsCalledOnServerCheck()
{
	UE_LOG(LogA2Moderation, Error, TEXT("UA2ModerationSubsystem::IsCalledOnServerCheck: Not running on the server.")); // record 0x148670758 (:371)
	return false;
}

// native thunk 0x145322440
void UA2ModerationSubsystem::BanPlayerFromFleet(const APawn* InstigatingPlayer, const APawn* PlayerBeingBanned, const int32 BanDurationMinutes, const FString& Reason, const EReportCategory Category)
{

	// impl 0x1454aeed0
	if (!IsCalledOnServerCheck())
	{
		UE_LOG(LogA2Moderation, Error, TEXT("UA2ModerationSubsystem::BanPlayerFromFleet: Not running on the server.")); // record 0x148670540 (:180)
		return;
	}
}

// native thunk 0x1453226e0
void UA2ModerationSubsystem::DelayedKick(APlayerController* TargetPlayerController, const FString& Reason)
{

	// impl 0x1454b9050: kicks through the game session 5 s later (lambda 0x1454a9ed0), if the controller still exists
	TWeakObjectPtr<APlayerController> WeakController = TargetPlayerController;
	FTimerHandle KickTimerHandle;
	TargetPlayerController->GetWorld()->GetTimerManager().SetTimer(KickTimerHandle, FTimerDelegate::CreateLambda([WeakController, Reason]()
	{
		if (!WeakController.IsValid())
		{
			return;
		}
		AGameSession* GameSession = WeakController->GetWorld()->GetAuthGameMode()->GameSession; // World +0x158, +0x2F8
		if (GameSession == nullptr)
		{
			UE_LOG(LogA2Moderation, Error, TEXT("No GameSession found!")); // :388
			return;
		}
		GameSession->KickPlayer(WeakController.Get(), FText::FromString(Reason)); // vtable +0x798
	}), 5.f, false, -1.f); // 0x143fb9430
}

// native thunk 0x145322a20
FString UA2ModerationSubsystem::GetLastKickMessageAndClear()
{
	FString Message = LastKickMessage; // inline in the thunk: copy, then move-assign an empty string
	LastKickMessage = FString();
	return Message;
}

// native thunk 0x1453231f0
void UA2ModerationSubsystem::KickPlayer(const APawn* InstigatingPlayer, const APawn* PlayerBeingKicked, const FString& Reason)
{

	// impl 0x1454c5e60
	if (!IsCalledOnServerCheck())
	{
		UE_LOG(LogA2Moderation, Error, TEXT("UA2ModerationSubsystem::KickPlayer: Not running on the server.")); // record 0x148670478 (:82)
		return;
	}
}

// native thunk 0x145323310
void UA2ModerationSubsystem::KickPlayerServer(const APawn* PlayerBeingKicked, const FString& Reason, const bool bAlsoCreateReport)
{

	// impl 0x1454c5eb0
	if (!IsCalledOnServerCheck())
	{
		UE_LOG(LogA2Moderation, Error, TEXT("UA2ModerationSubsystem::KickPlayerServer: Not running on the server.")); // record 0x148670520 (:140)
		return;
	}
}

// native thunk 0x145323430
void UA2ModerationSubsystem::MuteAllPlayersForAll(const APawn* InstigatingPlayer, const bool bMute)
{

	// impl 0x1454c80a0
	if (!IsCalledOnServerCheck())
	{
		UE_LOG(LogA2Moderation, Error, TEXT("UA2ModerationSubsystem::MuteAllPlayersForAll: Not running on the server.")); // record 0x1486706a0 (:290)
		return;
	}
}

// native thunk 0x145323500
void UA2ModerationSubsystem::MutePlayerForAll(const APawn* InstigatingPlayer, const APawn* PlayerBeingMuted, const bool bMute, const FString& Reason)
{

	// impl 0x1454c8830
	if (!IsCalledOnServerCheck())
	{
		UE_LOG(LogA2Moderation, Error, TEXT("UA2ModerationSubsystem::MutePlayerForAll: Not running on the server.")); // record 0x1486705f0 (:225)
		return;
	}
}

// native thunk 0x145323eb0
void UA2ModerationSubsystem::ReportPlayer(const APawn* InstigatingPlayer, const APawn* PlayerBeingReported, const EReportCategory Category, const FString& Reason)
{

	// impl 0x1454d0810
	if (!IsCalledOnServerCheck())
	{
		UE_LOG(LogA2Moderation, Error, TEXT("UA2ModerationSubsystem::ReportPlayer: Not running on the server.")); // record 0x148670368 (:25)
		return;
	}
}

