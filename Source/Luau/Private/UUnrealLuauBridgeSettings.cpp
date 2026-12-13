// @reconstructed (no own code: verified ctor 0x1446388b0, vtable 0x1480cbfb0)
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 6 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=same).
// NOTE: done (mc helper #19, offline capstone): ictor 0x1446388b0 = UDeveloperSettings ctor 0x14141a8d0 with the incoming
//       FObjectInitializer forwarded (rdx), then the vftable store and the TArray default ctor of PathsToScanForBlueprints (+0x38/+0x40).
//       This is the UHT-generated Cls(const FObjectInitializer&) : Super(ObjectInitializer) {}; there are no member defaults.
// NOTE: vftable 0x1480cbfb0 (91 slots) equals UDeveloperSettings' 0x1474ba3d0 except slot 0, the implicit dtor 0x14465d2b0
//       (frees the FString array, then UDeveloperSettings dtor 0x14141a980). No UFUNCTIONs, no statics, no category/section overrides.
// NOTE: CDO values come from config (Config=Game, DefaultConfig); nothing is set in code. Layout asserted below.
#include "UUnrealLuauBridgeSettings.h"

#include "UUnrealLuaBridge.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UUnrealLuauBridgeSettings, PathsToScanForBlueprints) == 0x38, "UUnrealLuauBridgeSettings::PathsToScanForBlueprints +0x38");
static_assert(sizeof(UUnrealLuauBridgeSettings) == 0x48, "UUnrealLuauBridgeSettings shipping size 0x48");
#endif
