// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UA2StoreSubsystem.generated.h"

class UWorld;

// shipping size 0x1D8
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2StoreSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FA2IAPRefreshCompleteForBlueprintDelegate, bool, WasSuccess, bool, ManualInventoryRefreshRequired, const FString&, Error);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FA2ClientPurchaseCompleteForBlueprintDelegate, bool, WasSuccess, bool, ManualInventoryRefreshRequired, const FString&, Error);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FA2PlayerInventoryLoadCompleteForBlueprintDelegate, bool, WasSuccess, const FString&, Error);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FA2StoreLoadCompleteForBlueprintDelegate, bool, WasSuccess, const FString&, Error);
	UPROPERTY(BlueprintAssignable)
	FA2StoreLoadCompleteForBlueprintDelegate A2StoreLoadCompleteForBlueprint; // 0x0030
	UPROPERTY(BlueprintAssignable)
	FA2PlayerInventoryLoadCompleteForBlueprintDelegate A2PlayerInventoryLoadCompleteForBlueprint; // 0x0058
	UPROPERTY(BlueprintAssignable)
	FA2ClientPurchaseCompleteForBlueprintDelegate A2ClientPurchaseCompleteForBlueprint; // 0x0080
	UPROPERTY(BlueprintAssignable)
	FA2IAPRefreshCompleteForBlueprintDelegate A2IAPRefreshCompleteForBlueprint; // 0x00A8

	UFUNCTION(BlueprintPure, Category="A2")
	int32 GetOfferByDisplayName(const FString& DisplayName, TArray<FA2OnlineStoreMothershipOffer>& OutOffers) const; // thunk 0x14534cdd0
	UFUNCTION(BlueprintPure, Category="A2")
	int32 GetOfferDisplayNames(TArray<FString>& OutOfferDisplayNames) const; // thunk 0x14534cf70
	UFUNCTION(BlueprintCallable, Category="A2")
	static UA2StoreSubsystem* GetSubsystem(const UWorld* Context); // thunk 0x14534d0b0
	UFUNCTION(BlueprintCallable, Category="A2")
	void RefreshIAP(); // thunk 0x14534da70
	UFUNCTION(BlueprintCallable, Category="A2")
	void StartClientPurchase(const FString& OfferDisplayName, const FString& OfferId); // thunk 0x14534e040
	UFUNCTION(BlueprintCallable, Category="A2")
	void StartLoadingPlayerInventory(); // thunk 0x14534e140
	UFUNCTION(BlueprintCallable, Category="A2")
	void StartLoadingStore(); // thunk 0x14534e160

	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // slot 88, 0x1454c5670
};
