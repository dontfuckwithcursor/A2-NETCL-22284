// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "OVRPlatformTypes.h"
#include "UObject/NoExportTypes.h"
#include "UOvrPurchasePagesMethods.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class OVRPLATFORM_API UOvrPurchasePagesMethods : public UObject
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	static FOvrPurchase PurchasePages_GetElement(const FOvrPurchasePages& Model, int64 Index); // thunk 0x144921110
	UFUNCTION(BlueprintCallable, Category="A2")
	static FString PurchasePages_GetNextUrl(const FOvrPurchasePages& Model); // thunk 0x144921360
	UFUNCTION(BlueprintCallable, Category="A2")
	static int64 PurchasePages_GetSize(const FOvrPurchasePages& Model); // thunk 0x144921470
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool PurchasePages_HasNextPage(const FOvrPurchasePages& Model); // thunk 0x144921540

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
