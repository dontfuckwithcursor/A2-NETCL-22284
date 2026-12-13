// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1447a4c70): owned function CHANGED since CL 22284 (0x144717e70); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x144729300); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done: PostLoad (slot 20, 0x144729300[22284]). No native UFUNCTIONs; ctor/dtor are the default ones.
#include "UObjectPrefabDefinitionSettings.h"

// 0x149C09FD8[22284]
uint16 UObjectPrefabDefinitionSettings::HighestLoadedAssetID = 0;

// slot 20, 0x144729300[22284]: tracks the highest AssetID (+0x88), then tail-calls UObject::PostLoad 0x1412eadd0.
void UObjectPrefabDefinitionSettings::PostLoad()
{
	if (AssetID > HighestLoadedAssetID)
	{
		HighestLoadedAssetID = AssetID;
	}
	Super::PostLoad();
}

// ctor 0x1447a4c70 (shipping; UObject() first)
UObjectPrefabDefinitionSettings::UObjectPrefabDefinitionSettings()
{
	LODSettings.MaxDrawDistance = 5000.f; // +0xFC (qword store also zeroes MinDrawDistance +0x100)
	LODSettings.MinDrawDistance = 0.f;
}
