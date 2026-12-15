#include "UProgressionBallSpawner.h"

// ctor 0x1454e6320 (Super = ULuauBehavior 0x144748860)
UProgressionBallSpawner::UProgressionBallSpawner()
{
	ComponentName = FString("progressionBallSpawner"); // +0x368
}


// slot 192, 0x1454f8c60: one 0x1447d5f50 call per property (UProgressionBallSpawner::StaticClass() = Z_Construct_UClass_UProgressionBallSpawner_NoRegister each time).
void UProgressionBallSpawner::LuauSlot192_RegisterNetworkedProperties(FLuauBehaviorNetworkedProperties& Out)
{
	Out.AddNetworkedProperty(UProgressionBallSpawner::StaticClass(), "TargetQuests", "TargetQuests", false);
}
