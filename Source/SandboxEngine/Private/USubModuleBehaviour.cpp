#include "USubModuleBehaviour.h"

// ctor 0x144748d00 (Super = ULuauBehavior 0x144748860)
USubModuleBehaviour::USubModuleBehaviour()
{
	PrimaryComponentTick.bCanEverTick = true; // +0x42 |= 2
	SubModuleIndex = -1;                      // +0x450
	ComponentName = FString("subModule");     // +0x368, from the global ANSI pointer 0x149692c48
}


// slot 192, 0x144760600: one 0x1447d5f50 call per property (USubModuleBehaviour::StaticClass() = Z_Construct_UClass_USubModuleBehaviour_NoRegister each time).
void USubModuleBehaviour::LuauSlot192_RegisterNetworkedProperties(FLuauBehaviorNetworkedProperties& Out)
{
	Out.AddNetworkedProperty(USubModuleBehaviour::StaticClass(), "SubModuleIndex", "SubModuleIndex", false);
}
