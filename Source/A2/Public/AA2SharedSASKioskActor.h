// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AA2SharedKioskActor.h"
#include "AA2SharedSASKioskActor.generated.h"

class UStaticMeshComponent;

// shipping size 0x370
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2SharedSASKioskActor : public AA2SharedKioskActor
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent; // 0x0308
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TMap<FName, EA2SharedSASPlayerSortType> NameToPlayerSortTypes; // 0x0310

	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnSettingsAndSafetyUpdated(const FA2SettingsAndSafety& NewSettingsAndSafety);
	UFUNCTION()
	void OnSettingsAndSafetyUpdatedIfWidgetShown(const FA2SettingsAndSafety& NewSettingsAndSafety); // thunk 0x14533ca10
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetPlayerSortingType(const EA2SharedSASPlayerSortType Type); // thunk 0x14533cbf0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void UpdateCredits(const FString& Names);
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void UpdatePlayerEntries(const TArray<FA2SettingsAndSafetyPlayerEntry>& Entries);
	UFUNCTION()
	void UpdatePlayers(const TArray<FA2SettingsAndSafetyPlayerEntry>& NewClientVersionOfServerOnlySettingsAndSafety); // thunk 0x14533cea0
	UFUNCTION()
	void UpdatePlayersIfWidgetShown(const TArray<FA2SettingsAndSafetyPlayerEntry>& SettingsAndSafetyPlayerEntries); // thunk 0x14533d000

	AA2SharedSASKioskActor(); // 0x14542b410
	virtual void BeginPlay() override; // 0x145434d00
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // 0x14543d0d0

	// 0x145444000: reads the credits file (Temporary/credits.json) and hands the names to UpdateCredits.
	void LoadCredits();

	// slot 227, 0x145452be0: also refreshes the player list / settings and (re)starts or stops proximity sorting.
	virtual void SetWidgetShown(bool bShown) override;

private:
	EA2SharedSASPlayerSortType PlayerSortType = (EA2SharedSASPlayerSortType)0; // shipping +0x360 (non-reflected). Name INFERRED.
	FTimerHandle ProximitySortTimerHandle;  // shipping +0x368 (SetPlayerSortingType 0x145452060). Name INFERRED.
};
