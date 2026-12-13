// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/Overlay.h"
#include "UDashboardPermissionGatedOverlay.generated.h"


// shipping size 0x1A8
UCLASS(Blueprintable, BlueprintType)
class A2_API UDashboardPermissionGatedOverlay : public UOverlay
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EStationDashboardPermission RequiredPermission; // 0x01A0

	UFUNCTION(BlueprintCallable, Category="A2")
	void CheckPermission(); // thunk 0x145363f60
};
