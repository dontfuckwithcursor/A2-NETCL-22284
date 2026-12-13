// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145307450): cited-game function CHANGED since CL 22284 (0x1452d7250); re-reconstruct from the 31419 binary
// NOTE: U-side: GetPrivateStaticClass 0x145306240 registers InternalConstructor 0x1411c1c90, which is the shared
// NOTE:   UINTERFACE ctor (UObject ctor + vtable 0x14744bdf0). That vtable is UObject's except for slot 0, the shared
// NOTE:   UInterface dtor 0x1411c8ec0. Size 0x28, no properties, no natives.
// NOTE: I-side (ULevelEditorLocalPlayer.h): 1 virtual, slot 2, SetOffAxisProjection(FVector2D x3, by value; caller
// NOTE:   0x145307450). The name comes from UA2LocalPlayer's behaviour. Declared pure: no default body is observable (sole implementer overrides).
#include "ULevelEditorLocalPlayer.h"
