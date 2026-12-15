// @wip NOT COMPLETE: PushNetVars needs the native Luau table ref + UNetVarSystem push (Luau/NetVars cluster)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "AModuleSlot.generated.h"

class AActor;
class ATicketManager;
class UBoxComponent;
class ULoadedGameMode;
class UModuleState;
class USceneComponent;

// shipping size 0x450
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class SANDBOXENGINE_API AModuleSlot : public AActor
{
	GENERATED_BODY()
public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBallSettingsChanged, const FBallSettings&, BallSettings);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnTeamSizesChangedBlueprint, int32, TeamIndex, int32, NewTeamSize, int32, NewMaxTeamSize);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bShouldUpdateBallIndicatorsWhenPlayerJoinsTeam = false; // 0x02A4
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<TObjectPtr<AActor>> DiscEntities; // 0x02A8
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<USceneComponent> GameStateManagerComponent; // 0x02B8
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<USceneComponent> GameSoundManagerComponent; // 0x02C0
	UPROPERTY()
	TArray<TWeakObjectPtr<AModuleSlot>> SlotsOnTopOfMe; // 0x02C8
	UPROPERTY(BlueprintAssignable, Category="A2")
	FOnTeamSizesChangedBlueprint OnTeamSizesChangedBlueprint; // 0x02D8
	UPROPERTY(BlueprintAssignable, Category="A2")
	FOnBallSettingsChanged OnBallSettingsChanged; // 0x02E8
	// non-reflected (mc helper #49): handles of the UModuleState native delegates bound by the ModuleState-ready lambda of BeginPlay
	// (0x144753160 -> 0x14474c930). CL 31419 keeps them after OnBallSettingsChanged (gap +0x2F8..+0x30F); EndPlay 0x144758050 resets them.
	FDelegateHandle TicketManagerSpawnedHandle; // shipping +0x2F8 (State +0x7C0; 22284 +0x2E0, Execute 0x1446d2ab0[22284])
	FDelegateHandle TicketManagerRemovedHandle; // shipping +0x300 (State +0x7D8; 22284 +0x2E8, Execute 0x1446d2f00[22284])
	FDelegateHandle TeamColorsChangedHandle;    // shipping +0x308 (State +0x780; 22284 +0x2F0, Execute 0x1446d2a90[22284])
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bShouldLoadOnStart = false; // 0x0310
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bHasModuleSlotLoadedYetOnClient = false; // 0x0311
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bUseRollbackNetcode = false; // 0x0312
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bShouldRunUnitTests = false; // 0x0313
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bAllObjectsVisibleAtAllTimes = false; // 0x0314
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TObjectPtr<UModuleState> ModuleState; // 0x0318
	// non-reflected, shipping +0x308 (mc helper #45): callbacks queued by CallWhenModuleStateReady 0x14475ff20 (TFunction stride 0x40),
	// drained in BeginPlay 0x144752730.
	TArray<TFunction<void(UModuleState*)>> PendingModuleStateCallbacks;
	UPROPERTY()
	FTransform LuauTransform; // 0x0330
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> Root; // 0x0390
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> Bounds; // 0x0398
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Replicated, Category="A2")
	FString SlotID; // 0x03A0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FString VisibleName; // 0x03B0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	FName GeneratedSlotID; // 0x03C0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSet<FName> AllowedObjectCategories; // 0x03C8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FString SlotIDPrefix; // 0x0418
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FString DefaultGamemodePath; // 0x0428
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<ATicketManager> TicketManager; // 0x0438
	UPROPERTY(BlueprintReadOnly, Transient, Category="A2")
	TObjectPtr<ULoadedGameMode> LoadedGameMode; // 0x0440
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Replicated, Category="A2")
	bool IsLiveSubModuleSlot = false; // 0x0448
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Replicated, Category="A2")
	bool IsADependency = false; // 0x0449

	// shipping +0x298 (non-reflected, before the first property): load progress of the slot's gamemode. 2 = loading (0x1446d3c40[22284]),
	// 6 = attaching (0x1446ee2e0[22284]), 7 = loaded. Name INFERRED.
	int32 LoadingState = 0;

	AModuleSlot(); // shipping 0x144747040

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void BeginPlay() override; // slot 114, 0x144752730 (mc helper #49)
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 115, 0x144758050

	// 0x14475ff20 (mc helper #45, name INFERRED): runs Callback now if ModuleState is set, otherwise queues a copy for BeginPlay.
	void CallWhenModuleStateReady(TFunction<void(UModuleState*)> Callback);

	UFUNCTION(BlueprintCallable, Category="A2")
	void GenerateUniqueSlotID(FName SlotPrefix); // thunk 0x144723e40
	UFUNCTION(BlueprintCallable, Category="A2")
	void HandleLoadingGamemode(); // thunk 0x144724650
	UFUNCTION()
	FTransform LuauGetTransform(); // thunk 0x1447246a0
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category="A2")
	void OnBeginGamemode();
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category="A2")
	void OnTeamColorsChangedModuleSlotEvent(const TArray<FTeamColor>& Colors); // UHT event caller 0x14469E000[22284]
	UFUNCTION(BlueprintCallable, Category="A2")
	void PushNetVars(); // thunk 0x1447247b0
	UFUNCTION()
	void UpdateSlotIDFromPosition(); // thunk 0x1447252f0

	// CL 31419 0x144782150 (new; name INFERRED): if (ModuleState) ModuleState->BroadcastBallSettings() (tail jump 0x1447787b0).
	// Callers: UBallSpawnerComponent slot 200 0x1453e7cb0, ADiscEntity::OnRep_ModuleSlot 0x145408100.
	void BroadcastBallSettings();
};
