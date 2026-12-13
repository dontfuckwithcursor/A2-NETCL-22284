// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "OVRPlatformTypes.h"
#include "UObject/NoExportTypes.h"
#include "UOvrDestinationPagesMethods.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class OVRPLATFORM_API UOvrDestinationPagesMethods : public UObject
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	static FOvrDestination DestinationPages_GetElement(const FOvrDestinationPages& Model, int64 Index); // thunk 0x14491f7a0
	UFUNCTION(BlueprintCallable, Category="A2")
	static FString DestinationPages_GetNextUrl(const FOvrDestinationPages& Model); // thunk 0x14491f920
	UFUNCTION(BlueprintCallable, Category="A2")
	static int64 DestinationPages_GetSize(const FOvrDestinationPages& Model); // thunk 0x14491fa30
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool DestinationPages_HasNextPage(const FOvrDestinationPages& Model); // thunk 0x14491fb00

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
