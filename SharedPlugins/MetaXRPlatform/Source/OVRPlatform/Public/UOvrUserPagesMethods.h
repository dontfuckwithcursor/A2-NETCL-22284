// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "OVRPlatformTypes.h"
#include "UObject/NoExportTypes.h"
#include "UOvrUserPagesMethods.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class OVRPLATFORM_API UOvrUserPagesMethods : public UObject
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	static FOvrUser UserPages_GetElement(const FOvrUserPages& Model, int64 Index); // thunk 0x144921ac0
	UFUNCTION(BlueprintCallable, Category="A2")
	static FString UserPages_GetNextUrl(const FOvrUserPages& Model); // thunk 0x144921ca0
	UFUNCTION(BlueprintCallable, Category="A2")
	static int64 UserPages_GetSize(const FOvrUserPages& Model); // thunk 0x144921db0
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool UserPages_HasNextPage(const FOvrUserPages& Model); // thunk 0x144921e80

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
