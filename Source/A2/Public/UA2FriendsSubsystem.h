// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UA2FriendsSubsystem.generated.h"


// shipping size 0x58
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2FriendsSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FA2GetFriends, const TArray<FA2Friend>&, RefreshedFriends);
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TArray<FA2Friend> Friends; // 0x0030
	UPROPERTY(BlueprintCallable, Category="A2")
	FA2GetFriends OnFriendsRefreshed; // 0x0040
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bShouldCreate = false; // 0x0050

	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void GetFriends();
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetPresenceDeeplinkMessage(const FString& NewDeeplink); // thunk 0x14531a900
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void SetPresenceDeeplinkMessage_BP(const FString& NewDeeplink);
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetPresenceDestination(const FString& NewDestinationApiName); // thunk 0x14531a9a0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void SetPresenceDestination_BP(const FString& NewDestinationApiName);
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetPresenceLobbyID(const FString& NewLobbyID); // thunk 0x14531aa40
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void SetPresenceLobbyID_BP(const FString& NewLobbyID);
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetPresenceMatchID(const FString& NewMatchID); // thunk 0x14531aae0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void SetPresenceMatchID_BP(const FString& NewMatchID);
};
