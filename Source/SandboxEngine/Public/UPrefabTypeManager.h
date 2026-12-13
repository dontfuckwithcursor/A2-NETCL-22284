// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "ULuauBehavior.h"
#include "UObject/NoExportTypes.h"
#include "UPrefabTypeManager.generated.h"


// shipping size 0x78
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API UPrefabTypeManager : public UObject
{
	GENERATED_BODY()

public:
	// +0x28 (CL 31419; non-reflected): per ULuauBehavior class, keyed by the CDO's ComponentFName, the networked properties its slot 192 registers.
	// Filled by USandboxEngine::RegisterLuauBehaviorClasses 0x1447c7170 (FindOrAdd 0x14478e260; pair stride 40); read by ULuauBehavior slots
	// 193 / 197 / 204. Name INFERRED. UPrefabTypeManager is 0x78 = UObject 0x28 + this map 0x50.
	TMap<FName, FLuauBehaviorNetworkedProperties> NetworkedPropertiesByComponent;
};
