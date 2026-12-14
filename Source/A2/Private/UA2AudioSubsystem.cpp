// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453f2e90); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453f8eb0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145404120); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: done: ctor (InternalConstructor 0x14530e180), RegisterSoundComponent (0x1453f2e90[22284]), UnregisterSoundComponent (0x145404120[22284]).
// NOTE: Real vtable 0x148523810 (95 slots; the decomp name off_14846EB58 is 0x10 early). Only the dtor differs from UWorldSubsystem
// NOTE: (0x147fd43d0), so there are no virtual overrides. The speaker budget loop that uses the members lives inline in
// NOTE: AAxGameState::Tick (0x1453f8eb0[22284]): every 360 frames it re-sorts by listener distance (sub_1453d1440), then updates up to
// NOTE: MaxUpdatesPerFrame components per frame (sub_14537d510).
#include "UA2AudioSubsystem.h"
#include "UA2SoundComponent.h"
#include "UAxSoundComponent.h"

UA2AudioSubsystem::UA2AudioSubsystem()
{
	MaxUpdatesPerFrame = 50;
}
void UA2AudioSubsystem::RegisterSoundComponent(UAxSoundComponent* SoundComponent)
{
	SoundComponents.Add(SoundComponent);
}
void UA2AudioSubsystem::UnregisterSoundComponent(UAxSoundComponent* SoundComponent)
{
	SoundComponents.Remove(SoundComponent);
}
// Shipping globals 0x149d7b638 / 0x149d7b648 (TArray<FString>, static initialisers 0x140f15d80 / 0x140f16760)
static TArray<FString> DriftballGamemodeSlotIDs = {
	TEXT("TKB_Prime"), TEXT("TKB_Gateway"), TEXT("TKB_PlazaEast"), TEXT("TKB_PlazaWest"), TEXT("TKB_FieldhouseEast"), TEXT("TKB_FieldhouseWest"),
	TEXT("TKB_Bunker"), TEXT("TKB_Driftplex01"), TEXT("TKB_Driftplex02"), TEXT("TKB_Driftplex03"), TEXT("TKB_Driftplex04"), TEXT("TKB_Driftplex05"),
	TEXT("TKB_Driftplex06"), TEXT("TKB_DriftplexLab") };
static TArray<FString> SoccerGamemodeSlotIDs = {
	TEXT("ScraprunSoccerFront"), TEXT("ScraprunSoccerBack"), TEXT("DriftplexSoccerFront"), TEXT("DriftplexSoccerBack") };

// native thunk 0x14530ff20
bool UA2AudioSubsystem::IsDriftballGamemode(const FString& SlotID)
{

	// impl 0x145442ff0 (case-insensitive FString ==)
	return DriftballGamemodeSlotIDs.Contains(SlotID);
}

// native thunk 0x14530ffc0
bool UA2AudioSubsystem::IsSoccerGamemode(const FString& SlotID)
{

	// impl 0x145443310
	return SoccerGamemodeSlotIDs.Contains(SlotID);
}

// native thunk 0x1453100e0
// impl 0x14544a5a0: drops stationary sound components, walking backwards (RemoveAt with shrink)
void UA2AudioSubsystem::OnWorldReady()
{
	for (int32 Index = SoundComponents.Num() - 1; Index >= 0; --Index)
	{
		if (SoundComponents[Index]->isStationary)
		{
			SoundComponents.RemoveAt(Index);
		}
	}
}

