#include "UGolfScoreboardComponent.h"

// ctor 0x1453e37a0 (Super = ULuauBehavior 0x144748860)
UGolfScoreboardComponent::UGolfScoreboardComponent()
{
	PrimaryComponentTick.bCanEverTick = false;     // +0x42 &= 0xF9
	PrimaryComponentTick.bStartWithTickEnabled = false;
	ComponentName = FString("golfScoreboard");     // +0x368
}


// slot 192, 0x1453facb0: one 0x1447d5f50 call per property (UGolfScoreboardComponent::StaticClass() = Z_Construct_UClass_UGolfScoreboardComponent_NoRegister each time).
void UGolfScoreboardComponent::LuauSlot192_RegisterNetworkedProperties(FLuauBehaviorNetworkedProperties& Out)
{
	Out.AddNetworkedProperty(UGolfScoreboardComponent::StaticClass(), "HoleNumber", "HoleNumber", false);
}
