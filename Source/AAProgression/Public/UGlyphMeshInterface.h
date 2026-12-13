// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAProgressionTypes.h"
#include "UObject/Interface.h"
#include "UGlyphMeshInterface.generated.h"


// shipping size 0x28
UINTERFACE(BlueprintType)
class AAPROGRESSION_API UGlyphMeshInterface : public UInterface
{
	GENERATED_BODY()
};

class AAPROGRESSION_API IGlyphMeshInterface
{
	GENERATED_BODY()

public:
	// CL 31419 native interface slots, called by UA2GlyphMeshComponent::OnLocalQuestUpdated 0x14470c750 in the order +0x10, +0x20, +0x18.
	// Names INFERRED from what the implementers (AA2TimedQuestActor, AA2ProgressionButtonGlyphActor; folded code 0x145510640 /
	// 0x1455105e0 / 0x145510610) write into their cosmetic loadout.
	virtual void SetGlyphDifficulty(int32 Difficulty) {}       // +0x10: FAAQuestEntry::Difficulty (+0x108)
	virtual void SetGlyphIndex(int32 GlyphIndex) {}            // +0x18: FAAQuestEntry::Runtime_Glyph (+0xE8)
	virtual void SetGlyphColor(const FLinearColor& Color) {}   // +0x20: the per-state glyph colour
};
