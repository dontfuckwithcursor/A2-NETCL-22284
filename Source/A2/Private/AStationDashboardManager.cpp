#include "AStationDashboardManager.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"
#include "UA2SessionSubsystem.h"
#include "UA2StationDashboardSubsystem.h"
#include "UImGuiManager.h"
#include "TimerManager.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "AAxGameState.h"
#include "UA2AnnouncementManagerComponent.h"

// LogStationDashboardManager: category 0x149d7c208, registered by 0x140f18ac0 (default Log (5), compile-time All (7)).
DEFINE_LOG_CATEGORY(LogStationDashboardManager);

// 0x1454a81d0
AStationDashboardManager::AStationDashboardManager()
{
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root")); // +0x360
	SetRootComponent(Root);                                       // 0x143510cc0
	bReplicates = true;                                           // +0x67 |= 8
	bAlwaysRelevant = true;                                       // +0x64 |= 8
	PrimaryActorTick.bCanEverTick = true;                         // +0x3A |= 2
}

// slot 114, 0x1454b1530
void AStationDashboardManager::BeginPlay()
{
	Super::BeginPlay(); // 0x1434e8890
	UA2StationDashboardSubsystem* Dashboard = GetGameInstance()->GetSubsystem<UA2StationDashboardSubsystem>(); // 0x1454980b0
	Dashboard->StationDashboardManager = this; // +0xF0
	UImGuiManager* ImGuiManager = GetWorld()->GetSubsystem<UImGuiManager>();
	ImGuiManager->RegisterWindow("Gameplay/Players", this, FSimpleDelegate::CreateUObject(this, &AStationDashboardManager::DrawPlayersWindow),
		FImGuiWindowInstanceNameDelegate()); // 0x144620930
}

void AStationDashboardManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AStationDashboardManager, StationEvents);
	DOREPLIFETIME(AStationDashboardManager, FleetId);
	DOREPLIFETIME(AStationDashboardManager, StationId);
	DOREPLIFETIME(AStationDashboardManager, Config);
}

// native thunk 0x14539ba10
void AStationDashboardManager::OnRep_CurrentFleetId() const
{

	// impl 0x1454cb450
	UA2SessionSubsystem::CurrentFleetId = FleetId;     // +0x2C8
	UA2SessionSubsystem::CurrentStationId = StationId; // +0x2D8
}

// native thunk 0x14539ba70
void AStationDashboardManager::OnRep_StationEvents() const
{

	// impl 0x1454cb820
	if (OnStationEventsUpdated.IsBound())
	{
		OnStationEventsUpdated.Broadcast();
	}
	else
	{
		UE_LOG(LogStationDashboardManager, Warning, TEXT("Delegate is not bound")); // StationDashboardManager.cpp:831
	}
}

// native thunk 0x14539bed0
void AStationDashboardManager::ScheduleEventAnnouncements(const FDateTime& EventTimeUTC, const FString& EventType, const FString& EventLocation)
{

	// impl 0x1454d1de0
	for (FTimerHandle& Handle : AnnouncementTimers)
	{
		FTimerManager& TimerManager = GetWorld()->GetTimerManager(); // 0x144029540
		if (TimerManager.TimerExists(Handle)) // 0x143fada60
		{
			TimerManager.ClearTimer(Handle); // 0x143fb8fa0
		}
	}
	AnnouncementTimers.Empty();

	const FDateTime WarningTime = EventTimeUTC - FTimespan(0, 5, 0);
	const FDateTime Now = FDateTime::UtcNow(); // 0x141105e50
	const float WarningDelay = (float)((double)((WarningTime - Now).GetTicks()) * 0.0000001);
	if (WarningDelay > 0.f)
	{
		FTimerHandle Handle;
		GetWorld()->GetTimerManager().SetTimer(Handle, FTimerDelegate::CreateWeakLambda(this, [this, EventLocation, EventType]()
		{
			PlayAnnouncement(EAnnounceWhen::FiveMinuteWarning, EventType, EventLocation); // 0x1454bb6a0
		}), WarningDelay, false, -1.f); // 0x143fb9430
		AnnouncementTimers.Add(Handle);
		UE_LOG(LogStationDashboardManager, Log, TEXT("5-minute warning event announcement scheduled for %s"), *WarningTime.ToString()); // :134
	}
	else
	{
		UE_LOG(LogStationDashboardManager, Warning, TEXT("5-minute warning time %s has already passed"), *WarningTime.ToString()); // :139
	}

	const float StartDelay = (float)((double)((EventTimeUTC - Now).GetTicks()) * 0.0000001);
	if (StartDelay > 0.f)
	{
		FTimerHandle Handle;
		GetWorld()->GetTimerManager().SetTimer(Handle, FTimerDelegate::CreateWeakLambda(this, [this, EventLocation, EventType]()
		{
			PlayAnnouncement(EAnnounceWhen::StartingNow, EventType, EventLocation); // 0x1454bb6c0
		}), StartDelay, false, -1.f);
		AnnouncementTimers.Add(Handle);
		UE_LOG(LogStationDashboardManager, Log, TEXT("Event start announcement scheduled for %s"), *EventTimeUTC.ToString()); // :152
	}
	else
	{
		UE_LOG(LogStationDashboardManager, Warning, TEXT("Event start time %s has already passed"), *EventTimeUTC.ToString()); // :157
	}
}

