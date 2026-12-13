#include "UA2PlayerTeamComponent.h"
#include "Net/UnrealNetwork.h"

void UA2PlayerTeamComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UA2PlayerTeamComponent, GameModeSlot);
	DOREPLIFETIME(UA2PlayerTeamComponent, CurrentPawnTeamIndex);
	DOREPLIFETIME(UA2PlayerTeamComponent, SlotID);
	DOREPLIFETIME(UA2PlayerTeamComponent, PawnCurrentTicket);
}

// native thunk 0x14532dd70
void UA2PlayerTeamComponent::CheckForRaceCondition(ATeamChangeActor* TeamChanger)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14532de00
void UA2PlayerTeamComponent::ClearTeam()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14532de20
void UA2PlayerTeamComponent::Client_ArenaSignUpAlertReceived_Implementation(bool bDroneIncluded, const FVector& ArenaSignUpActorLocation, TSubclassOf<AArenaSignUpDrone> DroneClass)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14532df90
void UA2PlayerTeamComponent::Client_HandleRestrictedMovementOfPlayer_Implementation(const FVector& NewDestination, const float NewMoveSpeed, AModuleSlot* Slot, const bool bKingsCourtKickout, const float NewHoldTimeSeconds)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14532e150
void UA2PlayerTeamComponent::Client_SendVoipAssociations_Implementation(const TArray<TScriptInterface<ITicketHolder>>& SameTeamPawns, const TArray<TScriptInterface<ITicketHolder>>& OtherTeamPawns)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14532e250
void UA2PlayerTeamComponent::Client_TeamClearSuccess_Implementation(bool bResetCurrentTicket, bool bFireSuccessEvent, bool bResetCollisionType)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14532e370
void UA2PlayerTeamComponent::Client_TicketCheckFailure_Implementation(int8 TeamIndex, const FString& TeamChangeSlotID, AModuleSlot* Slot)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14532e4a0
void UA2PlayerTeamComponent::Client_TicketCheckSuccess_Implementation(int32 CurrentTicket, const FTeamColor& TeamColor, int8 TeamIndex, AModuleSlot* Slot, bool bSilent)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14532e6a0
void UA2PlayerTeamComponent::Client_TicketGiveFailure_Implementation()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14532e6c0
void UA2PlayerTeamComponent::Client_TicketGiveSuccess_Implementation(int32 CurrentTicket, bool bSilent)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14532e790
void UA2PlayerTeamComponent::Client_UpdateTeamColors_Implementation(const FTeamColor& TeamColor, int8 TeamIndex)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14532ea50
FTeamColor UA2PlayerTeamComponent::GetPawnCurrentTeamColor() const
{
	// TODO: reconstruct from IDA
	return FTeamColor();
}

// native thunk 0x14375caa0
int32 UA2PlayerTeamComponent::GetPawnCurrentTicket()
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x14532eaa0
FTeamColor UA2PlayerTeamComponent::GetPawnPreferredTeam() const
{
	// TODO: reconstruct from IDA
	return FTeamColor();
}

// native thunk 0x14532eaf0
int8 UA2PlayerTeamComponent::GetPawnTeamIndex() const
{
	// TODO: reconstruct from IDA
	return int8();
}

// native thunk 0x14532eb20
int32 UA2PlayerTeamComponent::GetPawnTeamIndexBlueprint()
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x14532ecd0
void UA2PlayerTeamComponent::GetTicketManagerAndClearTeam(const bool bPawnBeingDestroyed, const bool bResetPawnCollision)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14532eda0
void UA2PlayerTeamComponent::HandleRestrictedMovementOfPlayer(const FVector& NewDestination, const float NewMoveSpeed, AModuleSlot* Slot, const bool bKingsCourtKickout, const float NewHoldTimeSeconds)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14532f350
void UA2PlayerTeamComponent::OnRep_GameModeSlot() const
{
	// TODO: reconstruct from IDA
}

// native thunk 0x143d395c0
void UA2PlayerTeamComponent::Server_ClearPawnTeam_Implementation()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14532f570
void UA2PlayerTeamComponent::Server_NotifyPlayerEnteredArena_Implementation(const FString& NewSlotID)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14532f610
void UA2PlayerTeamComponent::Server_NotifyPlayerLeftArena_Implementation(const FString& NewSlotID)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14532f800
void UA2PlayerTeamComponent::Server_SetPawnTeamIndex_Implementation(const int8 NewTeamIndex)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14532fa30
void UA2PlayerTeamComponent::SetColorAndTeamIndex(const FTeamColor& NewCurrentColor, const int8 NewTeamIndex)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14532fb80
void UA2PlayerTeamComponent::SetColorAndTeamIndex_Blueprint(const FTeamColor& NewCurrentColor, const int32 NewTeamIndex)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14532fcd0
void UA2PlayerTeamComponent::SetPawnCurrentTicket(int32 CurrentTicket)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14532fd60
void UA2PlayerTeamComponent::SetPawnTeamIndex_Blueprint(const int32 NewTeamIndex)
{
	// TODO: reconstruct from IDA
}

