// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done. The exec thunk 0x144bfed90 just dispatches to I-vtable +0x10 (GetCosmeticLoadout); every implementer
// NOTE:   (APlayerRenderer, AA2RedCoinActor, ...) overrides it. The interface's own body isn't in the decomp (likely pure
// NOTE:   virtual / purecall in shipping), so the default returns nullptr.
#include "UA2CosmeticInterface.h"

// native thunk 0x144bfed90 (I-vtable +0x10)
UA2CosmeticLoadout* IA2CosmeticInterface::GetCosmeticLoadout() const
{
	return nullptr;
}