// native thunk 0x14539c700
void AStationDashboardManager::SetConfig(const FFleetConfig& NewStationConfig)
{

	// impl 0x1454d4e10
	Config = NewStationConfig;
	MARK_PROPERTY_DIRTY_FROM_NAME(AStationDashboardManager, Config, this); // rep index 13 (0x141e31d10)
}

// 0x1454d9bd0 (case-insensitive compares)
AStationDashboardManager::EStationEventType AStationDashboardManager::ParseEventType(const FString& EventType)
{
	if (EventType == FString(TEXT("competitive"))) { return EStationEventType::Competitive; }
	if (EventType == FString(TEXT("social"))) { return EStationEventType::Social; }
	if (EventType == FString(TEXT("driftball"))) { return EStationEventType::Driftball; }
	if (EventType == FString(TEXT("parkour"))) { return EStationEventType::Parkour; }
	if (EventType == FString(TEXT("climbing"))) { return EStationEventType::Climbing; }
	if (EventType == FString(TEXT("racing"))) { return EStationEventType::Racing; }
	if (EventType == FString(TEXT("capture_the_beacon"))) { return EStationEventType::CaptureTheBeacon; }
	return EventType == FString(TEXT("scraprun")) ? EStationEventType::Scraprun : EStationEventType::None;
}

// 0x1454d9950
AStationDashboardManager::EStationEventLocation AStationDashboardManager::ParseEventLocation(const FString& EventLocation)
{
	if (EventLocation == FString(TEXT("driftball_district"))) { return EStationEventLocation::DriftballDistrict; }
	if (EventLocation == FString(TEXT("driftball_annex"))) { return EStationEventLocation::DriftballAnnex; }
	if (EventLocation == FString(TEXT("club_district"))) { return EStationEventLocation::ClubDistrict; }
	if (EventLocation == FString(TEXT("scraprun_district"))) { return EStationEventLocation::ScraprunDistrict; }
	if (EventLocation == FString(TEXT("parkour_district"))) { return EStationEventLocation::ParkourDistrict; }
	return EventLocation == FString(TEXT("station_spine")) ? EStationEventLocation::StationSpine : EStationEventLocation::None;
}

