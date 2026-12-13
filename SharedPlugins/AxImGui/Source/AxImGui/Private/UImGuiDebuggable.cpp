// @wip (CL 31419: carried from CL 22284 A2ImGui/AAMass, classes renamed; not yet verified against the 31419 binary)
// TODO(ida31419 0x144617290): cited-game function CHANGED since CL 22284 (0x1445c0320); re-reconstruct from the 31419 binary
// CL 22284 marker was: @reconstructed
// NOTE: (mc helper #36) U-side has no own code: verified InternalConstructor 0x1411c1c90 (one folded body shared by ~400 classes:
// NOTE:   UInterface ctor 0x1413858c0 + vtable store), dtor slot 0 0x1411c8ec0 and vtable 0x14744bdf0 are the generic shared ones.
// NOTE: I-side (header): 7-slot I-vtable defaults (0x1480d41e0), plus the non-reflected state that makes shipping
// NOTE:   sizeof(IImGuiDebuggable) == 0x20: +0x08 FImGuiDebuggableRegistration (vtable 0x1480d41d8, back pointer, dtor 0x14469bb90 ->
// NOTE:   UImGuiManager::DeregisterDebuggable 0x144617290) and +0x18 TUniquePtr<FImGuiDebuggablePathAnsi> (0x98-byte ANSI conversion of
// NOTE:   the slot 3 path, created by UImGuiManager::RegisterDebuggable 0x1446206e0). The I-dtor 0x14469bb10 is the compiler-generated
// NOTE:   member teardown (no own code). Every implementer inlines ctor and dtor.
// NOTE: Slot names (Unknown_ImGuiSlot2..6) remain placeholders: slot 2 = window draw callback, slot 3 = window path (see header).
#include "UImGuiDebuggable.h"

// Config-independent (no engine base involved): the I-side layout and its two member types.
static_assert(sizeof(FImGuiDebuggableRegistration) == 0x10, "FImGuiDebuggableRegistration size 0x10 (deleting dtor 0x14469bb90: sized delete 0x10)");
static_assert(STRUCT_OFFSET(FImGuiDebuggableRegistration, Debuggable) == 0x08, "FImGuiDebuggableRegistration::Debuggable +0x08");
static_assert(sizeof(FImGuiDebuggablePathAnsi) == 0x98, "IImGuiDebuggable +0x18 object size 0x98 (sized delete 0x14469bb48)");
static_assert(STRUCT_OFFSET(IImGuiDebuggable, ImGuiRegistration) == 0x08, "IImGuiDebuggable::ImGuiRegistration +0x08");
static_assert(STRUCT_OFFSET(IImGuiDebuggable, ImGuiPathAnsi) == 0x18, "IImGuiDebuggable::ImGuiPathAnsi +0x18");
static_assert(sizeof(IImGuiDebuggable) == 0x20, "IImGuiDebuggable size 0x20 (I-dtor 0x14469bb10: sized delete 0x20)");
