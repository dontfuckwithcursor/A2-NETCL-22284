// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AA2KioskActor.h"
#include "AA2SettingsAndSafetyKioskActor.generated.h"

class AGameModeBase;
class AController;
class UStaticMeshComponent;

// shipping size 0x358
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2SettingsAndSafetyKioskActor : public AA2KioskActor
{
	GENERATED_BODY()
public:
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent; // 0x02F0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TMap<FName, EA2SettingsAndSafetyPlayerSortType> NameToPlayerSortTypes; // 0x02F8

	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnSettingsAndSafetyUpdated(const FA2SettingsAndSafety& NewSettingsAndSafety);
	UFUNCTION()
	void OnSettingsAndSafetyUpdatedIfWidgetShown(const FA2SettingsAndSafety& NewSettingsAndSafety); // thunk 0x14533c950
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetPlayerSortingType(const EA2SettingsAndSafetyPlayerSortType Type); // thunk 0x14533cb70
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void UpdateCredits(const FString& Names);
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void UpdatePlayerEntries(const TArray<FA2SettingsAndSafetyPlayerEntry>& Entries);

	AA2SettingsAndSafetyKioskActor();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void OnPlayerStartedInteracting() override;

private:
	/** 0x145404cb0[22284]: the other (remote) players with a name, sorted by PlayerSortType, handed to UpdatePlayerEntries. */
	void RefreshPlayerEntries();
	/** 0x1453eec90[22284] (name from its logs): ProjectContentDir/Temporary/credits.json -> one name per line -> UpdateCredits. */
	void LoadCredits();
	/** 0x1453efd00[22284]: FGameModeEvents post-login / logout handler; a player with a name refreshes the entries. */
	void HandleGameModePlayerChanged(AGameModeBase* GameMode, AController* Controller);

	FDelegateHandle SettingsDelegateHandleA; // shipping +0x2D8
	FDelegateHandle SettingsDelegateHandleB; // shipping +0x2E0
	EA2SettingsAndSafetyPlayerSortType PlayerSortType = EA2SettingsAndSafetyPlayerSortType::Alphabetic; // shipping +0x348 (22284: +0x338)
	FTimerHandle ProximitySortTimerHandle; // shipping +0x350 (SetPlayerSortingType 0x145451e50). Name INFERRED.
public:
	UFUNCTION()
	void UpdatePlayers(const TArray<FA2SettingsAndSafetyPlayerEntry>& NewClientVersionOfServerOnlySettingsAndSafety); // thunk 0x14533cdf0
	UFUNCTION()
	void UpdatePlayersIfWidgetShown(const TArray<FA2SettingsAndSafetyPlayerEntry>& SettingsAndSafetyPlayerEntries); // thunk 0x14533cf50
};
