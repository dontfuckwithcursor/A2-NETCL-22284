// @reconstructed (CL 31419)
// CL 31419: the CL 22284 state and logic of this class (stationary positions, occlusion zone, Wwise registration, UA2AudioSubsystem
// registration) moved into UAxSoundComponent; this class keeps the listener-zone occlusion and the audio-zone subscriptions.
// NOTE: The occluding-zone list is a file-scope TArray<FString> (0x149D7B0F8, built by the static initializer 0x140f14200); CL 22284
// NOTE:   kept a per-instance list (7 zones) on the component.
#include "UA2SoundComponent.h"
#include "AAxAudioZone.h"
#include "AVRPawn.h"
#include "Kismet/GameplayStatics.h"

#include "A2Log.h" // LogA2Audio: 0x149D7B360 (static init 0x140f153d0), shared with UA2AnnouncementManagerComponent in CL 31419

// CL 31419 BeginPlay override (bp1.c): the component never needs a render-state update (+0x91 |= 0x80).
void UA2SoundComponent::BeginPlay()
{
	Super::BeginPlay();
	bNeverNeedsRenderUpdate = true;
}

namespace
{
	// 0x149D7B0F8
	TArray<FString> OccludingZones = {
		TEXT("TKB_Prime"), TEXT("TKB_Gateway"), TEXT("TKB_PlazaEast"), TEXT("TKB_PlazaWest"), TEXT("TKB_FieldhouseEast"),
		TEXT("TKB_FieldhouseWest"), TEXT("TKB_Bunker"), TEXT("TKB_Driftplex01"), TEXT("TKB_Driftplex02"), TEXT("TKB_Driftplex03"),
		TEXT("TKB_Driftplex04"), TEXT("TKB_Driftplex05"), TEXT("TKB_Driftplex06"), TEXT("TKB_DriftplexLab") };
}

// ctor 0x1453b8130 (only the UAxSoundComponent ctor)
UA2SoundComponent::UA2SoundComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

// native thunk 0x14533c4c0: the body is empty in shipping (the exec calls a folded empty function).
void UA2SoundComponent::OnLocalPlayerChangedAudioZone(const TArray<AAxAudioZone*>& NewZoneTree)
{
}

// 0x1454165a0 (name INFERRED): RTPC_OcclusionType on this game object.
static void A2SetOcclusionType(UA2SoundComponent* Component, uint8 OcclusionType, int32 InterpolationTimeMs)
{
	Component->SetRTPCValue(nullptr, (float)OcclusionType, InterpolationTimeMs, FString(TEXT("RTPC_OcclusionType"))); // 0x1452af420
}

// native thunk 0x14533cad0, impl 0x1453cdaf0
void UA2SoundComponent::SetOcclusionUsingListenerZone(const FString& listenerOcclusionZone)
{
	if (listenerOcclusionZone.Equals(OcclusionZone, ESearchCase::CaseSensitive))
	{
		A2SetOcclusionType(this, 0, 0);
		return;
	}
	if (OccludingZones.Contains(listenerOcclusionZone)) // 0x141004a60 (case-insensitive)
	{
		A2SetOcclusionType(this, 1, 0);
		return;
	}
	if (listenerOcclusionZone.Equals(FString(TEXT("Default_Zone")), ESearchCase::CaseSensitive) && OccludingZones.Contains(GetOcclusionZone()))
	{
		A2SetOcclusionType(this, 2, 0);
	}
}

// native thunk 0x14533cc70, impl 0x1453ce5b0
void UA2SoundComponent::SubscribeToLocalPlayerChangedAudioZone()
{
	TArray<AActor*> Zones;
	UGameplayStatics::GetAllActorsOfClass(GetOwner(), AAxAudioZone::StaticClass(), Zones); // 0x143909fa0
	TArray<FString> ZoneNames;
	for (AActor* Actor : Zones)
	{
		AAxAudioZone* Zone = Cast<AAxAudioZone>(Actor); // shipping uses the cast result without a null check
		Zone->LocalPlayerChangedAudioZone.AddUniqueDynamic(this, &UA2SoundComponent::OnLocalPlayerChangedAudioZone); // +0x318
		if (ZoneNames.Contains(Zone->AudioZoneName)) // +0x300
		{
			UE_LOG(LogA2Audio, Warning, TEXT("Found duplicate Audio Zone name - these should be unique or Occlusion will break: %s"), *Zone->AudioZoneName);
			Zone->AudioZoneName = FString::FromInt(FMath::RandRange(0, 10000));
			UE_LOG(LogA2Audio, Warning, TEXT("Changed to %s for now"), *Zone->AudioZoneName);
		}
		ZoneNames.Add(Zone->AudioZoneName);
	}
}

// native thunk 0x14533cc90, impl 0x1453cea60
void UA2SoundComponent::SubscribeToPlayerEnterExitArena(AVRPawn* Player)
{
	if (Player != nullptr)
	{
		Player->OnPlayerEnteredArenaNative.AddUObject(this, &UA2SoundComponent::SetOcclusionUsingListenerZone); // pawn +0xF78 (0x1453b1770)
		Player->OnPlayerLeftArenaNative.AddUObject(this, &UA2SoundComponent::SetOcclusionUsingListenerZone);    // pawn +0xF90
	}
}
