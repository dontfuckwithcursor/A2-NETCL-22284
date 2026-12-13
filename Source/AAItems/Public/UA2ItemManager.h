// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAItemsTypes.h"
#include "GameplayTagContainer.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "UA2ItemManager.generated.h"

class UObject;
class UTexture2D;
class UDataTable;

// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class AAITEMS_API UA2ItemManager : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:

	UFUNCTION(BlueprintCallable, Category="A2")
	static int32 GetAllCatalogItemsOfType(const UObject* Context, EA2ItemType InItemType, TArray<FName>& OutCatalogItemIds); // thunk 0x1446aef10
	UFUNCTION(BlueprintCallable, Category="A2")
	static int32 GetAllCatalogItemsOfTypeThatMatchGameplayTag(const UObject* Context, EA2ItemType InItemType, const FGameplayTag& InGameplayTag, TArray<FName>& OutCatalogItemIds); // thunk 0x1446af040
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool GetCatalogItemDisplayNameByCatalogItemId(const UObject* Context, FName InItemId, FString& OutItemDisplayName); // thunk 0x1446af1b0
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool GetCatalogItemDisplayNameByCatalogItemIdString(const UObject* Context, const FString& InItemIdString, FString& OutItemDisplayName); // thunk 0x1446af2e0
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool GetCatalogItemIconsByCatalogItemId(const UObject* Context, FName InItemId, TSoftObjectPtr<UTexture2D>& OutIcon, TSoftObjectPtr<UTexture2D>& OutSmallIcon); // thunk 0x1446af430
	UFUNCTION(BlueprintCallable, Category="A2")
	static int32 GetItemSupportedSlotsByItemId(const UObject* Context, FName InItemId, TArray<EA2ItemSlot>& OutSupportedSlots); // thunk 0x1446af5f0

	// ---- non-reflected metadata helpers (callers AVRPawn inventory / cosmetics queries) ----
	/** shipping 0x145424ca0[22284]: Context->GetWorld() -> item catalog -> FindRow<FA2CatalogItemMetadata>(ItemId, "", false) -> GetRow<FA2ItemMetadataBase>(""). */
	static const FA2ItemMetadataBase* FindItemMetadata(const UObject* Context, FName ItemId);
	/** shipping 0x145424c30[22284]: FindItemMetadata(State.InitContext, State.ItemId); null without an InitContext. */
	static const FA2ItemMetadataBase* FindItemMetadataForState(const FA2ItemState& State);
	/** shipping 0x14542ce30[22284]: fills State from ItemId's catalog metadata (Count 1, not equipped, type, flags, supported slots,
	 *  InitContext = Context). False (State untouched) when the item has no metadata. */
	static bool InitItemState(FA2ItemState& State, UObject* Context, FName ItemId);


private:
	static UDataTable* GetItemCatalogTable(const UObject* Context); // shipping 0x1453ea8e0[22284] (takes the world)
	static int32 GetSupportedSlotsForItem(const FA2ItemMetadataBase& Item, TArray<EA2ItemSlot>& OutSupportedSlots); // shipping 0x145424d90[22284]
};
