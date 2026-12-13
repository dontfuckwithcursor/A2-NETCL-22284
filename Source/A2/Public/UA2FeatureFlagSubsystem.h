// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "NetVarRef.h"
#include "Subsystems/EngineSubsystem.h"
#include "UA2FeatureFlagSubsystem.generated.h"


// shipping size 0x120
UCLASS(Blueprintable, BlueprintType, Config=Game)
class A2_API UA2FeatureFlagSubsystem : public UEngineSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY(Config)
	TArray<FA2FeatureFlag> FeatureFlagDefinitions; // 0x0030
	UPROPERTY(Config)
	TArray<FA2FeatureFlagValue> FeatureFlagValues; // 0x0090

	UFUNCTION(BlueprintCallable, Category="A2")
	void AddFeatureFlag(const FA2FeatureFlag& NewFlag); // thunk 0x145318f50
	UFUNCTION(BlueprintCallable, Category="A2")
	void AddFeatureFlagWithValue(const FA2FeatureFlag& NewFlag, const FA2FeatureFlagValue& NewValue); // thunk 0x145319080
	UFUNCTION(BlueprintCallable, Category="A2")
	bool GetFeatureFlag(FName FlagName, FA2FeatureFlag& OutFlag); // thunk 0x1453194e0


protected:
	// Non-reflected native layout (reflection.json: 2 reflected props, FeatureFlagDefinitions +0x30 and FeatureFlagValues +0x90, size 0x120).
	// The ctor 0x145317ba0 (inlined implicit ctor) inits both maps, writes byte +0xF0 = 0 and builds +0x108 as FString(ANSI "" 0x1473e7c90);
	// +0xF8 / +0x100 / +0x118 are not written. Offsets asserted in UA2FeatureFlagSubsystem.cpp (BindToWorld).
	TMap<FName, FA2FeatureFlag> FeatureFlagsByName; // shipping +0x040 (non-reflected)
	TMap<FName, FA2FeatureFlagValue> FeatureFlagValuesByName; // shipping +0x0A0 (non-reflected)
	bool bBoundToWorld = false;                     // shipping +0x0F0 (BindToWorld sets 1; no reader found; name inferred)
	uint8 Pad0F1[0x07];                             // shipping +0x0F1 (not written by the ctor)
	// shipping +0x0F8: the "config"/"featureFlags" subscription (BindToWorld 0x145379f90[22284] copies the qword/int32 and move-assigns the FString).
	// Its FString default (FString("")) is the +0x108 store of the ctor.
	FNetVarSubscriptionHandle FeatureFlagsSubscription;

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // 0x1453c9380
	// slot 49, 0x140ff23c0 (COMDAT-shared body `return *(this + 0x118)`): the bound world.
	virtual UWorld* GetWorld() const override;

	// 0x145379f90[22284] (name inferred). Callers: AAxGameState::HandleBeginPlay 0x1453eb700[22284] and AAxGameState::Tick.
	// Stores the world, subscribes to the "config"/"featureFlags" net var and re-applies every flag (0x145374750[22284]).
	void BindToWorld(class UWorld* InWorld);

protected:
	class UWorld* BoundWorld; // shipping +0x118 (raw pointer store, written by BindToWorld; not written by the ctor)

	// 0x145374750[22284] (name inferred): the subscription callback. For every definition (by-value copy), ApplyFeatureFlagValue(FeatureFlagsByName[Name]).
	void OnFeatureFlagsNetVarChanged();
	// 0x1453c85c0 (name inferred): applies the FeatureFlagValuesByName entry, or logs a warning (A2FeatureFlagSubsystem.cpp:108).
	void ApplyFeatureFlagDefaultValue(FA2FeatureFlag& Flag);
	// 0x1453c8330 (name inferred): command-line override "<Name>=" (FParse by type).
	void ApplyFeatureFlagCommandLineValue(FA2FeatureFlag& Flag);

	void ApplyFeatureFlagValue(FA2FeatureFlag& Flag); // shipping 0x1453c81b0
};
