// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1446c59d0): cited-game function CHANGED since CL 22284 (0x14464c430); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446cca10): cited-game function CHANGED since CL 22284 (0x144651ef0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446d1480): cited-game function CHANGED since CL 22284 (0x144655fa0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144668680); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144668773); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446f1400): cited-game function CHANGED since CL 22284 (0x144675870); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446f1700): cited-game function CHANGED since CL 22284 (0x144675a60); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145379f90); re-reconstruct from the 31419 binary
// NOTE: bin0 helper #6. Done: RegisterRef 0x1446cca10 / ReleaseRef 0x1446f1700 (tail jumps through RefTracker +0x28), native member layout asserts.
// NOTE: vtable sweep: BeginDestroy (slot 22, 0x1446d1750). UNetVarSystem::BeginDestroy (0x1446d1480) reaches it as its Super with the
// NOTE:   tracker already deleted and cleared.
#include "U_Interface_NetVarSystem.h"
#include "NetVarRef.h"

#if !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(UObject) == 0x28, "shipping UObject size 0x28 (reflection.json)");
static_assert(STRUCT_OFFSET(U_Interface_NetVarSystem, RefTracker) == 0x28, "shipping +0x28");
static_assert(STRUCT_OFFSET(U_Interface_NetVarSystem, SubscriptionManager) == 0x30, "shipping +0x30");
static_assert(STRUCT_OFFSET(U_Interface_NetVarSystem, bIsServer) == 0x38, "shipping +0x38 (byte store 0x144668773[22284])");
static_assert(STRUCT_OFFSET(U_Interface_NetVarSystem, bValueWritesBlocked) == 0x3A, "CL 31419 +0x3A (ctor 0x1446c5a3b)");
static_assert(sizeof(U_Interface_NetVarSystem) == 0x40, "shipping size 0x40 (reflection.json)");
#endif

// 0x1446cca10
void U_Interface_NetVarSystem::RegisterRef(const FNetVarId& ParentId, FNetVarRef& Ref)
{
	if (RefTracker) // NOTE: not in shipping; UNetVarSystem::BeginDestroy clears the deleted tracker (see there)
	{
		RefTracker->Register(ParentId, Ref); // 0x1446cc3a0
	}
}

// slot 22, 0x1446d1750
void U_Interface_NetVarSystem::BeginDestroy()
{
	if (RefTracker)
	{
		delete RefTracker; // 0x1446c74a0 + Free 0x140fd7f60
		RefTracker = nullptr; // NOTE: not in shipping (the pointer is left dangling); cleared for the same reason as UNetVarSystem::BeginDestroy
	}
	Super::BeginDestroy(); // UObject::BeginDestroy 0x1412e2940
}

// 0x1446f1700
void U_Interface_NetVarSystem::ReleaseRef(const FNetVarId& ParentId, FNetVarRef& Ref)
{
	if (RefTracker) // NOTE: not in shipping; UNetVarSystem::BeginDestroy clears the deleted tracker (see there)
	{
		RefTracker->Unregister(ParentId, Ref); // 0x1446f1400
	}
}
