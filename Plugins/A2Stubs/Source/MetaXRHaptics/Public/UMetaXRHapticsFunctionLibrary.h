// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "MetaXRHapticsTypes.h"
#include "UMetaXRHapticsFunctionLibrary.generated.h"

class AActor;
class UMetaXRHapticClip;
class UMetaXRHapticsPlayerComponent;

// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class METAXRHAPTICS_API UMetaXRHapticsFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	static UMetaXRHapticsPlayerComponent* SpawnHapticsPlayerComponent(AActor* ActorToAttachTo, UMetaXRHapticClip* HapticClip, const EMetaXRHapticController Controller, const int32 Priority, const float Amplitude, const float FrequencyShift, const bool bIsLooping); // thunk 0x144ae9b30

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
