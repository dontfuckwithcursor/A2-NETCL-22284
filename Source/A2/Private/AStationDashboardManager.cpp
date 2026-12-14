#include "AStationDashboardManager.h"
#include "Net/UnrealNetwork.h"
#include "UA2SessionSubsystem.h"

void AStationDashboardManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AStationDashboardManager, StationEvents);
	DOREPLIFETIME(AStationDashboardManager, FleetId);
	DOREPLIFETIME(AStationDashboardManager, StationId);
	DOREPLIFETIME(AStationDashboardManager, Config);
}

// native thunk 0x14539ba10
void AStationDashboardManager::OnRep_CurrentFleetId() const
{

	// impl 0x1454cb450
	UA2SessionSubsystem::CurrentFleetId = FleetId;     // +0x2C8
	UA2SessionSubsystem::CurrentStationId = StationId; // +0x2D8
}

// native thunk 0x14539ba70
void AStationDashboardManager::OnRep_StationEvents() const
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14539bed0
void AStationDashboardManager::ScheduleEventAnnouncements(const FDateTime& EventTimeUTC, const FString& EventType, const FString& EventLocation)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14539c700
void AStationDashboardManager::SetConfig(const FFleetConfig& NewStationConfig)
{
	// TODO: reconstruct from IDA
}

