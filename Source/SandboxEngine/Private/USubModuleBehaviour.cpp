#include "USubModuleBehaviour.h"


// slot 192, 0x144760600: one 0x1447d5f50 call per property (USubModuleBehaviour::StaticClass() = Z_Construct_UClass_USubModuleBehaviour_NoRegister each time).
void USubModuleBehaviour::LuauSlot192_RegisterNetworkedProperties(FLuauBehaviorNetworkedProperties& Out)
{
	Out.AddNetworkedProperty(USubModuleBehaviour::StaticClass(), "SubModuleIndex", "SubModuleIndex", false);
}
