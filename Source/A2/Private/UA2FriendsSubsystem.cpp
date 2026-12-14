#include "UA2FriendsSubsystem.h"

// native thunk 0x14531a900
// slot impl 0x145318900: forwards to the Blueprint event (FindFunctionChecked + ProcessEvent)
void UA2FriendsSubsystem::SetPresenceDeeplinkMessage(const FString& NewDeeplink)
{
	SetPresenceDeeplinkMessage_BP(NewDeeplink);
}

// native thunk 0x14531a9a0
// slot impl 0x1453189b0: forwards to the Blueprint event (FindFunctionChecked + ProcessEvent)
void UA2FriendsSubsystem::SetPresenceDestination(const FString& NewDestinationApiName)
{
	SetPresenceDestination_BP(NewDestinationApiName);
}

// native thunk 0x14531aa40
// slot impl 0x145318a60: forwards to the Blueprint event (FindFunctionChecked + ProcessEvent)
void UA2FriendsSubsystem::SetPresenceLobbyID(const FString& NewLobbyID)
{
	SetPresenceLobbyID_BP(NewLobbyID);
}

// native thunk 0x14531aae0
// slot impl 0x145318b10: forwards to the Blueprint event (FindFunctionChecked + ProcessEvent)
void UA2FriendsSubsystem::SetPresenceMatchID(const FString& NewMatchID)
{
	SetPresenceMatchID_BP(NewMatchID);
}

