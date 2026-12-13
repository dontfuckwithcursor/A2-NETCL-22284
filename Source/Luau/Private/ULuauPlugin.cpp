// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144611e20); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14553d150): cited-game function CHANGED since CL 22284 (0x145473d00); re-reconstruct from the 31419 binary
// NOTE: U-side: GetPrivateStaticClass 0x1446271f0 registers InternalConstructor 0x1411c1c90, which is the shared
// NOTE:   UINTERFACE ctor (UObject ctor + vtable 0x14744bdf0). That vtable is UObject's except for slot 0, the shared
// NOTE:   UInterface dtor 0x1411c8ec0. Size 0x28, no properties, no natives (StaticRegisterNatives = empty 0x140faad80).
// NOTE: I-side (ULuauPlugin.h): 2 virtuals, slots 2/3 (PreScriptLoad / PostScriptLoad), both with the empty default 0x140faad80.
// NOTE:   The only caller is the script loader ULuauScriptRunner::LoadScriptChunk 0x144611e20[22284].
#include "ULuauPlugin.h"
