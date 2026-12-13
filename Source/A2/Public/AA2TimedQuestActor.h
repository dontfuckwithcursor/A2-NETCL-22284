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
	virtual void CompleteQuestFromUniqueClientInteraction(); // thunk 0x14349d700 // virtual: AA2RedCoinTimedQuestActor overrides it (CL 22284 slot 229); TODO(ida31419): confirm the slot in the 31419 vtable
	UFUNCTION(BlueprintCallable, Category="A2")
	virtual void FailQuestFromUniqueClient(); // thunk 0x14349d740
	UFUNCTION()
	virtual void OnLocalQuestUpdated(const FAARuntimeQuestState& Quest); // thunk 0x14534d480
	UFUNCTION(BlueprintCallable, Category="A2")
	void StartTimerLocallyForUniqueClient(AVRPawn* Pawn, uint8 Argument); // thunk 0x14534e180
	UFUNCTION(BlueprintCallable, Category="A2")
	virtual void StopTimerFromUniqueClient(); // thunk 0x143d84c20
	UFUNCTION()
	void TestUniqueClientInteraction(); // thunk 0x14534e4f0

	// Game virtuals in shipping (vtable 0x1484b7798[22284]): 227 OnLocalQuestUpdated, 228 FailQuestFromServer,
	// 229 CompleteQuestFromUniqueClientInteraction, 230 FailQuestFromUniqueClient, 231 StopTimerFromUniqueClient, 232 TickUniqueClientTimer.
	AA2TimedQuestActor(const FObjectInitializer& ObjectInitializer); // 0x1454e48e0
	virtual void BeginPlay() override; // slot 114, 0x14545b280[22284]
	virtual void Tick(float DeltaSeconds) override; // slot 158, 0x145486350[22284]
	// IA2OwningConnectionInterface (I-vtable +0x10 = 0x145472e00[22284]; +0x18 is not overridden)
	virtual void OnClientOwningConnectionInteraction(AVRPawn* InstigatorPawn, uint8 Argument) override;
	virtual void TickUniqueClientTimer(float DeltaSeconds); // slot 232, 0x14548aee0[22284]

protected:
	void TickServerTimers(float DeltaSeconds); // 0x14548a8a0[22284]
	void RefreshWidgetComponent(); // 0x14547b210[22284]
	FString GetPlayerNameForPawn(AVRPawn* Pawn) const; // 0x145468420[22284]

	FCriticalSection ActivePlayersLock; // shipping +0x2D8 (spin count 4000)
	bool bServerTimerRunning = false; // shipping +0x300
	bool bUniqueClientTimerRunning = false; // shipping +0x328
public:
	UFUNCTION(BlueprintPure, Category="A2")
	UA2CosmeticLoadout* GetCosmeticLoadout() const; // thunk 0x144bfed90
};
