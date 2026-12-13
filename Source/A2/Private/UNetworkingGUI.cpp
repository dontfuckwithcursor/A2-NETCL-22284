// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145475ad0): cited-game function CHANGED since CL 22284 (0x145420500); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x145420529); re-reconstruct from the 31419 binary
// NOTE: done: ctor. Verified (mc helper #6, offline capstone): InternalConstructor 0x145382ed0 tail-jumps to ctor 0x145466a70 without
// NOTE: forwarding the initializer (default ctor). The ctor calls UWorldSubsystem::UWorldSubsystem() 0x143f5cac0, stores the vtable,
// NOTE: default-constructs the FString at +0x30 inline (zeroes Data/Num/Max), then assigns L"127.0.0.1:7777" through
// NOTE: FString::operator=(const TCHAR*) 0x140fcf0e0 (it starts with the Data == Src self-assign check, so it is the assign, not a ctor).
// NOTE: Primary vtable 0x1485fe068 (95 slots) equals UWorldSubsystem's 0x147fd43d0 except slot 0, the compiler dtor 0x145383fa0 (vtable store,
// NOTE: free of the +0x30 FString buffer, UWorldSubsystem dtor 0x143f5d170). No interfaces, no UFUNCTIONs, no statics.
// NOTE: No code calls UNetworkingGUI::StaticClass 0x145382220 (direct-call + RIP-ref scans). The only other use of the literal, 0x145420529[22284] in
// NOTE: the actor ctor 0x145475ad0, is string pooling and does not touch this class. The member name is a guess from that default value.
// NOTE: Cooked data: no asset references NetworkingGUI (asset registry), so there are no CDO deltas to check.
#include "UNetworkingGUI.h"

// 0x145466a70
UNetworkingGUI::UNetworkingGUI()
{
	ServerAddress = TEXT("127.0.0.1:7777"); // FString::operator=(const TCHAR*) 0x140fcf0e0
}

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UNetworkingGUI, ServerAddress) == 0x30, "UNetworkingGUI::ServerAddress +0x30");
static_assert(sizeof(UNetworkingGUI) == 0x40, "UNetworkingGUI size 0x40");
#endif
