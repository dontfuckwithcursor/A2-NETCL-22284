// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "OVRPlatformTypes.h"
#include "UOvrPlatformUtilsLibrary.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class OVRPLATFORM_API UOvrPlatformUtilsLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintPure, Category="A2")
	static FOvrId Conv_Int64ToOvrId(int64 Id); // thunk 0x14493d2a0
	UFUNCTION(BlueprintPure, Category="A2")
	static FString Conv_OvrIdToString(const FOvrId& Id); // thunk 0x14493d330
	UFUNCTION(BlueprintPure, Category="A2")
	static bool EqualEqual_OvrIdOvrId(const FOvrId& A, const FOvrId& B); // thunk 0x14493d400
	UFUNCTION(BlueprintCallable, Category="A2")
	static FString MakeRandomSessionId(const FString& Prefix); // thunk 0x14493d4f0

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
