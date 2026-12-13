// @wip (CL 31419: carried from CL 22284 A2ImGui/AAMass, classes renamed; not yet verified against the 31419 binary)
// CL 22284 marker was: @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AxMassTypes.h"
#include "Engine/AssetManager.h"
#include "UAxMassAssetManager.generated.h"

class UMassEntityConfigAsset;

// shipping size 0x4E0
UCLASS(Blueprintable, BlueprintType)
class AXMASS_API UAxMassAssetManager : public UAssetManager
{
	GENERATED_BODY()
public:

	UFUNCTION(BlueprintPure, Category="A2")
	static UAxMassAssetManager* GetAxMassAssetManager(); // thunk 0x14521b940
	UFUNCTION(BlueprintCallable, Category="A2")
	void Load(UMassEntityConfigAsset* EntityConfig); // thunk 0x14521b970

	virtual void PostInitialAssetScan() override; // 0x14521b6b0

private:
	TArray<FAssetData> MassDataAssets; // +0x4D0 (all "AxMassDataAsset" primary assets, filled in PostInitialAssetScan)
};
