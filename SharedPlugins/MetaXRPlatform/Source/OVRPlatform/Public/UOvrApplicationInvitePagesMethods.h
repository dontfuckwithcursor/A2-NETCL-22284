// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "OVRPlatformTypes.h"
#include "UObject/NoExportTypes.h"
#include "UOvrApplicationInvitePagesMethods.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class OVRPLATFORM_API UOvrApplicationInvitePagesMethods : public UObject
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	static FOvrApplicationInvite ApplicationInvitePages_GetElement(const FOvrApplicationInvitePages& Model, int64 Index); // thunk 0x14491da40
	UFUNCTION(BlueprintCallable, Category="A2")
	static FString ApplicationInvitePages_GetNextUrl(const FOvrApplicationInvitePages& Model); // thunk 0x14491dc80
	UFUNCTION(BlueprintCallable, Category="A2")
	static int64 ApplicationInvitePages_GetSize(const FOvrApplicationInvitePages& Model); // thunk 0x14491dd90
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool ApplicationInvitePages_HasNextPage(const FOvrApplicationInvitePages& Model); // thunk 0x14491de60

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