// 0x1454cb930. Every announcement takes the location mapped to EDistrictAudioZone (Club and Parkour swap order).
void AStationDashboardManager::PlayAnnouncement(EAnnounceWhen When, const FString& EventType, const FString& EventLocation)
{
	const EStationEventType Type = ParseEventType(EventType);
	const EStationEventLocation Location = ParseEventLocation(EventLocation);
	AGameStateBase* GameState = GetWorld()->GetGameState(); // 0x14390b540
	if (GameState == nullptr)
	{
		UE_LOG(LogStationDashboardManager, Error, TEXT("Could not get GameState")); // :172
		return;
	}
	AAxGameState* AxGameState = Cast<AAxGameState>(GameState);
	if (AxGameState == nullptr)
	{
		UE_LOG(LogStationDashboardManager, Error, TEXT("GameState is not an AxGameState")); // :813
		return;
	}
	UA2AnnouncementManagerComponent* Announcer = AxGameState->AnnouncementManagerComponent; // 0x14543f960 (+0x398)
	if (Announcer == nullptr)
	{
		UE_LOG(LogStationDashboardManager, Error, TEXT("Could not get AnnouncementManagerComponent from AxGameState")); // :808
		return;
	}
	auto Zone = [Location]() -> EDistrictAudioZone
	{
		switch (Location)
		{
		case EStationEventLocation::DriftballDistrict: return EDistrictAudioZone::DRIFTBALLDISTRICT;
		case EStationEventLocation::DriftballAnnex: return EDistrictAudioZone::DRIFTBALLANNEX;
		case EStationEventLocation::ClubDistrict: return EDistrictAudioZone::CLUB;
		case EStationEventLocation::ScraprunDistrict: return EDistrictAudioZone::SCRAPRUN;
		case EStationEventLocation::ParkourDistrict: return EDistrictAudioZone::PARKOUR;
		case EStationEventLocation::StationSpine: return EDistrictAudioZone::STATIONSPINE;
		default: return EDistrictAudioZone::GENERAL;
		}
	};
	const bool bKnownLocation = (uint8)Location <= (uint8)EStationEventLocation::StationSpine;

	if (When == EAnnounceWhen::StartingNow)
	{
		if (!bKnownLocation)
		{
			UE_LOG(LogStationDashboardManager, Error, TEXT("PlayAnnouncement logic tree should never get here: StartingNow")); // :493
			return;
		}
		Announcer->CommunityEventStartingNow(Zone()); // 0x1453f0a20
		return;
	}
	if (When != EAnnounceWhen::FiveMinuteWarning)
	{
		UE_LOG(LogStationDashboardManager, Error, TEXT("Unhandled 'AnnounceWhen' enum")); // :803
		return;
	}

	switch (Type)
	{
	case EStationEventType::None:
		if (Location == EStationEventLocation::None)
		{
			return;
		}
		if (!bKnownLocation)
		{
			UE_LOG(LogStationDashboardManager, Error, TEXT("PlayAnnouncement logic tree should never get here: None")); // :211
			return;
		}
		Announcer->CommunityEventStartingSoon(Zone()); // 0x1453f0b70
		return;
	case EStationEventType::Competitive:
		switch (Location)
		{
		case EStationEventLocation::None:
			UE_LOG(LogStationDashboardManager, Warning, TEXT("StationSpine is not available for this event type")); // :236
			return;
		case EStationEventLocation::StationSpine:
			UE_LOG(LogStationDashboardManager, Warning, TEXT("StationSpine is not available for this event type")); // :234
			return;
		default:
			if (!bKnownLocation)
			{
				UE_LOG(LogStationDashboardManager, Error, TEXT("PlayAnnouncement logic tree should never get here: Competitive")); // :238
				return;
			}
			Announcer->CompetitiveEventStartingSoon(Zone()); // 0x1453f0e50
			return;
		}
	case EStationEventType::Social:
		switch (Location)
		{
		case EStationEventLocation::None:
			UE_LOG(LogStationDashboardManager, Warning, TEXT("None is not available for this event type")); // :263
			return;
		case EStationEventLocation::DriftballAnnex:
			UE_LOG(LogStationDashboardManager, Warning, TEXT("DriftballAnnex is not available for this event type")); // :249
			return;
		default:
			if (!bKnownLocation)
			{
				UE_LOG(LogStationDashboardManager, Error, TEXT("PlayAnnouncement logic tree should never get here: Social")); // :265
				return;
			}
			Announcer->SocialEventStartingSoon(Zone()); // 0x145418820
			return;
		}
	case EStationEventType::Driftball:
		UE_LOG(LogStationDashboardManager, Error, TEXT("No voicelines available for event type: Driftball")); // :298
		return;
	case EStationEventType::Parkour:
		switch (Location)
		{
		case EStationEventLocation::None:
			UE_LOG(LogStationDashboardManager, Warning, TEXT("None is not available for this event type")); // :318
			return;
		case EStationEventLocation::DriftballDistrict:
			UE_LOG(LogStationDashboardManager, Warning, TEXT("DriftballDistrict is not available for this event type")); // :304
			return;
		case EStationEventLocation::DriftballAnnex:
			UE_LOG(LogStationDashboardManager, Warning, TEXT("DriftballAnnex is not available for this event type")); // :306
			return;
		case EStationEventLocation::ClubDistrict:
			Announcer->ParkourEventStartingSoon(EDistrictAudioZone::CLUB); // 0x14540b3a0
			return;
		case EStationEventLocation::ScraprunDistrict:
			UE_LOG(LogStationDashboardManager, Warning, TEXT("ScraprunDistrict is not available for this event type")); // :311
			return;
		case EStationEventLocation::ParkourDistrict:
			Announcer->ParkourEventStartingSoon(EDistrictAudioZone::PARKOUR);
			return;
		case EStationEventLocation::StationSpine:
			UE_LOG(LogStationDashboardManager, Warning, TEXT("StationSpine is not available for this event type")); // :316
			return;
		default:
			UE_LOG(LogStationDashboardManager, Error, TEXT("PlayAnnouncement logic tree should never get here: Parkour")); // :320
			return;
		}
	case EStationEventType::Climbing:
		UE_LOG(LogStationDashboardManager, Error, TEXT("No voicelines available for event type: Climbing")); // :353
		return;
	case EStationEventType::Racing:
		switch (Location)
		{
		case EStationEventLocation::None:
			UE_LOG(LogStationDashboardManager, Warning, TEXT("None is not available for this event type")); // :376
			return;
		case EStationEventLocation::DriftballAnnex:
			UE_LOG(LogStationDashboardManager, Warning, TEXT("DriftballAnnex is not available for this event type")); // :362
			return;
		default:
			if (!bKnownLocation)
			{
				UE_LOG(LogStationDashboardManager, Error, TEXT("PlayAnnouncement logic tree should never get here: Racing")); // :378
				return;
			}
			Announcer->RacingEventStartingSoon(Zone()); // 0x14540e040
			return;
		}
	case EStationEventType::CaptureTheBeacon:
		switch (Location)
		{
		case EStationEventLocation::None:
			UE_LOG(LogStationDashboardManager, Warning, TEXT("None is not available for this event type")); // :402
			return;
		case EStationEventLocation::DriftballAnnex:
			UE_LOG(LogStationDashboardManager, Warning, TEXT("DriftballAnnex is not available for this event type")); // :389
			return;
		case EStationEventLocation::ScraprunDistrict:
			UE_LOG(LogStationDashboardManager, Warning, TEXT("ScraprunDistrict is not available for this event type")); // :394
			return;
		default:
			if (!bKnownLocation)
			{
				UE_LOG(LogStationDashboardManager, Error, TEXT("PlayAnnouncement logic tree should never get here: CaptureTheBeacon")); // :404
				return;
			}
			Announcer->CaptureTheBeaconEventStartingSoon(Zone()); // 0x1453ef230
			return;
		}
	case EStationEventType::Scraprun:
		if (bKnownLocation)
		{
			Announcer->ScraprunStartsIn5Minutes();
		}
		return;
	default:
		if (Location == EStationEventLocation::None)
		{
			UE_LOG(LogStationDashboardManager, Warning, TEXT("None is not available for this event type")); // :459
			return;
		}
		if (!bKnownLocation)
		{
			UE_LOG(LogStationDashboardManager, Error, TEXT("PlayAnnouncement logic tree should never get here: default")); // :461
			return;
		}
		Announcer->CommunityEventStartsIn5Mins(Zone()); // 0x1453f0cb0
		return;
	}
}

// 0x1454cf540: ImGui "Gameplay/Players" moderation table (search box at +0x350, columns Player Name / Location / Mute / Report /
// Grant Featured Cosmetic / ...; mute via UA2VOIPSubsystem 0x1454c80f0, gated by dashboard permissions 35 and 30).
// TODO(ida31419 0x1454cf540): debug UI body (0x12c6 bytes) not reconstructed yet.
void AStationDashboardManager::DrawPlayersWindow()
{
}
