// @wip ctor done; BeginPlay 0x14545ad20[22284] not reconstructed yet
// TODO(ida31419 0x1454e3e20): cited-game function CHANGED since CL 22284 (0x1454534f0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454e4040): owned function CHANGED since CL 22284 (0x145453710); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x14545ad20); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: ctor 0x1454e4040 done 1:1 (mc #47): "QuestProgress" (UA2QuestProgressComponent) then "GlyphMesh" (UA2GlyphMeshComponent)
// NOTE:   attached to RootComponent, wired to the quest component, no cast shadow, no overlap events, LDMaxDrawDistance 10000.
// NOTE: Left: BeginPlay 0x14545ad20[22284] (overrides.json).
#include "AA2ProgressionButtonGlyphActor.h"
#include "UA2CosmeticLoadout.h"
#include "UA2GlyphMeshComponent.h"
#include "UA2QuestProgressComponent.h"
#include "UA2GameObjectSceneManagerComponent.h"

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

	CosmeticLoadout = CreateDefaultSubobject<UA2CosmeticLoadout>(TEXT("CosmeticLoadout")); // +0x2F8 (CL 31419)
}
// native thunk 0x144bfed90
UA2CosmeticLoadout* AA2ProgressionButtonGlyphActor::GetCosmeticLoadout() const
{
	return CosmeticLoadout; // 0x140fb7c60 (shared: interface this +0x20)
}

// IGlyphMeshInterface +0x10, 0x145510640 (folded): the difficulty's ones and tens digits go into the PlayerId vec2 parameter
// slot 114, shipping 0x1454eccb0
void AA2ProgressionButtonGlyphActor::BeginPlay()
{
	Super::BeginPlay(); // 0x1454eca10
	UA2GameObjectSceneManagerComponent::RegisterGameObjectNoManager(GlyphMeshComponent, true); // 0x1454824b0 (+0x300)
	QuestProgressComponent->OnLocalQuestUpdated.AddDynamic(this, &AA2ProgressionButtonGlyphActor::OnLocalQuestUpdated); // +0x308, +0xA8
}

void AA2ProgressionButtonGlyphActor::SetGlyphDifficulty(int32 Difficulty)
{
	GetCosmeticLoadout()->SetMaterialVector2Parameter(EA2CosmeticMaterialVec2Param::PlayerId, FVector2D((float)(Difficulty % 10), (float)(Difficulty / 10))); // 0x145416540
}
// IGlyphMeshInterface +0x18, 0x1455105e0 (folded)
void AA2ProgressionButtonGlyphActor::SetGlyphIndex(int32 GlyphIndex)
{
	GetCosmeticLoadout()->SetMaterialScalarParameter(EA2CosmeticMaterialScalarParam::PatternTextureIndex, (float)GlyphIndex); // 0x145416530
}
// IGlyphMeshInterface +0x20, 0x145510610 (folded)
void AA2ProgressionButtonGlyphActor::SetGlyphColor(const FLinearColor& Color)
{
	GetCosmeticLoadout()->SetMaterialVector4ParameterWithLinearColor(EA2CosmeticMaterialVec4Param::Color1, Color); // 0x145416580
}
