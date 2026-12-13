// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1453743b0): cited-game function CHANGED since CL 22284 (0x145321804); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453744f0): cited-game function CHANGED since CL 22284 (0x145321a50); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: done: ctor. Verified (mc helper #6, offline capstone): InternalConstructor 0x145374310 tail-jumps to ctor 0x1453e3130 without
// NOTE: forwarding the initializer (default ctor). The ctor calls FObjectInitializer::Get 0x14138ea00 and passes it to
// NOTE: USceneComponent(const FObjectInitializer&) 0x1437b0950 (the parent's default argument), stores the three vtables
// NOTE: (+0x0 0x1485d7c68, +0x28 0x1485d8258, ILuauPlugin +0x230 0x1485d8298) and one 16-bit 0 at +0x238, which is
// NOTE: startSoundPlayed/endSoundPlayed = false from the header's in-class initializers. Nothing else: no subobjects, no tick settings.
// NOTE: Primary vtable (190 slots) equals USceneComponent's 0x147c80170 except slot 0, the compiler dtor 0x1453744f0 (vtable stores +
// NOTE: USceneComponent dtor 0x1434a8010). The +0x28 vtable differs only in its dtor thunk 0x1453743bc.
// NOTE: ILuauPlugin vtable 0x1485d8298: [0] dtor thunk 0x1453743b0; [1] 0x14210ac70 = this-adjust (-0x208) into the shared body 0x1412e6ca0
// NOTE: (lea rax,[rcx-0x28]), i.e. it returns the object base (iface - 0x230): the UHT _getUObject that every implementer has;
// NOTE: [2] and [3] = the shared empty body 0x140faad80, the ILuauPlugin defaults. 30 of the 34 implementers use the empty [2]; only
// NOTE: UA2GravityComponent, ULuauCameraPlugin, UBasePlugin and ULuauInputPlugin override it. So there is no own interface code.
// NOTE: No UFUNCTIONs, no statics. No code calls UGameSoundManager::StaticClass 0x145372d60.
// NOTE: Cooked data: /Game/netcore/BP_GameSoundManager is an actor BP with a GameSoundManager component template. Its deltas are the
// NOTE: sound/attenuation/concurrency assets; the native defaults (false/null) match the ctor. The gameplay logic lives in that BP graph.
// NOTE: FINDING: reflection marks the 18 object properties as raw pointers (no CPF_TObjectPtr), and the ctor does not initialize them.
// NOTE: The generated header declares TObjectPtr (UPROPERTYs left untouched per rule 2; generator decision for Theo).
#include "UGameSoundManager.h"

// 0x1453e3130
UGameSoundManager::UGameSoundManager()
{
	// startSoundPlayed / endSoundPlayed = false come from the in-class initializers (one 16-bit store to +0x238).
}

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UGameSoundManager, startSoundPlayed) == 0x248, "UGameSoundManager::startSoundPlayed +0x248");
static_assert(STRUCT_OFFSET(UGameSoundManager, endSoundPlayed) == 0x249, "UGameSoundManager::endSoundPlayed +0x249");
static_assert(STRUCT_OFFSET(UGameSoundManager, GameTimeComponent) == 0x250, "UGameSoundManager::GameTimeComponent +0x250");
// static_assert(STRUCT_OFFSET(UGameSoundManager, FifteenSecondsRemaining) == 0x2C0, "UGameSoundManager::FifteenSecondsRemaining +0x2C0");  // TODO(31419 layout): 22284 value, not re-derived (class layout changed non-uniformly); re-derive from the 31419 binary and re-enable
static_assert(sizeof(UGameSoundManager) == 0x260, "UGameSoundManager size 0x260");
#endif
