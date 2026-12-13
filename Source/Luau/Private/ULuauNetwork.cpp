// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 22 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=same).
// NOTE: done: all 7 static UFUNCTIONs (bodies inlined into their exec thunks 0x144697050..0x144697440, verified
//       against the disassembly: compare constants, null-World result and sete/setne per thunk).
// NOTE: ctor/vtable: no own code (verified 0x1411c1c90 ictor, 0x14744bdf0 vftable, 0x1411c8ec0 dtor). The ictor is the
//       ICF-folded shared "parent ctor(0x1413858c0 UObject) + store vftable" body used by ~400 UObject-only classes, and
//       vftable 0x14744bdf0 differs from UObject's only in slot 0, the compiler-generated (ICF-folded) dtor. So the
//       source declared no ctor, no dtor and no virtual overrides. overrides.json lists only slot 0.
// NOTE: layout: shipping size 0x28 == sizeof(UObject); no reflected or non-reflected members (asserted below).
// NOTE: shipping is a non-editor client build, so IsRunningDedicatedServer() folds to false: UWorld::GetNetMode() and
//       UWorld::IsNetMode() inline to a bare UWorld::InternalGetNetMode (0x14402cf90) call. IsDedicatedServer
//       (constant false, no call) and IsServer (a single ==NM_ListenServer compare) can only come from
//       IsNetMode(NM_DedicatedServer), whose shipping branch is `return IsRunningDedicatedServer();`. A GetNetMode()
//       compare against NM_DedicatedServer would still call InternalGetNetMode. The order of the two IsNetMode
//       terms in IsServer and the World null test in IsDedicatedServer were folded away and can't be recovered.
#include "ULuauNetwork.h"
#include "Engine/World.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(ULuauNetwork) == 0x28, "ULuauNetwork shipping size is 0x28");
#endif

// native thunk 0x144697050: null World -> true (0x1446970df); else InternalGetNetMode != 3 (setne, 0x1446970c7)
bool ULuauNetwork::HasWorldAuthority(UWorld* World)
{
	return !World || World->GetNetMode() != NM_Client;
}

// native thunk 0x144697100: null World -> false; else InternalGetNetMode == 3 (sete, 0x144697177)
bool ULuauNetwork::IsClient(UWorld* World)
{
	return World && World->GetNetMode() == NM_Client;
}

// native thunk 0x1446971b0: writes constant false (0x14469721d); no InternalGetNetMode call in shipping
bool ULuauNetwork::IsDedicatedServer(UWorld* World)
{
	return World && World->IsNetMode(NM_DedicatedServer);
}

// native thunk 0x144697230: null World -> false; else InternalGetNetMode == 2 (sete, 0x1446972a7)
bool ULuauNetwork::IsListenServer(UWorld* World)
{
	return World && World->GetNetMode() == NM_ListenServer;
}

// native thunk 0x1446972e0: null World -> true (0x14469736e); else InternalGetNetMode != 0 (test/setne, 0x144697357)
bool ULuauNetwork::IsNetworkedWorld(UWorld* World)
{
	return !World || World->GetNetMode() != NM_Standalone;
}

// native thunk 0x144697390: null World -> false; else InternalGetNetMode == 2 (cmp/jne, 0x144697407).
// The dedicated-server term folds to false in shipping (see NOTE above).
bool ULuauNetwork::IsServer(UWorld* World)
{
	return World && (World->IsNetMode(NM_DedicatedServer) || World->IsNetMode(NM_ListenServer));
}

// native thunk 0x144697440: null World -> false; else InternalGetNetMode == 0 (test/sete, 0x1446974b7)
bool ULuauNetwork::IsStandalone(UWorld* World)
{
	return World && World->GetNetMode() == NM_Standalone;
}
