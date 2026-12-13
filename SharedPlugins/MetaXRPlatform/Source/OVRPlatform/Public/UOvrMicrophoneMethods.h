// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "OVRPlatformTypes.h"
#include "UObject/NoExportTypes.h"
#include "UOvrMicrophoneMethods.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class OVRPLATFORM_API UOvrMicrophoneMethods : public UObject
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	static void Microphone_SetAcceptableRecordingDelayHint(FOvrMicrophone& Model, int64 DelayMs); // thunk 0x1449207b0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Microphone_Start(FOvrMicrophone& Model); // thunk 0x144920890
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Microphone_Stop(FOvrMicrophone& Model); // thunk 0x144920920

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
