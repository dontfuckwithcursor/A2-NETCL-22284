// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1453fa5b0): cited-game function CHANGED since CL 22284 (0x145370710); re-reconstruct from the 31419 binary
// NOTE: complete. The real vtable is 0x1485dfa40 (decomp/virtuals showed ADiscEntity's, because the ctor was inlined).
// NOTE: GetLifetimeReplicatedProps override 0x145440310 = Super (0x1453fa5b0) + DOREPLIFETIME(AGolfBall, StrokeCount) (no condition).
// NOTE: The ctor (ictor 0x145378e10) only sets StrokeCount = 0 after the ADiscEntity ctor. Slot 84 (0x145379e90) is UHT-generated.
// NOTE: OnStrokeCountChanged is empty in shipping (thunk calls the folded empty function).
#include "AGolfBall.h"
#include "Net/UnrealNetwork.h"

void AGolfBall::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AGolfBall, StrokeCount);
}

// native thunk 0x14531db40
void AGolfBall::OnStrokeCountChanged()
{
}
