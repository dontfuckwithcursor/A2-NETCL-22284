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
	virtual void OnPlayerStoppedInteracting() override; // slot 227, 0x145441d50
	virtual void OnPlayerStartedInteracting() override; // slot 228, 0x145453c70

private:
	/** 0x145443660 (name from its logs): ProjectContentDir/Temporary/credits.json -> one name per line -> UpdateCredits. */
	void LoadCredits();

	EA2SettingsAndSafetyPlayerSortType PlayerSortType = EA2SettingsAndSafetyPlayerSortType::Alphabetic; // shipping +0x348 (22284: +0x338)
	FTimerHandle ProximitySortTimerHandle; // shipping +0x350 (SetPlayerSortingType 0x145451e50). Name INFERRED.
public:
	UFUNCTION()
	void UpdatePlayers(const TArray<FA2SettingsAndSafetyPlayerEntry>& NewClientVersionOfServerOnlySettingsAndSafety); // thunk 0x14533cdf0
	UFUNCTION()
	void UpdatePlayersIfWidgetShown(const TArray<FA2SettingsAndSafetyPlayerEntry>& SettingsAndSafetyPlayerEntries); // thunk 0x14533cf50
};
