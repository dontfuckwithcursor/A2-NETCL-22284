// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "MetaXRHapticsTypes.h"
#include "UObject/NoExportTypes.h"
#include "UMetaXRHapticClip.generated.h"


// shipping size 0x38
UCLASS(Blueprintable, BlueprintType)
class METAXRHAPTICS_API UMetaXRHapticClip : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TArray<uint8> ClipData; // 0x0028

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
