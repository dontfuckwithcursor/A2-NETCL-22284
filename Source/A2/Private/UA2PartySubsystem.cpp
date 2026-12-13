// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145501f70); re-reconstruct from the 31419 binary
// NOTE: Complete for what is known: no UFUNCTIONs; real vtable 0x148557ae8; slot 91 OnWorldBeginPlay (0x1454cb900).
// NOTE: Shipping OnWorldBeginPlay does not call Super. The +0x30 int has no other known reader/writer yet (ctor is inlined).
#include "UA2PartySubsystem.h"
#include "Engine/World.h"

// slot 91, shipping 0x1454cb900
void UA2PartySubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	if (UWorld* World = GetWorld())
	{
		if (World->GetNetMode() == NM_ListenServer)
		{
			NextPartyId = 0;
		}
	}
}
