// @wip (CL 31419: carried from CL 22284 A2ImGui/AAMass, classes renamed; not yet verified against the 31419 binary)
// CL 22284 marker was: @reconstructed
// NOTE: Both functions are reconstructed. GetAxMassAssetManager is a tail-call to UAssetManager::Get() (0x143618c40) with no cast check.
// NOTE: PostInitialAssetScan caches the asset data of every "AxMassDataAsset" primary asset in MassDataAssets (+0x4D0).
// NOTE: Load pre-builds the entity template: EntityConfig->Config (+0x30).GetOrCreateEntityTemplate(*GetWorld()) (0x144c90f80). There is no null check in shipping.
#include "UAxMassAssetManager.h"
#include "MassEntityConfigAsset.h"
#include "Engine/World.h"

// native thunk 0x14521b940
// native thunk 0x144e5d1d0[22284] (impl 0x144e5d7c0[22284])
UAxMassAssetManager* UAxMassAssetManager::GetAxMassAssetManager()
{
	return static_cast<UAxMassAssetManager*>(&UAssetManager::Get());
}

// native thunk 0x14521b970
// native thunk 0x144e5d200[22284] (impl 0x144e5d7d0[22284])
void UAxMassAssetManager::Load(UMassEntityConfigAsset* EntityConfig)
{
	EntityConfig->GetOrCreateEntityTemplate(*GetWorld());
}


// 0x14521b6b0
void UAxMassAssetManager::PostInitialAssetScan()
{
	Super::PostInitialAssetScan();
	if (UAssetManager* AssetManager = UAssetManager::GetIfInitialized())
	{
		AssetManager->GetPrimaryAssetDataList(FPrimaryAssetType(TEXT("AxMassDataAsset")), MassDataAssets);
	}
}