// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1454bf3a0): cited-game function CHANGED since CL 22284 (0x145427900); re-reconstruct from the 31419 binary
// NOTE: Done: GetPlayersByPresence (0x1454bf3a0).
// NOTE: The real vtable is 0x1485514c0 (decomp/virtuals is wrong: the ctor was inlined).
// NOTE: Done (bin1c): slot 89 Deinitialize 0x1454b8cf0, slot 91 OnWorldBeginPlay 0x1454cb880 + handlers. Complete.
// NOTE: Findings: 0x1496fa750 = AAxPlayerState::OnAnyPlayerStateUpdated; 0x1496558a0 / 0x1496558b8 = FGameModeEvents::
// NOTE:   GameModePostLoginEvent / GameModeLogoutEvent (broadcast from AGameModeBase); 0x143d69880 = APlayerState::GetPlayerName.
#include "UA2OnlineRosterSubsystem.h"
#include "AAxPlayerState.h"
#include "GameFramework/GameStateBase.h"
#include "Engine/World.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/PlayerController.h"

// native thunk 0x145322d70
// impl 0x1454bf3a0
TMap<FString, FPlayerPresenceList> UA2OnlineRosterSubsystem::GetPlayersByPresence()
{
	TMap<FString, FPlayerPresenceList> PlayersByPresence;
	UWorld* World = GetWorld();
	if (!World || !World->GetGameState())
	{
		return PlayersByPresence;
	}
	const TArray<TObjectPtr<APlayerState>> PlayerArray = World->GetGameState()->PlayerArray;
	for (APlayerState* PlayerState : PlayerArray)
	{
		AAxPlayerState* AxPlayerState = Cast<AAxPlayerState>(PlayerState);
		if (!AxPlayerState)
		{
			continue;
		}
		if (FPlayerPresenceList* PresenceList = PlayersByPresence.Find(AxPlayerState->PresenceString))
		{
			PresenceList->Players.Add(AxPlayerState);
		}
		else
		{
			FPlayerPresenceList NewList;
			NewList.Players.Add(AxPlayerState);
			PlayersByPresence.Add(AxPlayerState->PresenceString, NewList);
		}
	}
	return PlayersByPresence;
}

// slot 89, shipping 0x1454b8cf0 (no Super call in shipping)
void UA2OnlineRosterSubsystem::Deinitialize()
{
	if (PlayerStateUpdatedHandle.IsValid())
	{
		AAxPlayerState::OnAnyPlayerStateUpdated.Remove(PlayerStateUpdatedHandle);
	}
	if (PostLoginHandle.IsValid())
	{
		FGameModeEvents::GameModePostLoginEvent.Remove(PostLoginHandle);
	}
	if (LogoutHandle.IsValid())
	{
		FGameModeEvents::GameModeLogoutEvent.Remove(LogoutHandle);
	}
}

// slot 91, shipping 0x1454cb880 (no Super call in shipping)
void UA2OnlineRosterSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	PlayerStateUpdatedHandle = AAxPlayerState::OnAnyPlayerStateUpdated.AddUObject(this, &UA2OnlineRosterSubsystem::HandlePlayerStateUpdated);
	PostLoginHandle = FGameModeEvents::GameModePostLoginEvent.AddUObject(this, &UA2OnlineRosterSubsystem::HandlePostLogin);
	LogoutHandle = FGameModeEvents::GameModeLogoutEvent.AddUObject(this, &UA2OnlineRosterSubsystem::HandleLogout);
}

// shipping 0x1454de850
void UA2OnlineRosterSubsystem::HandlePlayerStateUpdated(AAxPlayerState* PlayerState)
{
	UA2OnlineRosterUpdatedDelegate.Broadcast();
}

// shipping 0x1454ac690
void UA2OnlineRosterSubsystem::HandlePostLogin(AGameModeBase* GameMode, APlayerController* NewPlayer)
{
	AAxPlayerState* AxPlayerState = Cast<AAxPlayerState>(NewPlayer->PlayerState);
	if (AxPlayerState && !AxPlayerState->GetPlayerName().IsEmpty())
	{
		UA2OnlineRosterUpdatedDelegate.Broadcast();
	}
}

// shipping 0x1454ac690 (same folded body as HandlePostLogin)
void UA2OnlineRosterSubsystem::HandleLogout(AGameModeBase* GameMode, AController* Exiting)
{
	AAxPlayerState* AxPlayerState = Cast<AAxPlayerState>(Exiting->PlayerState);
	if (AxPlayerState && !AxPlayerState->GetPlayerName().IsEmpty())
	{
		UA2OnlineRosterUpdatedDelegate.Broadcast();
	}
}
