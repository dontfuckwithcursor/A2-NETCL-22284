// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "OVRPlatformTypes.h"
#include "UObject/NoExportTypes.h"
#include "UOvrCowatchViewerPagesMethods.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class OVRPLATFORM_API UOvrCowatchViewerPagesMethods : public UObject
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	static FOvrCowatchViewer CowatchViewerPages_GetElement(const FOvrCowatchViewerPages& Model, int64 Index); // thunk 0x14491f380
	UFUNCTION(BlueprintCallable, Category="A2")
	static FString CowatchViewerPages_GetNextUrl(const FOvrCowatchViewerPages& Model); // thunk 0x14491f4f0
	UFUNCTION(BlueprintCallable, Category="A2")
	static int64 CowatchViewerPages_GetSize(const FOvrCowatchViewerPages& Model); // thunk 0x14491f600
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool CowatchViewerPages_HasNextPage(const FOvrCowatchViewerPages& Model); // thunk 0x14491f6d0

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
