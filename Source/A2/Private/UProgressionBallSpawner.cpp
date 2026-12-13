#include "UProgressionBallSpawner.h"


// slot 192, 0x1454f8c60: one 0x1447d5f50 call per property (UProgressionBallSpawner::StaticClass() = Z_Construct_UClass_UProgressionBallSpawner_NoRegister each time).
void UProgressionBallSpawner::LuauSlot192_RegisterNetworkedProperties(FLuauBehaviorNetworkedProperties& Out)
{
	Out.AddNetworkedProperty(UProgressionBallSpawner::StaticClass(), "TargetQuests", "TargetQuests", false);
}
