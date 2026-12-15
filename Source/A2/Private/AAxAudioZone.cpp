#include "AAxAudioZone.h"
#include "GameFramework/Pawn.h"
#include "Algo/Sort.h"
#include "Components/BrushComponent.h"

// ctor 0x1453e0460 (Super = AAkSpatialAudioVolume 0x1452b73d0)
AAxAudioZone::AAxAudioZone(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	AudioZoneName = TEXT("AudioZone"); // +0x300
	Volume = 0.f;                      // +0x310
	if (UBrushComponent* Brush = GetBrushComponent()) // +0x2B8
	{
		UE_LOG(LogTemp, Warning, TEXT("BrushComponent exists: %s"), *Brush->GetName()); // record 0x148655e28 (AxAudioZone.cpp:15)
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("BrushComponent is NULL!")); // record 0x148655ec0 (:19)
	}
}

// shipping 0x1453fcbb0: the audio zones the pawn now overlaps (on leave, minus this zone), sorted by ascending Volume (+0x310;
// Algo::Sort 0x1453d7ab0)
static TArray<AAxAudioZone*> GetOverlappingAudioZones(AAxAudioZone* Zone, AActor* OtherActor, bool bEntering)
{
	TArray<AActor*> OverlappingActors;
	OtherActor->GetOverlappingActors(OverlappingActors, AAxAudioZone::StaticClass());
	if (!bEntering)
	{
		OverlappingActors.Remove(Zone);
	}
	TArray<AAxAudioZone*> Zones;
	for (AActor* Actor : OverlappingActors)
	{
		if (AAxAudioZone* AudioZone = Cast<AAxAudioZone>(Actor))
		{
			Zones.Add(AudioZone);
		}
	}
	Algo::Sort(Zones, [](const AAxAudioZone* A, const AAxAudioZone* B) { return A->Volume < B->Volume; });
	return Zones;
}

// native thunk 0x1453582c0
void AAxAudioZone::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{

	// impl 0x145406e50: only the locally controlled pawn's root component changes the zone set
	if (OtherActor == nullptr || OtherComp == nullptr)
	{
		return;
	}
	APawn* Pawn = Cast<APawn>(OtherActor);
	if (Pawn != nullptr && Pawn->IsLocallyControlled() && OtherComp == Pawn->GetRootComponent()) // vtable +0x7D8, AActor +0x1B0
	{
		LocalPlayerChangedAudioZone.Broadcast(GetOverlappingAudioZones(this, OtherActor, true)); // +0x318
	}
}

// native thunk 0x145358520
void AAxAudioZone::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{

	// impl 0x1454070e0: only the locally controlled pawn's root component changes the zone set
	if (OtherActor == nullptr || OtherComp == nullptr)
	{
		return;
	}
	APawn* Pawn = Cast<APawn>(OtherActor);
	if (Pawn != nullptr && Pawn->IsLocallyControlled() && OtherComp == Pawn->GetRootComponent()) // vtable +0x7D8, AActor +0x1B0
	{
		LocalPlayerChangedAudioZone.Broadcast(GetOverlappingAudioZones(this, OtherActor, false)); // +0x318
	}
}

