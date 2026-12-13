// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x144706d00): cited-game function CHANGED since CL 22284 (0x144687fc0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144694680); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: mc helper #33 verify sweep. InternalConstructor 0x144703420 = UDataAsset ctor 0x143848480 with the incoming
// NOTE:   FObjectInitializer forwarded, vftable store, then only the TMap TextureIcons (+0x30) default ctor (zeros,
// NOTE:   +0x5C = 128 / +0x60 = -1 are the TSet hash/free-list defaults). vtable 0x1480ef1e8 = UDataAsset vtable
// NOTE:   0x1474bdb30 except slot 0 (dtor 0x144706d00 = TMap dtor + UDataAsset dtor). 0 UFUNCTIONs, size 0x80 = end of
// NOTE:   TextureIcons, no hidden members. Only code ref: Z_Construct thunk 0x144694680[22284].
#include "UQuestAssets.h"
