// @wip ctor 0x1454e4040 done (mc #47); BeginPlay 0x14545ad20[22284] override not declared yet
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AA2ProgressionButtonActor.h"
#include "UA2CosmeticInterface.h"
#include "UGlyphMeshInterface.h"
#include "AA2ProgressionButtonGlyphActor.generated.h"

class UA2CosmeticLoadout;
class UA2GlyphMeshComponent;
class UA2QuestProgressComponent;

// shipping size 0x310
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2ProgressionButtonGlyphActor : public AA2ProgressionButtonActor, public IA2CosmeticInterface, public IGlyphMeshInterface
{
	GENERATED_BODY()
public:
	// shipping ctor 0x1454e4040 (ictor 0x1453330b0); calls AA2ProgressionButtonActor::AA2ProgressionButtonActor() 0x1454e3e20
	AA2ProgressionButtonGlyphActor();
	UPROPERTY(VisibleAnywhere, Category="A2")
	TObjectPtr<UA2CosmeticLoadout> CosmeticLoadout; // 0x02F8

	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UA2GlyphMeshComponent> GlyphMeshComponent; // 0x0300
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2QuestProgressComponent> QuestProgressComponent; // 0x0308

	UFUNCTION(BlueprintPure, Category="A2")
	UA2CosmeticLoadout* GetCosmeticLoadout() const; // thunk 0x144bfed90 (I-vtable impl 0x140fb7c60, shared)

	// IGlyphMeshInterface (CL 31419; identical folded code in AA2TimedQuestActor and AA2ProgressionButtonGlyphActor)
	virtual void SetGlyphDifficulty(int32 Difficulty) override; // 0x145510640
	virtual void SetGlyphIndex(int32 GlyphIndex) override;      // 0x1455105e0
	virtual void SetGlyphColor(const FLinearColor& Color) override; // 0x145510610

	virtual void BeginPlay() override; // slot 114, 0x1454eccb0
};
