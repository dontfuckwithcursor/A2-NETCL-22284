// @reconstructed (no own code: verified ctor 0x1453e1de0, vtable 0x14852c538)
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 8 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=same).
// NOTE: Verified (mc helper #6, offline capstone): InternalConstructor 0x145312cb0 forwards the initializer (mov rdx, rcx) to ctor
// NOTE: 0x1453e1de0, which is UCheatManager's ctor 0x1436f2f40 plus the vtable store only. That is the UHT-generated FObjectInitializer
// NOTE: ctor, so no user ctor is declared here. Primary vtable 0x14852c538 (143 slots) equals UCheatManager's 0x147d45b10 except
// NOTE: slot 0, the compiler dtor 0x145313530 (vtable store + UCheatManager dtor 0x1436f3b30). No members beyond UCheatManager
// NOTE: (size 0x88), no interfaces, no UFUNCTIONs (so no exec cheats), no statics. No code calls UA2CheatManager::StaticClass 0x145311700.
// NOTE: Cooked data: /Game/netcore/Debug/BP_A2CheatManager subclasses it. Its CDO only references BP_A2DebugCameraController
// NOTE: (UCheatManager's own property), so there are no native A2 defaults to compare.
#include "UA2CheatManager.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(UA2CheatManager) == 0x88, "UA2CheatManager size 0x88");
#endif
