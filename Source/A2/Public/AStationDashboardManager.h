// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UObject/NoExportTypes.h"
#include "AStationDashboardManager.generated.h"

class APawn;
class UA2AnnouncementManagerComponent;
class USceneComponent;

// shipping size 0x380
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AStationDashboardManager : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(ReplicatedUsing=OnRep_StationEvents)
	FStationEventsResponse StationEvents; // 0x02B8
	UPROPERTY(ReplicatedUsing=OnRep_CurrentFleetId)
	FString FleetId; // 0x02C8
	UPROPERTY(ReplicatedUsing=OnRep_CurrentFleetId)
	FString StationId; // 0x02D8
	UPROPERTY(Replicated)
	FFleetConfig Config; // 0x02E8
	UPROPERTY(Instanced)
	TObjectPtr<UA2AnnouncementManagerComponent> AnnouncementManager; // 0x0338
	UPROPERTY(EditDefaultsOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> Root; // 0x0360
	UPROPERTY()
	TObjectPtr<APawn> PendingPlayerToReport; // 0x0368
	UPROPERTY()
	TObjectPtr<APawn> PendingPlayerToBan; // 0x0370
	UPROPERTY()
	TObjectPtr<APawn> PendingPlayerToKick; // 0x0378

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION()
	void OnRep_CurrentFleetId() const; // thunk 0x14539ba10
	UFUNCTION()
	void OnRep_StationEvents() const; // thunk 0x14539ba70
	UFUNCTION()
	void ScheduleEventAnnouncements(const FDateTime& EventTimeUTC, const FString& EventType, const FString& EventLocation); // thunk 0x14539bed0
	UFUNCTION()
	void SetConfig(const FFleetConfig& NewStationConfig); // thunk 0x14539c700
};
