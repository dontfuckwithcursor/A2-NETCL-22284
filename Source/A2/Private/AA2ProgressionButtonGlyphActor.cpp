// @wip ctor done; BeginPlay 0x14545ad20[22284] not reconstructed yet
// TODO(ida31419 0x1454e3e20): cited-game function CHANGED since CL 22284 (0x1454534f0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454e4040): owned function CHANGED since CL 22284 (0x145453710); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x14545ad20); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: ctor 0x1454e4040 done 1:1 (mc #47): "QuestProgress" (UA2QuestProgressComponent) then "GlyphMesh" (UA2GlyphMeshComponent)
// NOTE:   attached to RootComponent, wired to the quest component, no cast shadow, no overlap events, LDMaxDrawDistance 10000.
// NOTE: Left: BeginPlay 0x14545ad20[22284] (overrides.json).
#include "AA2ProgressionButtonGlyphActor.h"
#include "UA2GlyphMeshComponent.h"
#include "UA2QuestProgressComponent.h"

// shipping 0x1454e4040 (ictor 0x1453330b0). Default ctor: calls AA2ProgressionButtonActor() 0x1454e3e20 with `this` only.
AA2ProgressionButtonGlyphActor::AA2ProgressionButtonGlyphActor()
{
	QuestProgressComponent = CreateDefaultSubobject<UA2QuestProgressComponent>(TEXT("QuestProgress")); // FName(WIDE) 0x141149e70, CDSO 0x1412e33d0

	GlyphMeshComponent = CreateDefaultSubobject<UA2GlyphMeshComponent>(TEXT("GlyphMesh"));
	GlyphMeshComponent->SetupAttachment(RootComponent);                       // 0x1437e2330, NAME_None
	GlyphMeshComponent->QuestProgressComponent = QuestProgressComponent;      // +0x638
	GlyphMeshComponent->SetCastShadow(false);                                 // 0x143796320 (+0x25C bit 7)
	GlyphMeshComponent->SetGenerateOverlapEvents(false);                      // 0x143796f90
	GlyphMeshComponent->LDMaxDrawDistance = 10000.0f;                         // +0x24C = 0x461C4000
}
// native thunk 0x144bfed90
UA2CosmeticLoadout* AA2ProgressionButtonGlyphActor::GetCosmeticLoadout() const
{
	// TODO: reconstruct from IDA
	return nullptr;
}

