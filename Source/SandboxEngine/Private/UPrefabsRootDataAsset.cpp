// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 3 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=same).
// NOTE: Done: GetPrimaryAssetId (slot 58, 0x144760420). No native UFUNCTIONs; ctor/dtor are the default ones.
#include "UPrefabsRootDataAsset.h"

// slot 58, 0x144760420: type "PrefabsRoot", name = the object's own FName (+0x18). No Super call.
FPrimaryAssetId UPrefabsRootDataAsset::GetPrimaryAssetId() const
{
	return FPrimaryAssetId(FPrimaryAssetType(FName(TEXT("PrefabsRoot"))), GetFName());
}
