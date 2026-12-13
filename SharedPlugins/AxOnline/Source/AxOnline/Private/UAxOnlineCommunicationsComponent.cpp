#include "UAxOnlineCommunicationsComponent.h"

// native thunk 0x14400b6b0
void UAxOnlineCommunicationsComponent::ForceVivoxReconnect_Implementation()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145219680
void UAxOnlineCommunicationsComponent::ReceiveChannelJoinTokens_Implementation(const FString& spatialJoinToken, const FString& spatialChannelId, const FString& pTTJoinToken, const FString& pTTChannelId, const FString& echoJoinToken, const FString& echoChannelId)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1452198e0
void UAxOnlineCommunicationsComponent::ReceivePrivateChannelJoinTokens_Implementation(const FString& spatialJoinToken, const FString& spatialChannelId, const FString& pTTJoinToken, const FString& pTTChannelId, const FString& echoJoinToken, const FString& echoChannelId)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145219b40
void UAxOnlineCommunicationsComponent::ReceiveVivoxLoginToken_Implementation(const FString& LoginToken)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145219be0
void UAxOnlineCommunicationsComponent::RequestChannelJoinTokens_Implementation(const FString& AccountId)
{
	// TODO: reconstruct from IDA
}

bool UAxOnlineCommunicationsComponent::RequestChannelJoinTokens_Validate(const FString& AccountId)
{
	return true;
}

// native thunk 0x145219ca0
void UAxOnlineCommunicationsComponent::RequestPrivateChannelJoinTokens_Implementation(const FString& AccountId, const FString& GameModeID)
{
	// TODO: reconstruct from IDA
}

bool UAxOnlineCommunicationsComponent::RequestPrivateChannelJoinTokens_Validate(const FString& AccountId, const FString& GameModeID)
{
	return true;
}

// native thunk 0x145219dc0
void UAxOnlineCommunicationsComponent::RequestVivoxLoginToken_Implementation(const FString& AccountId)
{
	// TODO: reconstruct from IDA
}

bool UAxOnlineCommunicationsComponent::RequestVivoxLoginToken_Validate(const FString& AccountId)
{
	return true;
}

// native thunk 0x145219e80
void UAxOnlineCommunicationsComponent::UpdateVivoxPositionalSettings_Implementation(const int32 AudibleDistnace, const int32 ConversationDistance, const double FadeIntenisty, const int32 FadeModel)
{
	// TODO: reconstruct from IDA
}

