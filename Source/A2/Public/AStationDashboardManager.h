// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UObject/NoExportTypes.h"
#include "AStationDashboardManager.generated.h"

// 0x149d7c208, registered by 0x140f18ac0 (default Log, compile-time All); shared by StationDashboardManager.cpp and StationEventBoard.cpp.
A2_API DECLARE_LOG_CATEGORY_EXTERN(LogStationDashboardManager, Log, All);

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

	AStationDashboardManager(); // 0x1454a81d0
	TArray<FStationEventResponse> GetStationEvents() const { return StationEvents.events; } // 0x1454c07a0
	virtual void BeginPlay() override; // 0x1454b1530

	// Non-reflected (CL 31419). +0x2A0: native multicast broadcast by OnRep_StationEvents (bound by AStationEventBoard).
	DECLARE_MULTICAST_DELEGATE(FOnStationEventsUpdated);
	FOnStationEventsUpdated OnStationEventsUpdated; // shipping +0x2A0
	TArray<FTimerHandle> AnnouncementTimers;        // shipping +0x340: timers set by ScheduleEventAnnouncements (cleared on each call)

private:
	void DrawPlayersWindow(); // 0x1454cf540, ImGui window "Gameplay/Players"
	// Native (non-reflected) enums of StationDashboardManager.cpp; names from the parser strings and log text.
	enum class EAnnounceWhen : uint8 { FiveMinuteWarning = 0, StartingNow = 1 };
	enum class EStationEventType : uint8 { None, Competitive, Social, Driftball, Parkour, Climbing, Racing, CaptureTheBeacon, Scraprun };
	enum class EStationEventLocation : uint8 { None, DriftballDistrict, DriftballAnnex, ClubDistrict, ScraprunDistrict, ParkourDistrict, StationSpine };
	static EStationEventType ParseEventType(const FString& EventType);             // 0x1454d9bd0
	static EStationEventLocation ParseEventLocation(const FString& EventLocation); // 0x1454d9950
	// 0x1454cb930: run by the two timers ScheduleEventAnnouncements sets.
	void PlayAnnouncement(EAnnounceWhen When, const FString& EventType, const FString& EventLocation);
};
