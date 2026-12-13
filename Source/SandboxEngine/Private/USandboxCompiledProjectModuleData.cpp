// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14465b360); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144757850): cited-game function CHANGED since CL 22284 (0x1446d1da0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144757bc0): owned function CHANGED since CL 22284 (0x1446d2000); re-reconstruct from the 31419 binary
// NOTE: Done: BeginDestroy (slot 22, 0x144751b90) and SerializeCompiledData (slot 87, 0x144757bc0).
#include "USandboxCompiledProjectModuleData.h"
#include "NetVarStore.h"

// slot 22, 0x144751b90
void USandboxCompiledProjectModuleData::BeginDestroy()
{
	LevelNode.Reset(); // `if (Node) NetVarReleaseNode(Node)` (0x1446d8600), then cleared
	Super::BeginDestroy(); // UObject::BeginDestroy 0x1412e2940
}

// slot 87, 0x144757bc0
void USandboxCompiledProjectModuleData::SerializeCompiledData(FArchive& Ar)
{
	Super::SerializeCompiledData(Ar); // 0x144757850
	Ar << Scripts;                    // +0x168, 0x1410479f0
	if (!Ar.IsLoading())
	{
		NetVarSerializeNode(Ar, LevelNode.Get()); // 0x1446deba0
	}
	else
	{
		LevelNode = NetVarDeserializeNode(Ar); // 0x14465b360[22284] (no error check here, unlike USandboxProjectModuleData)
	}
}
