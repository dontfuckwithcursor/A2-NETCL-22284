// @wip (CL 31419 delta; deviation D-31419-CONFIG)
// CL 31419 moved the config subsystem to the NetConfig module as UAAConfig (UWorldSubsystem, shipping size 0x1E8): its values live in a
// generic NetConfig block at +0x50 whose value buffer pointer sits at +0x180 (block +0x130), and keys are plain int32 offsets
// (accessors 0x1452ffb20 = block address, 0x14543f970 = value address; fallback default blocks 0x149d6ff60 / 0x149d70090).
// That block and its live NetVars binding are not reconstructed yet. This non-reflected shim keeps the CL 22284 call shape
// (UA2Config::GetConfigValues / GetConfigValuePtr) so reconstructed callers read the same values: one process-wide block built from
// the A2 schema (A2ConfigSchema.h) and seeded once from Content/NetVars/config.json. Live config changes are not seen.
#pragma once

#include "CoreMinimal.h"
#include "A2ConfigSchema.h"

class UObject;

struct A2_API UA2Config
{
	// stands in for 0x1452ffb20: the config block for Context's world.
	static uint8* GetConfigValues(const UObject* Context);
	// stands in for 0x14543f970: address of Key's value for Context's world.
	static uint8* GetConfigValuePtr(const UObject* Context, const FA2ConfigKey& Key);
};
