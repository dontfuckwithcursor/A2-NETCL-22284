// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1446c59d0): cited-game function CHANGED since CL 22284 (0x14464c430); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446cae90): cited-game function CHANGED since CL 22284 (0x144650410); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446cb2c0): cited-game function CHANGED since CL 22284 (0x1446507c0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446d17a0): owned function CHANGED since CL 22284 (0x1446562b0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x144656313); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x144656323); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x144656371); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1446564a5); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1446564c3); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446e24b0): cited-game function CHANGED since CL 22284 (0x1446666e0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446e5630): cited-game function CHANGED since CL 22284 (0x14466a540); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446716c0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446f1400): cited-game function CHANGED since CL 22284 (0x144675870); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14467ebf0); re-reconstruct from the 31419 binary
// NOTE: mc helper #25 / #29 / #39: complete. BeginPlay's three open items are done: (c) UNetVarSystem::LoadJsonFileIntoRef 0x1446e5630 (mc #29),
// NOTE:   (a) Store->Data.Name = GetName() (store +0x5A8 = data +0x5A0) and (b) Store->Data.Unknown5C0 = 1 (store +0x5C8) (mc #39, pedis 0x144656313[22284]..71).
// NOTE:   Real: default ctor 0x1446bb1d0 (PrimaryActorTick.bCanEverTick only; configPath = default FString; +0x298 not written).
// NOTE:   EndPlay 0x1446df0a0 (delete Store through the store deleting dtor 0x1446cb2c0, Store left dangling, then Super).
// NOTE:   Tick 0x143039f30 (shared one-jmp body = Super::Tick, AActor slot 158 0x143511db0). Dtor 0x1446cae90 is compiler-generated (frees configPath).
// NOTE: Findings: 0x1446e5630 = UNetVarSystem "load JSON file into ref" (NetVarReadJsonFile 0x1446e1880, LogTemp Error off_148023AC8 when it
// NOTE:   fails, NetVarLoadJsonRootObject 0x1446e5960 with "root", then per root child the store's AddPendingNode 0x1446ee760 + 0x1446f8ca0
// NOTE:   (Ref.Id.Local.Index, pending index), then 0x1446716c0[22284] on the system). The store dtor 0x1446cb2c0 frees data +0x5A0 and +0x5B0 separately.
// NOTE:   UNetVarsManager::LoadJSONIntoRootObject's exec thunk 0x14467ebf0[22284] calls no impl at all (it only copies jsonFilePath by value
// NOTE:   and frees the params), so shipping's body is empty.
#include "ALocalNetworkedVaraibleConfig.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "UNetVarSystem.h"
#include "UNetVarsManager.h"
#include "Misc/Paths.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(ALocalNetworkedVaraibleConfig, configPath) == 0x2A8, "ALocalNetworkedVaraibleConfig::configPath +0x2A8");
static_assert(sizeof(ALocalNetworkedVaraibleConfig) == 0x2B8, "ALocalNetworkedVaraibleConfig shipping size 0x2B8");
#endif

// 0x1446bb1d0 (ictor; the ctor is inlined into it)
ALocalNetworkedVaraibleConfig::ALocalNetworkedVaraibleConfig()
{
#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
	static_assert(STRUCT_OFFSET(ALocalNetworkedVaraibleConfig, Store) == 0x2A0, "ALocalNetworkedVaraibleConfig::Store +0x2A0 (0x1446d17a0, 0x1446df0a0)");
#endif
	PrimaryActorTick.bCanEverTick = true; // or byte [+0x3A], 2
}

// slot 114, 0x1446d17a0
void ALocalNetworkedVaraibleConfig::BeginPlay()
{
	Super::BeginPlay(); // 0x1434e8890

	Store = new FNetVarStore(); // Malloc 0x670 + 0x1446c3f20 (no null check on the result before the next write)
	Store->Data.bUnknown5C2 = 1; // store +0x5CA
	Store->Data.Name = GetName(); // 0x144656313[22284] FName::ToString(NamePrivate) 0x14115cf10, move-assigned to store +0x5A8 (0x144656323[22284])
	Store->Data.Unknown5C0 = 1;   // store +0x5C8 (0x144656371[22284])

	const FString ConfigFilePath = FPaths::Combine(FPaths::ProjectContentDir(), configPath); // 0x1411234e0, CombineInternal 0x141111840 (2 parts)

	bool bSuccess = false;
	FString InfoMessage;
	UNetVarSystem* System = UNetVarsManager::Get(GetWorld())->netVarSystem; // 0x1446e0de0, no null checks

	{
		// The store's root node {1, 0} with the system as holder. Built in place like UNetVarSystem's RootRef temp (0x1446c59d0):
		// word 0x0100 at +0x40 (Unknown41 = 1), bSkipCache = 1, registered through System->RefTracker (0x1446cc3a0), released at scope end (0x1446f1400).
		const FNetVarId RootId(Store, FNetVarLocalId(1, 0));
		FNetVarRef Root(RootId.GetParentId(false), RootId, System, true); // 0x1446e24b0
		Root.Unknown41 = 1;

		System->LoadJsonFileIntoRef(ConfigFilePath, bSuccess, InfoMessage, Root); // 0x1446564c3[22284] -> 0x1446e5630 (path copied by value, 0x1446564a5[22284])

		System->InstanceStores.Add(Store); // inlined Add on +0x140 (TArray8_ResizeGrow)
	}
}

// slot 115, 0x1446df0a0
void ALocalNetworkedVaraibleConfig::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	delete Store; // null-checked call of the store deleting dtor 0x1446cb2c0(Store, 1); Store is not reset
	Super::EndPlay(EndPlayReason); // tail jmp 0x1434f09d0
}

// slot 158, 0x143039f30 (one jmp to AActor::Tick 0x143511db0; ICF-shared with AGolfCup::Tick)
void ALocalNetworkedVaraibleConfig::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}
