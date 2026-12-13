// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145385a80); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14540df20): owned function CHANGED since CL 22284 (0x145391110); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453ee790): cited-game function CHANGED since CL 22284 (0x1453970f0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453a4110); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453a7970); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453ab340); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145420410): cited-game function CHANGED since CL 22284 (0x1453ca720); re-reconstruct from the 31419 binary
// NOTE: done: EndPlay (0x1453f7fb0) and its cleanup 0x145420410 (bin0 #3): copies World->GetLevels() (UWorld +0x178 = Levels, getter
// NOTE: 0x141790890) and unloads the first level whose outer (world) name contains CurrentLevel + "_Geo" (0x143928a20 read as
// NOTE: UGameplayStatics::UnloadStreamLevel(FName), default FLatentActionInfo, no blocking). CurrentLevel = non-reflected FString +0x478.
// NOTE: left: ULuauBehavior game-virtual slot 195
// NOTE: (0x1453ab340[22284], 0xe38 bytes, reads the property bag via sub_14463fe20 and swaps the Tunnels/Walls actor sets); the ctor (0x1453e3860)
// NOTE: only initialises ILuauPlugin bookkeeping and two FStrings (pooled literals unreadable); slot 102 OnRegister is a plain parent thunk.
// NOTE: BindLuauClasses (impl 0x1453ee790) registers global "LevelSwapper" with an accessor "getLevelSwapper" (closures 0x1460dc950,
// NOTE: 0x145385a80[22284]).
#include "ULevelSwapperComponent.h"
#include "A2LuauClasses.h"
#include "Engine/Level.h"
#include "Engine/LatentActionManager.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "NetVarRef.h"
#include "NetworkedVariable.h"

void ULevelSwapperComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UnloadCurrentLevelGeo();
	Super::EndPlay(EndPlayReason);
}

// 0x145420410
void ULevelSwapperComponent::UnloadCurrentLevelGeo()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	const TArray<ULevel*> Levels = World->GetLevels();
	for (ULevel* Level : Levels)
	{
		const FName LevelName = Level->GetOuter()->GetFName();
		if (LevelName.ToString().Find(CurrentLevel + FString("_Geo")) != INDEX_NONE)
		{
			FLatentActionInfo LatentInfo;
			UGameplayStatics::UnloadStreamLevel(this, LevelName, LatentInfo, false);
			break;
		}
	}
}

// native thunk 0x145384610, impl 0x1453ee790
void ULevelSwapperComponent::BindLuauClasses(ULuauVM* luauVM)
{
	// _G.LevelSwapper with "getLevelSwapper" returning the instance (shipping closures over the class table)
	A2LuauClasses::ClassWithInstanceGetter(luauVM, "LevelSwapper", "getLevelSwapper", ULevelSwapperComponent::StaticClass());
}

// slot 204, 0x1453a7970[22284] (no Super call): five empty string defaults.
void ULevelSwapperComponent::LuauSlot204_BuildDefaults(FNetworkedObject* Defaults)
{
	for (const char* Name : { "default__arena", "default__currentLevel", "default__currentBubble", "default__currentTunnels", "default__arenaWallsLoaded" })
	{
		FNetworkedString* Node = new FNetworkedString(FName(Name), FString(TEXT(""))); // Malloc 0x50, type 4
		NetVarTrackStringAllocation(Node);
		const int32 Index = Defaults->Children.Add(FNetVarNodePtr(Node));
		Defaults->ChildIndices.Add(Node->Name, Index);
	}
}

// ctor 0x1453e3860 (shipping; ULuauBehavior() 0x144748860 first)
ULevelSwapperComponent::ULevelSwapperComponent()
{
	PrimaryComponentTick.bCanEverTick = false; // byte +0x42 &= ~2
	ComponentName = FString("levelSwapper"); // +0x360
	CurrentLevel = TEXT("0"); // +0x478 (L"0")
	// NOTE: shipping also sets qword +0x488 = -1 (not modelled as a member).
}
