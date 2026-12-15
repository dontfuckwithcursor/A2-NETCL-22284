#include "AA2MassSpawner.h"

// ctor 0x145462480
AA2MassSpawner::AA2MassSpawner(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bReplicates = true;     // +0x67 |= 8
	bAlwaysRelevant = true; // +0x64 |= 8
}

