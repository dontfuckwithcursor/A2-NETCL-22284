#include "UGamemodeLoaderComponent.h"


// ctor 0x1453e3400 (shipping; ULuauBehavior() 0x144748860 first)
UGamemodeLoaderComponent::UGamemodeLoaderComponent()
{
	ComponentName = FString("gamemodeLoader"); // +0x360
}

// slot 205, 0x1453709a0
FLuauBehaviorTypeDefinitions UGamemodeLoaderComponent::LuauSlot205_GetLuauTypeDefinitions()
{
	FLuauBehaviorTypeDefinitions Definitions; // four empty FStrings (built from the empty literal), Unknown50 zeroed
	Definitions.Declarations = FString("local LoadGamemode: (path: string) -> ()");
	return Definitions;
}
