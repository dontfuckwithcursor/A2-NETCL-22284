// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x144757850): cited-game function CHANGED since CL 22284 (0x1446d1da0); re-reconstruct from the 31419 binary
// NOTE: Done: SerializeCompiledData (slot 87, 0x144757df0).
#include "USandboxCompiledProjectQuestData.h"

// slot 87, 0x144757df0
void USandboxCompiledProjectQuestData::SerializeCompiledData(FArchive& Ar)
{
	Super::SerializeCompiledData(Ar); // 0x144757850
	FAAQuestFullTable::StaticStruct()->SerializeTaggedProperties(Ar, (uint8*)&QuestData, FAAQuestFullTable::StaticStruct(), nullptr); // +0x160
}
