// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "OVRPlatformTypes.h"
#include "UObject/NoExportTypes.h"
#include "UOvrUserCapabilityPagesMethods.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class OVRPLATFORM_API UOvrUserCapabilityPagesMethods : public UObject
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	static FOvrUserCapability UserCapabilityPages_GetElement(const FOvrUserCapabilityPages& Model, int64 Index); // thunk 0x144921610
	UFUNCTION(BlueprintCallable, Category="A2")
	static FString UserCapabilityPages_GetNextUrl(const FOvrUserCapabilityPages& Model); // thunk 0x144921810
	UFUNCTION(BlueprintCallable, Category="A2")
	static int64 UserCapabilityPages_GetSize(const FOvrUserCapabilityPages& Model); // thunk 0x144921920
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool UserCapabilityPages_HasNextPage(const FOvrUserCapabilityPages& Model); // thunk 0x1449219f0

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
