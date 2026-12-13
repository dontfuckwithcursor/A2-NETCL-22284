// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1454e3a30): cited-game function CHANGED since CL 22284 (0x145453100); re-reconstruct from the 31419 binary
// NOTE: complete. ctor 0x1454e3cd0 = parent ctor 0x1454e3a30 with the "StaticMesh" subobject class swapped to UA2GlyphMeshComponent.
// NOTE: No other overrides (slot 0 = dtor only).
#include "AA2HeartBallReceptacleGlyphActor.h"
#include "UA2GlyphMeshComponent.h"

// 0x1454e3cd0
AA2HeartBallReceptacleGlyphActor::AA2HeartBallReceptacleGlyphActor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<UA2GlyphMeshComponent>(TEXT("StaticMesh")))
{
}
