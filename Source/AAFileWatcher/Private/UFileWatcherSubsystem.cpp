// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1447deb30): cited-game function CHANGED since CL 22284 (0x14472e0d0); re-reconstruct from the 31419 binary
// NOTE: Real vtable 0x14811e018 (vtdiff). The only game override is Tick on the FTickableGameObject subobject (+0x30). It pumps alertable waits
// NOTE: so that the directory watchers' ReadDirectoryChangesW completion routines (APCs) run on the game thread.
// NOTE: Secondary vtable 0x14811e310 (verified mc #37): 0 Tick 0x1447deb30 (game); 1 GetTickableTickType 0x1434512d0, 2 IsTickable
// NOTE:   0x140b9c1f0 (`mov al,1`), 3 IsAllowedToTick 0x143f72f00, 8 GetTickableGameObjectWorld 0x142e01e20 (-> GetWorld 0x143f71200)
// NOTE:   are engine UTickableWorldSubsystem/FTickableObjectBase bodies; 4 GetStatId 0x140fc6070 is the folded `return TStatId()`
// NOTE:   (engine PURE_VIRTUAL body; under STATS=0 an override would be the same bytes, so none is declared); 5 = dtor this-adjust
// NOTE:   thunk 0x1447de2e4 (implicit dtor); 6/7 IsTickableWhenPaused/IsTickableInEditor = shared `return false` 0x140faaeb0 (defaults).
// NOTE: CAVEAT: vtables.json/decomp/virtuals show the parent ctor/vtable for this class.
#include "UFileWatcherSubsystem.h"

#if PLATFORM_WINDOWS
#include "Windows/AllowWindowsPlatformTypes.h"
#include "Windows/WindowsHWrapper.h"
#include "Windows/HideWindowsPlatformTypes.h"
#endif

// 0x1447deb30
void UFileWatcherSubsystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
#if PLATFORM_WINDOWS
	MsgWaitForMultipleObjectsEx(0, nullptr, 0, QS_ALLINPUT, MWMO_ALERTABLE);
#endif
}
