// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AxOnlineTypes.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UAxAuthSubsystem.generated.h"


// shipping size 0x158
UCLASS(Blueprintable, BlueprintType)
class AXONLINE_API UAxAuthSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDisplayNameChangedForBlueprintDelegate, const FString&, NewName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPlatformLoginFlowCompleteForBlueprintDelegate, bool, WasSuccess, const FString&, Error);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FMothershipLoginFlowCompleteForBlueprintDelegate, bool, WasSuccess, const FString&, Error);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FEOSLoginFlowCompleteForBlueprintDelegate, bool, WasSuccess, const FString&, Error);
	UPROPERTY(BlueprintAssignable)
	FEOSLoginFlowCompleteForBlueprintDelegate A2EOSLoginFlowCompleteForBlueprint; // 0x0030
	UPROPERTY(BlueprintAssignable)
	FMothershipLoginFlowCompleteForBlueprintDelegate A2MothershipLoginFlowCompleteForBlueprint; // 0x0058
	UPROPERTY(BlueprintAssignable)
	FPlatformLoginFlowCompleteForBlueprintDelegate A2PlatformLoginFlowCompleteForBlueprint; // 0x0080
	UPROPERTY(BlueprintAssignable)
	FDisplayNameChangedForBlueprintDelegate A2DisplayNameChangedForBlueprint; // 0x00C0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString MothershipId; // 0x00D0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString MothershipToken; // 0x00E0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString PlatformAccountId; // 0x00F0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString DisplayName; // 0x0100
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString DashboardOculusNonce; // 0x0110
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString EOSAccountId; // 0x0120
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<FString> PlayerTags; // 0x0130

	UFUNCTION(BlueprintCallable, Category="A2")
	void A2ChangeDisplayName(const FString& NewDisplayName); // thunk 0x145219260
	UFUNCTION(BlueprintCallable, Category="A2")
	FString A2GetDisplayName(); // thunk 0x145219300
	UFUNCTION(BlueprintCallable, Category="A2")
	FString A2GetEOSAccountId(); // thunk 0x1452193d0
	UFUNCTION(BlueprintCallable, Category="A2")
	FString A2GetPlatformAccountId(); // thunk 0x1452194a0
	UFUNCTION(BlueprintCallable, Category="A2")
	bool A2IsEOSLoggedIn(); // thunk 0x145219570
	UFUNCTION(BlueprintCallable, Category="A2")
	bool A2IsMothershipLoggedIn(); // thunk 0x145219590
	UFUNCTION(BlueprintCallable, Category="A2")
	void Login(); // thunk 0x1452195b0
};
