// A2 serialized-blob versions (SandboxEngine). Byte blobs written by A2 (data table layouts / styles / cells, project data, ...) start with
// a version byte; readers hand it to the archive (0x1447b2ce0) so tagged properties are read with the package / engine version they were
// written with. Registry: static TMap 0x149d89b30 (filled by 0x140ea3a60[22284]), current version: global 0x14b5e0f20[22284].
#pragma once

#include "CoreMinimal.h"

// 0x14b5e0f20[22284]: the version written into new blobs
constexpr uint8 GSandboxSerializationVersion = 2;

// 0x1447b2ce0: when Version is not the current one, sets Ar's UE package version and engine version from the registry
// (1 = UE4 522 / UE5 1008, engine 5.1.1; 2 = UE4 522 / UE5 1012, engine 5.4.1). An unknown version logs an error and leaves Ar unchanged.
SANDBOXENGINE_API void SandboxApplySerializationVersion(FArchive& Ar, uint8 Version);
