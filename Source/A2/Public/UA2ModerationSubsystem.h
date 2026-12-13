// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "OnlineSubsystemMothershipTypes.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UA2ModerationSubsystem.generated.h"

class APawn;
class APlayerController;

// shipping size 0x50
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2ModerationSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY()
	FString LastKickMessage; // 0x0030
	UPROPERTY()
	TArray<FString> ServerOnlyMuteForAllMothershipIDs; // 0x0040

	UFUNCTION(BlueprintCallable, Category="A2")
	static void BanPlayerFromFleet(const APawn* InstigatingPlayer, const APawn* PlayerBeingBanned, const int32 BanDurationMinutes, const FString& Reason, const EReportCategory Category); // thunk 0x145322440
	UFUNCTION()
	static void DelayedKick(APlayerController* TargetPlayerController, const FString& Reason); // thunk 0x1453226e0
	UFUNCTION(BlueprintCallable, Category="A2")
	FString GetLastKickMessageAndClear(); // thunk 0x145322a20
	UFUNCTION(BlueprintCallable, Category="A2")
	static void KickPlayer(const APawn* InstigatingPlayer, const APawn* PlayerBeingKicked, const FString& Reason); // thunk 0x1453231f0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void KickPlayerServer(const APawn* PlayerBeingKicked, const FString& Reason, const bool bAlsoCreateReport); // thunk 0x145323310
	UFUNCTION(BlueprintCallable, Category="A2")
	void MuteAllPlayersForAll(const APawn* InstigatingPlayer, const bool bMute); // thunk 0x145323430
	UFUNCTION(BlueprintCallable, Category="A2")
	void MutePlayerForAll(const APawn* InstigatingPlayer, const APawn* PlayerBeingMuted, const bool bMute, const FString& Reason); // thunk 0x145323500
	UFUNCTION(BlueprintCallable, Category="A2")
	static void ReportPlayer(const APawn* InstigatingPlayer, const APawn* PlayerBeingReported, const EReportCategory Category, const FString& Reason); // thunk 0x145323eb0
};
