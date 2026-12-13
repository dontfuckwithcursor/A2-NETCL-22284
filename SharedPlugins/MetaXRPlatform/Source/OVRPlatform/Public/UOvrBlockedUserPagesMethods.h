// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "OVRPlatformTypes.h"
#include "UObject/NoExportTypes.h"
#include "UOvrBlockedUserPagesMethods.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class OVRPLATFORM_API UOvrBlockedUserPagesMethods : public UObject
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	static FOvrBlockedUser BlockedUserPages_GetElement(const FOvrBlockedUserPages& Model, int64 Index); // thunk 0x14491e0b0
	UFUNCTION(BlueprintCallable, Category="A2")
	static FString BlockedUserPages_GetNextUrl(const FOvrBlockedUserPages& Model); // thunk 0x14491e1d0
	UFUNCTION(BlueprintCallable, Category="A2")
	static int64 BlockedUserPages_GetSize(const FOvrBlockedUserPages& Model); // thunk 0x14491e2e0
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool BlockedUserPages_HasNextPage(const FOvrBlockedUserPages& Model); // thunk 0x14491e3b0

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
