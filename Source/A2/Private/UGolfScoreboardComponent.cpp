#include "UGolfScoreboardComponent.h"


// slot 192, 0x1453facb0: one 0x1447d5f50 call per property (UGolfScoreboardComponent::StaticClass() = Z_Construct_UClass_UGolfScoreboardComponent_NoRegister each time).
void UGolfScoreboardComponent::LuauSlot192_RegisterNetworkedProperties(FLuauBehaviorNetworkedProperties& Out)
{
	Out.AddNetworkedProperty(UGolfScoreboardComponent::StaticClass(), "HoleNumber", "HoleNumber", false);
}
