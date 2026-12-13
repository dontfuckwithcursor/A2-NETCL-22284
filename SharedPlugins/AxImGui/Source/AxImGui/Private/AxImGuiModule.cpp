// @wip (CL 31419: carried from CL 22284 A2ImGui/AAMass, classes renamed; not yet verified against the 31419 binary)
// CL 22284 marker was: @reconstructed (no own code: verified registrant init 0x140e9d200[22284], FStaticallyLinkedModuleRegistrant<FDefaultModuleImpl> ctor 0x141191d20, InitializeModule 0x1411a1830, vtable 0x1474376a0)
// NOTE: mc helper #33 verify sweep. The static initializer 0x140e9d200[22284] builds FLazyName(L"AxImGui") and calls the shared
// NOTE:   registrant ctor 0x141191d20 (RegisterStaticallyLinkedModule), whose delegate method InitializeModule 0x1411a1830
// NOTE:   does `new` of an 8-byte object with vtable 0x1474376a0: ~dtor 0x140fd09e0, StartupModule/PreUnloadCallback/
// NOTE:   PostLoadCallback/ShutdownModule = empty 0x140faad80, SupportsDynamicReloading/SupportsAutomaticShutdown = true
// NOTE:   0x140b9c1f0, IsGameModule = false 0x140faaeb0. All IModuleInterface defaults, i.e. FDefaultModuleImpl (an empty
// NOTE:   custom module class would fold to the same code and vtable). Same registrant/vtable as 7 other game modules.
#include "Modules/ModuleManager.h"

IMPLEMENT_MODULE(FDefaultModuleImpl, AxImGui);
