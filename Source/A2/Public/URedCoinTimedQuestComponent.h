// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AAProgressionTypes.h"
#include "SandboxEngineTypes.h"
#include "ULuauBehavior.h"
#include "URedCoinTimedQuestComponent.generated.h"

class AA2RedCoinActor;
class FNetworkedObject;

// One coin of the "CoinTransforms_v2" behavior data (shipping element stride 112 / 0x70; TArray serializers 0x1454e2cd0 (format 2) and
// 0x1454e3210 (format 1), element serializers 0x1454e7990 / 0x1454e8b40). Plain C++ (not reflected). Type and field names INFERRED.
// Loading default (inlined in both array serializers): identity transform, +0x64..+0x6B zeroed (NAME_None); +0x60 / +0x61 are not written.
struct FRedCoinEntry
{
	FTransform Transform;          // +0x00 (operator<< 0x141a3bbd0: rotation, translation, scale); applied as the coin's relative transform
	bool bCollectedByDisc = false; // +0x60 -> AA2RedCoinActor +0x2A0; collision profile "OverlapOnlyProp" (true) / "OverlapOnlyPawn" (false)
	bool bUnknown61 = false;       // +0x61 serialized by format 2 only; format-1 data is converted with true (0x1454f64a0); not read by the sync
	FName CoinType;                // +0x64 key into URedCoinTimedQuestComponent::CoinTypes (NAME_None: the default RedcoinBlueprint)
};
static_assert(sizeof(FRedCoinEntry) == 0x70, "shipping coin entry stride 112");
// shipping size 0x5A0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API URedCoinTimedQuestComponent : public ULuauBehavior
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadOnly, Transient, Category="A2")
	float DoubleTickSoundDuration = 0.f; // 0x0450
	UPROPERTY(BlueprintReadOnly, Transient, Category="A2")
	float Duration = 0.f; // 0x0454
	UPROPERTY(BlueprintReadOnly, Transient, Category="A2")
	FProgressionQuestReference TargetQuest; // 0x0458
	UPROPERTY(BlueprintReadOnly, Transient, Category="A2")
	EA2RedCoinThrusterResponseType ThrusterResponseType; // 0x0468
	UPROPERTY(BlueprintReadOnly, Transient, Category="A2")
	FA2PreventQuestCheatingParams QuestParams; // 0x0469
	UPROPERTY(EditAnywhere, Category="A2")
	TSubclassOf<AA2RedCoinActor> RedcoinBlueprint; // 0x0470
	UPROPERTY()
	TArray<TObjectPtr<AA2RedCoinActor>> SpawnedCoins; // 0x0478

	// ---- Non-reflected members between SpawnedCoins and CoinTypes (ctor 0x1454e6640, coin sync 0x14551a5a0). Plain C++. ----
	TArray<FRedCoinEntry> CoinEntries;   // +0x488 the decoded "CoinTransforms_v2" entries of the last sync (one per spawned coin)
	int32 Unknown498 = 0;                // +0x498 zeroed by the ctor; decremented once per coin destroyed by the sync; use unknown
	// +0x4A0 / +0x4F0: two TMaps with 32-byte elements (FString at +0, int32 at +0x10; set copy-assign 0x1440addf0). The sync copies
	// +0x4A0 into +0x4F0; nothing else among the class's functions touches either, so the key/value meaning is unknown.
	TMap<FString, int32> Unknown4A0;     // +0x4A0
	TMap<FString, int32> Unknown4F0;     // +0x4F0
	bool Unknown540 = false;             // +0x540 zeroed by the ctor; use unknown

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TMap<FName, FCoinType> CoinTypes; // 0x0548

	UFUNCTION()
	void OnBeforeEnterCoinEditMode(); // thunk 0x14531db40
	UFUNCTION()
	void OnCheated(); // thunk 0x14538e420
	UFUNCTION()
	void OnEnterCoinEditMode(); // thunk 0x14531db40
	UFUNCTION()
	void OnExitCoinEditMode(); // thunk 0x14531db40

	URedCoinTimedQuestComponent(); // 0x1454e6640

	// ULuauBehavior game virtual overrides (primary vtable URedCoinTimedQuestComponent_VFT 0x148614380)
	virtual FLuauBehaviorMigrations LuauSlot191_GetMigrations() override;                                  // slot 191, 0x1454f8650
	virtual bool LuauSlot193_UpgradeObjectData(int32 NewVersion, FNetworkedObject* ObjectData, USandboxEngine* SandboxEngine) override;   // slot 193, 0x1454f8df0
	virtual void LuauSlot197_OnServerDataChanged() override; // slot 197, 0x145500340
	virtual void LuauSlot198_BindServerData() override;      // slot 198, 0x145483c90[22284]
	virtual void LuauSlot200_BindGameData() override;        // slot 200, 0x14545a580[22284]
	virtual void LuauSlot201_UnbindNetVars() override;       // slot 201, 0x1454ec3e0
	virtual void LuauSlot204_BuildDefaults(FNetworkedObject* Defaults) override; // slot 204, 0x14546d910[22284]
	virtual void LuauSlot208_ShowQuestObjects() override;    // slot 208, 0x145471e00[22284]
	virtual void LuauSlot209_HideQuestObjects() override;    // slot 209, 0x145500790

private:
	// Quest delegate targets bound by slot 196 on UClientProgression's per-quest delegates (native, not UFUNCTIONs).
	void HandleQuestStarted();                                // 0x1454ff760
	void HandleQuestEnded(EQuestDelegateEndReason EndReason); // 0x1454ff3f0

	// 0x1454f64a0: the "CoinTransforms_v2" leaf of ServerDataRef decoded (format 1 converted); empty when the leaf is missing.
	TArray<FRedCoinEntry> ReadCoinEntries() const;
	// 0x14551a5a0: spawns / destroys / places the coin actors from the "CoinTransforms_v2" server data.
	void SyncCoins();
	// slot 192, 0x1454f8df0 (CL 31419): registers the networked UPROPERTYs below with the class registry (FLuauBehaviorNetworkedProperties).
	virtual void LuauSlot192_RegisterNetworkedProperties(FLuauBehaviorNetworkedProperties& Out) override;
};
