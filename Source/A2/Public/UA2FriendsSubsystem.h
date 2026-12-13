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
	// CL 31419: the four presence setters are virtual (slots 90-93, declared in slot order; the thunks call through vtable +0x2D0..+0x2E8).
	UFUNCTION(BlueprintCallable, Category="A2")
	virtual void SetPresenceDestination(const FString& NewDestinationApiName); // thunk 0x14531a9a0, slot 90 -> 0x1453189b0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void SetPresenceDestination_BP(const FString& NewDestinationApiName);
	UFUNCTION(BlueprintCallable, Category="A2")
	virtual void SetPresenceDeeplinkMessage(const FString& NewDeeplink); // thunk 0x14531a900, slot 91 -> 0x145318900
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void SetPresenceDeeplinkMessage_BP(const FString& NewDeeplink);
	UFUNCTION(BlueprintCallable, Category="A2")
	virtual void SetPresenceLobbyID(const FString& NewLobbyID); // thunk 0x14531aa40, slot 92 -> 0x145318a60
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void SetPresenceLobbyID_BP(const FString& NewLobbyID);
	UFUNCTION(BlueprintCallable, Category="A2")
	virtual void SetPresenceMatchID(const FString& NewMatchID); // thunk 0x14531aae0, slot 93 -> 0x145318b10
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void SetPresenceMatchID_BP(const FString& NewMatchID);
};
