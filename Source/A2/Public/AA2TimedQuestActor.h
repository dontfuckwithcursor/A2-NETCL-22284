// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AAProgressionTypes.h"
#include "GameFramework/Actor.h"
#include "UA2CosmeticInterface.h"
#include "UA2OwningConnectionInterface.h"
#include "UGlyphMeshInterface.h"
#include "AA2TimedQuestActor.generated.h"

class AVRPawn;
class UA2CosmeticLoadout;
class UA2GlyphMeshComponent;
class UA2QuestProgressComponent;
class USceneComponent;

// shipping size 0x2F0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2TimedQuestActor : public AActor, public IA2OwningConnectionInterface, public IA2CosmeticInterface, public IGlyphMeshInterface
{
	GENERATED_BODY()
public:
	bool bGlyphMeshRegistered = false; // shipping +0x2B8 (ctor 0, set by BeginPlay after registering the glyph mesh; name INFERRED)
	UPROPERTY(Instanced)
	TObjectPtr<USceneComponent> RootSceneComponent; // 0x02C0
	UPROPERTY(VisibleAnywhere, Category="A2")
	TObjectPtr<UA2CosmeticLoadout> CosmeticLoadout; // 0x02C8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2GlyphMeshComponent> GlyphMeshComponent; // 0x02D0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2QuestProgressComponent> QuestProgressComponent; // 0x02D8
	UPROPERTY(Transient)
	TObjectPtr<AVRPawn> UniqueClientPawn; // 0x02E0

	UFUNCTION(BlueprintCallable, Category="A2")
	virtual void CompleteQuestFromUniqueClientInteraction(); // slot 228, 0x1454f16f0 (AA2RedCoinTimedQuestActor overrides it)
	UFUNCTION(BlueprintCallable, Category="A2")
	virtual void FailQuestFromUniqueClient(); // slot 229, 0x1454f5630 (folded with StopTimerFromUniqueClient, slot 230)
	UFUNCTION()
	virtual void OnLocalQuestUpdated(const FAARuntimeQuestState& Quest); // thunk 0x14534d480
	UFUNCTION(BlueprintCallable, Category="A2")
	void StartTimerLocallyForUniqueClient(AVRPawn* Pawn, uint8 Argument); // thunk 0x14534e180
	UFUNCTION(BlueprintCallable, Category="A2")
	virtual void StopTimerFromUniqueClient(); // thunk 0x143d84c20
	UFUNCTION()
	void TestUniqueClientInteraction(); // thunk 0x14534e4f0

	// Game virtuals in shipping (vtable 0x148592968, 232 slots): 227 OnLocalQuestUpdated, 228 CompleteQuestFromUniqueClientInteraction,
	// 229 FailQuestFromUniqueClient, 230 StopTimerFromUniqueClient, 231 TickUniqueClientTimer. CL 31419 has no server timers or ActivePlayers.
	AA2TimedQuestActor(const FObjectInitializer& ObjectInitializer); // 0x1454e48e0
	virtual void BeginPlay() override; // slot 114, 0x1454ed2e0
	virtual void Tick(float DeltaSeconds) override; // slot 158, 0x145513b50
	// IA2OwningConnectionInterface (+0x2A0, I-vtable 0x1485930a8: +0x10 = 0x1455019c0; +0x18 is not overridden)
	virtual void OnClientOwningConnectionInteraction(AVRPawn* InstigatorPawn, uint8 Argument) override;
	virtual void TickUniqueClientTimer(float DeltaSeconds); // slot 231, 0x14179f800

protected:
	float UniqueClientTime = 0.f; // shipping +0x2E8
	bool bUniqueClientTimerRunning = false; // shipping +0x2EC
public:
	UFUNCTION(BlueprintPure, Category="A2")
	UA2CosmeticLoadout* GetCosmeticLoadout() const; // thunk 0x144bfed90 (I-vtable impl 0x140fb7c60, shared)

	// IGlyphMeshInterface (CL 31419; identical folded code in AA2TimedQuestActor and AA2ProgressionButtonGlyphActor)
	virtual void SetGlyphDifficulty(int32 Difficulty) override; // 0x145510640
	virtual void SetGlyphIndex(int32 GlyphIndex) override;      // 0x1455105e0
	virtual void SetGlyphColor(const FLinearColor& Color) override; // 0x145510610
};
