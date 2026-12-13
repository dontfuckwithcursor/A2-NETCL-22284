// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "OnlineSubsystemMothershipTypes.h"
#include "UA2PlayerModerationComponent.generated.h"

class APawn;

// shipping size 0xA8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2PlayerModerationComponent : public UActorComponent
{
	GENERATED_BODY()

public:

	UFUNCTION(Client, Reliable)
	void Client_KickNicely(const FString& Reason); // thunk 0x1453291f0
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void Server_BanPlayerFromFleet(const APawn* PlayerBeingBanned, const EReportCategory Category, const int32 BanDurationMinutes, const FString& Reason); // thunk 0x145329b10
	UFUNCTION(Server, Reliable)
	void Server_KickMyself(const FString& Reason); // thunk 0x145329c70
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void Server_KickPlayer(const APawn* PlayerBeingKicked, const EReportCategory Category, const FString& Reason); // thunk 0x145329d10
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void Server_MuteAllPlayersForAll(const bool bMute); // thunk 0x145329f90
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void Server_MutePlayerForAll(const APawn* PlayerBeingMuted, const bool bMute, const FString& Reason); // thunk 0x14532a020
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void Server_ReportPlayer(const APawn* PlayerBeingReported, const EReportCategory Category, const FString& Reason); // thunk 0x14532a1f0
};
