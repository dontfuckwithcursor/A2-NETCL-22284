// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAProgressionTypes.h"
#include "Components/StaticMeshComponent.h"
#include "UA2GlyphMeshComponent.generated.h"

class UA2QuestProgressComponent;

// shipping size 0x650
UCLASS(Blueprintable, BlueprintType, Config=Engine, EditInlineNew)
class AAPROGRESSION_API UA2GlyphMeshComponent : public UStaticMeshComponent
{
	GENERATED_BODY()
public:
	UA2GlyphMeshComponent();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	// shipping +0x5E8 (non-reflected): per-state glyph colors, written into the "GlyphColor" material parameter.
	FA2GlyphColors GlyphColors;

	// Inlined into UClientProgression::SetGlyphMeshComponentColors 0x144690bf0[22284] (original A2GlyphMeshComponent.cpp:82): stores Colors and
	// re-applies the local quest state.
	void SetColors(const FA2GlyphColors& Colors);
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UA2QuestProgressComponent> QuestProgressComponent; // 0x0640

	UFUNCTION()
	void OnLocalQuestUpdated(const FAARuntimeQuestState& Quest); // thunk 0x144719080
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetQuestProgressComponent(UA2QuestProgressComponent* Component); // thunk 0x14471a0e0
};
