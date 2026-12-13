#include "AA2CTFManager.h"
#include "Net/UnrealNetwork.h"

void AA2CTFManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AA2CTFManager, MatchConfig);
	DOREPLIFETIME(AA2CTFManager, TeamConfigs);
	DOREPLIFETIME(AA2CTFManager, TeamRuntimes);
	DOREPLIFETIME(AA2CTFManager, GameState);
	DOREPLIFETIME(AA2CTFManager, EndReason);
}

// native thunk 0x1434525e0
void AA2CTFManager::BroadcastStaleSetup_Implementation()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14349d700
void AA2CTFManager::BroadcastStaleSetupWarning_Implementation()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145314040
TArray<AA2CTFBase*> AA2CTFManager::GetAllBases() const
{
	// TODO: reconstruct from IDA
	return TArray<AA2CTFBase*>();
}

// native thunk 0x1453140c0
TArray<ACTFBall*> AA2CTFManager::GetAllFlags() const
{
	// TODO: reconstruct from IDA
	return TArray<ACTFBall*>();
}

// native thunk 0x145314500
FA2CTFTeamConfig AA2CTFManager::GetTeamConfigFromIndex(int32 TeamIndex)
{
	// TODO: reconstruct from IDA
	return FA2CTFTeamConfig();
}

// native thunk 0x145314680
FA2CTFTeamRuntime AA2CTFManager::GetTeamRuntimeFromIndex(int32 TeamIndex)
{
	// TODO: reconstruct from IDA
	return FA2CTFTeamRuntime();
}

// native thunk 0x145314760
void AA2CTFManager::HandleConfigChanged()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1453147e0
bool AA2CTFManager::IsOnTeam(int32 TeamIndex, const AVRPawn* Pawn) const
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x1453148b0
void AA2CTFManager::JoinTeam(int32 TeamIndex, AVRPawn* Pawn)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145314980
void AA2CTFManager::LeaveTeam(int32 TeamIndex, AVRPawn* Pawn)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145314a50
void AA2CTFManager::OnCountdownTimerComplete()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145314f30
void AA2CTFManager::OnGameTimerComplete()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145315210
void AA2CTFManager::OnPostGameTimerComplete()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145315230
void AA2CTFManager::OnRep_GameState(ECTFGameState OldState)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1453152b0
void AA2CTFManager::OnRep_TeamConfigs()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1453152d0
void AA2CTFManager::OnRep_TeamRuntimes(const TArray<FA2CTFTeamRuntime>& OldTeamRuntimes)
{
	// TODO: reconstruct from IDA
}

