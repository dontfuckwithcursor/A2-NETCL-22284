// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "OVRPlatformTypes.h"
#include "UObject/NoExportTypes.h"
#include "UOvrProductPagesMethods.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class OVRPLATFORM_API UOvrProductPagesMethods : public UObject
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	static FOvrProduct ProductPages_GetElement(const FOvrProductPages& Model, int64 Index); // thunk 0x144920c20
	UFUNCTION(BlueprintCallable, Category="A2")
	static FString ProductPages_GetNextUrl(const FOvrProductPages& Model); // thunk 0x144920e60
	UFUNCTION(BlueprintCallable, Category="A2")
	static int64 ProductPages_GetSize(const FOvrProductPages& Model); // thunk 0x144920f70
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool ProductPages_HasNextPage(const FOvrProductPages& Model); // thunk 0x144921040

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
