#include "UA2PlayerModerationComponent.h"
#include "UA2ModerationSubsystem.h"
#include "A2Log.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/GameSession.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"

// native thunk 0x1453291f0
void UA2PlayerModerationComponent::Client_KickNicely_Implementation(const FString& Reason)
{

	// impl 0x1454b3bb0: keep the reason for the main menu, then ask the server to drop this client
	UE_LOG(LogA2Moderation, Log, TEXT("Client %s returned to main menu. Reason: %s"), *GetName(), *Reason); // :87
	if (UA2ModerationSubsystem* ModerationSubsystem = GetWorld()->GetGameInstance()->GetSubsystem<UA2ModerationSubsystem>())
	{
		ModerationSubsystem->LastKickMessage = Reason; // +0x30
	}
	Server_KickMyself(Reason); // RPC 0x145328470
}

// native thunk 0x145329b10
void UA2PlayerModerationComponent::Server_BanPlayerFromFleet_Implementation(const APawn* PlayerBeingBanned, const EReportCategory Category, const int32 BanDurationMinutes, const FString& Reason)
{

	// impl 0x1454d43a0: GetOwningPawn (inlined; its log line is per call site, :45)
	const APawn* OwningPawn = Cast<APawn>(GetOwner());
	if (!IsValid(OwningPawn))
	{
		UE_LOG(LogA2Moderation, Error, TEXT("UA2PlayerModerationComponent::GetOwningPawn: Owner is not a valid Pawn"));
		return;
	}
	UA2ModerationSubsystem::BanPlayerFromFleet(OwningPawn, PlayerBeingBanned, BanDurationMinutes, Reason, Category);
}

// native thunk 0x145329c70
void UA2PlayerModerationComponent::Server_KickMyself_Implementation(const FString& Reason)
{

	// impl 0x1454d44e0
	AGameSession* GameSession = GetWorld()->GetAuthGameMode()->GameSession; // World +0x158, +0x2F8
	if (GameSession == nullptr)
	{
		UE_LOG(LogA2Moderation, Error, TEXT("No GameSession found!")); // :101
		return;
	}
	const APawn* OwningPawn = Cast<APawn>(GetOwner());
	if (!IsValid(OwningPawn))
	{
		UE_LOG(LogA2Moderation, Error, TEXT("UA2PlayerModerationComponent::Server_KickMyself: Owner is not a valid Pawn")); // :107
		return;
	}
	APlayerController* PlayerController = Cast<APlayerController>(OwningPawn->Controller); // +0x2D8
	if (PlayerController == nullptr)
	{
		UE_LOG(LogA2Moderation, Error, TEXT("No PlayerController found!")); // :114
		return;
	}
	GameSession->KickPlayer(PlayerController, FText::FromString(Reason)); // vtable +0x798
}

// native thunk 0x145329d10
void UA2PlayerModerationComponent::Server_KickPlayer_Implementation(const APawn* PlayerBeingKicked, const EReportCategory Category, const FString& Reason)
{

	// impl 0x1454d4680: GetOwningPawn (inlined; its log line is per call site, :34)
	const APawn* OwningPawn = Cast<APawn>(GetOwner());
	if (!IsValid(OwningPawn))
	{
		UE_LOG(LogA2Moderation, Error, TEXT("UA2PlayerModerationComponent::GetOwningPawn: Owner is not a valid Pawn"));
		return;
	}
	UA2ModerationSubsystem::KickPlayer(OwningPawn, PlayerBeingKicked, Reason);
}

// native thunk 0x145329f90
void UA2PlayerModerationComponent::Server_MuteAllPlayersForAll_Implementation(const bool bMute)
{

	// impl 0x1454d4730: GetOwningPawn (inlined; its log line is per call site, :73)
	const APawn* OwningPawn = Cast<APawn>(GetOwner());
	if (!IsValid(OwningPawn))
	{
		UE_LOG(LogA2Moderation, Error, TEXT("UA2PlayerModerationComponent::GetOwningPawn: Owner is not a valid Pawn"));
		return;
	}
	UA2ModerationSubsystem* ModerationSubsystem = GetWorld()->GetGameInstance()->GetSubsystem<UA2ModerationSubsystem>(); // GameInstance +0x1D8, 0x145497e30
	if (ModerationSubsystem == nullptr)
	{
		UE_LOG(LogA2Moderation, Error, TEXT("UA2PlayerModerationComponent::GetOwningPawn: ModerationSubsystem is not valid")); // :79
		return;
	}
	ModerationSubsystem->MuteAllPlayersForAll(OwningPawn, bMute);
}

// native thunk 0x14532a020
void UA2PlayerModerationComponent::Server_MutePlayerForAll_Implementation(const APawn* PlayerBeingMuted, const bool bMute, const FString& Reason)
{

	// impl 0x1454d4810: GetOwningPawn (inlined; its log line is per call site, :56)
	const APawn* OwningPawn = Cast<APawn>(GetOwner());
	if (!IsValid(OwningPawn))
	{
		UE_LOG(LogA2Moderation, Error, TEXT("UA2PlayerModerationComponent::GetOwningPawn: Owner is not a valid Pawn"));
		return;
	}
	UA2ModerationSubsystem* ModerationSubsystem = GetWorld()->GetGameInstance()->GetSubsystem<UA2ModerationSubsystem>(); // GameInstance +0x1D8, 0x145497e30
	if (ModerationSubsystem == nullptr)
	{
		UE_LOG(LogA2Moderation, Error, TEXT("UA2PlayerModerationComponent::GetOwningPawn: ModerationSubsystem is not valid")); // :62
		return;
	}
	ModerationSubsystem->MutePlayerForAll(OwningPawn, PlayerBeingMuted, bMute, Reason);
}

// native thunk 0x14532a1f0
void UA2PlayerModerationComponent::Server_ReportPlayer_Implementation(const APawn* PlayerBeingReported, const EReportCategory Category, const FString& Reason)
{

	// impl 0x1454d4a40: GetOwningPawn (inlined; its log line is per call site, :23)
	const APawn* OwningPawn = Cast<APawn>(GetOwner());
	if (!IsValid(OwningPawn))
	{
		UE_LOG(LogA2Moderation, Error, TEXT("UA2PlayerModerationComponent::GetOwningPawn: Owner is not a valid Pawn"));
		return;
	}
	UA2ModerationSubsystem::ReportPlayer(OwningPawn, PlayerBeingReported, Category, Reason);
}

