// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AxOnlineTypes.h"
#include "Components/ActorComponent.h"
#include "UAxOnlineCommunicationsComponent.generated.h"

class APawn;
class UCameraComponent;

// shipping size 0x1A8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class AXONLINE_API UAxOnlineCommunicationsComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(Transient)
	TObjectPtr<APawn> LocalPawn; // 0x00A8
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UCameraComponent> LocalCamera; // 0x00B0
	UPROPERTY(EditAnywhere, Category="A2")
	bool DrawDebug = false; // 0x00B8

	UFUNCTION(Client, Reliable)
	void ForceVivoxReconnect(); // thunk 0x14400b6b0
	UFUNCTION(Client, Reliable)
	void ReceiveChannelJoinTokens(const FString& spatialJoinToken, const FString& spatialChannelId, const FString& pTTJoinToken, const FString& pTTChannelId, const FString& echoJoinToken, const FString& echoChannelId); // thunk 0x145219680
	UFUNCTION(Client, Reliable)
	void ReceivePrivateChannelJoinTokens(const FString& spatialJoinToken, const FString& spatialChannelId, const FString& pTTJoinToken, const FString& pTTChannelId, const FString& echoJoinToken, const FString& echoChannelId); // thunk 0x1452198e0
	UFUNCTION(Client, Reliable)
	void ReceiveVivoxLoginToken(const FString& LoginToken); // thunk 0x145219b40
	UFUNCTION(Server, Reliable, WithValidation)
	void RequestChannelJoinTokens(const FString& AccountId); // thunk 0x145219be0
	UFUNCTION(Server, Reliable, WithValidation)
	void RequestPrivateChannelJoinTokens(const FString& AccountId, const FString& GameModeID); // thunk 0x145219ca0
	UFUNCTION(Server, Reliable, WithValidation)
	void RequestVivoxLoginToken(const FString& AccountId); // thunk 0x145219dc0
	UFUNCTION(Server, Reliable)
	void UpdateVivoxPositionalSettings(const int32 AudibleDistnace, const int32 ConversationDistance, const double FadeIntenisty, const int32 FadeModel); // thunk 0x145219e80
};
