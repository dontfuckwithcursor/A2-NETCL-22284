// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145302100); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145405e10); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145495790): cited-game function CHANGED since CL 22284 (0x145405eb0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454c5670): owned function CHANGED since CL 22284 (0x14542f800); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454d7360): cited-game function CHANGED since CL 22284 (0x145442360); re-reconstruct from the 31419 binary
// NOTE: PURCHASE / IAP CODE. Reconstructed only as far as it can be done faithfully. Nothing here reports success without the
// NOTE:   real online call; every online flow is a precise NOTE that does nothing (no delegate broadcast, no fake inventory).
// NOTE: Done: GetSubsystem (impl 0x1454c0a60). Initialize documents the five console commands (not registered, see there).
// NOTE: Blocker for the rest: the flows go through IOnlineSubsystem::Get("MOTHERSHIP") (custom OSS plugin, not in this project)
// NOTE:   and the OnlineSubsystem module (not in A2's deps; needs Theo + extra_module_deps.json). The shipping code then casts the
// NOTE:   purchase interface to the Mothership-specific purchase class, so the plugin headers are required.
// NOTE: Shared flow of StartLoadingStore (0x1454d8410) / StartLoadingPlayerInventory (0x1454d7e90) / RefreshIAP (0x1454cec20) /
// NOTE:   StartClientPurchase (0x1454d7360):
// NOTE:   OSS = IOnlineSubsystem::Get("MOTHERSHIP")            fail -> Warning "Could not get Mothership subsystem--is there something off with initialization?"
// NOTE:   Store = OSS->GetStoreV2Interface() (vt+0x90)          fail -> "Could not get Mothership store subsystem--..."
// NOTE:   Purchase = OSS->GetPurchaseInterface() (vt+0x98)     fail -> "Could not get Mothership purchase subsystem--..."; failed cast -> "Could not cast to Mothership purchase subsystem--..."
// NOTE:   Identity = OSS->GetIdentityInterface() (vt+0x80)     fail -> "Could not get Mothership identity subsystem--..." / "Could not get Mothership Identity subsystem --..."
// NOTE:   UserId = Identity->GetUniquePlayerId(0)              fail -> "Could not get User at index 0, have you logged in?"
// NOTE:   Failures broadcast (false, ..., "Mothership Lifecycle Error" / "Mothership Lifecycle Error!") through the native delegate
// NOTE:   (0x14520f0c0) and the BlueprintAssignable one (0x14534be50); inventory load writes both at +0x68 / +0x58.
// NOTE:   StartLoadingStore failure path: Log "Tried to get the store but we weren't logged in or something else broke bad" (line 159).
// NOTE:   StartClientPurchase: offer looked up by display name (fail: "Could not find specified OfferDisplayName, purchase did not
// NOTE:   continue", error "Bad Parameters"), then by OfferId ("Could not find specified Offer, purchase did not continue"); external
// NOTE:   offers are routed by ecosystem "RIFT"/"QUEST" (else "Tried to purchase an external offer for an ecosystem we don't currently
// NOTE:   support %s"); then Purchase->Checkout via the Mothership purchase class.
// NOTE: GetOfferByDisplayName (0x1454bde80, 0x1102 bytes) / GetOfferDisplayNames (0x1454bef60) read the cached offer map filled by
// NOTE:   the store query callback (non-reflected TMaps at +0xF0 / +0x140 per ctor 0x145302100[22284]); left with the rest (Mothership).
// NOTE: All log lines are A2\Source\A2\Private\Online\A2StoreSubsystem.cpp; category resolved only by address (0x149d7c150).
#include "UA2StoreSubsystem.h"
#include "UA2GameInstance.h"
#include "Engine/World.h"
#include "HAL/IConsoleManager.h"

void UA2StoreSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	// NOTE (0x1454c5670, needs the MOTHERSHIP OSS): shipping binds each command to a member handler (FConsoleCommandDelegate / WithArgs) and also wires
	// the Mothership store/purchase delegates (0x145405e10[22284] / 0x145495790 / 0x1413a2200). The handlers are not reconstructed, so the
	// commands are not registered here to avoid exposing no-op commands:
	//   a2.FetchStore        "Fetch the in game store for this client user"
	//   a2.DisplayStore      "Log the store"
	//   a2.RefreshIAP        "Test Refresh IAP api"
	//   a2.GetUserInventory  "Get the user's Mothership inventory"
	//   a2.PurchaseOffer     "Purchase offer (offer display name, Offer ID)"
}

// native thunk 0x14534cdd0, impl 0x1454bde80
int32 UA2StoreSubsystem::GetOfferByDisplayName(const FString& DisplayName, TArray<FA2OnlineStoreMothershipOffer>& OutOffers) const
{
	// NOTE (0x1454bde80, needs the MOTHERSHIP OSS): shipping fills OutOffers from the cached Mothership offers matching DisplayName and
	// returns the count. The cache is only filled by the Mothership store query callback (offer type from the Mothership plugin, not
	// available), so it is always empty here and the result is 0.
	return 0;
}

// native thunk 0x14534cf70, impl 0x1454bef60
int32 UA2StoreSubsystem::GetOfferDisplayNames(TArray<FString>& OutOfferDisplayNames) const
{
	// NOTE (0x1454bef60, needs the MOTHERSHIP OSS): appends each cached offer's display name and returns the count; the cache is
	// never filled without the Mothership plugin (see GetOfferByDisplayName), so nothing is appended.
	return 0;
}

// native thunk 0x14534d0b0, impl 0x1454c0a60
UA2StoreSubsystem* UA2StoreSubsystem::GetSubsystem(const UWorld* Context)
{
	if (Context == nullptr)
	{
		return nullptr;
	}
	UA2GameInstance* GameInstance = Cast<UA2GameInstance>(Context->GetGameInstance());
	return GameInstance != nullptr ? GameInstance->GetSubsystem<UA2StoreSubsystem>() : nullptr;
}

// native thunk 0x14534da70, impl 0x1454cec20
void UA2StoreSubsystem::RefreshIAP()
{
	// NOTE (0x1454cec20): Mothership purchase refresh (see the file NOTE). Not implementable: requires the MOTHERSHIP online subsystem plugin, which is not part of
	// the project (no headers, no module); nothing is faked.
}

// native thunk 0x14534e040, impl 0x1454d7360
void UA2StoreSubsystem::StartClientPurchase(const FString& OfferDisplayName, const FString& OfferId)
{
	// NOTE (0x1454d7360): offer lookup + Mothership checkout (see the file NOTE). Not implementable: requires the MOTHERSHIP online subsystem plugin, which is not part of
	// the project (no headers, no module); nothing is faked.
}

// native thunk 0x14534e140, impl 0x1454d7e90
void UA2StoreSubsystem::StartLoadingPlayerInventory()
{
	// NOTE (0x1454d7e90): Mothership receipts/inventory query (see the file NOTE). Not implementable: requires the MOTHERSHIP online subsystem plugin, which is not part of
	// the project (no headers, no module); nothing is faked.
}

// native thunk 0x14534e160, impl 0x1454d8410
void UA2StoreSubsystem::StartLoadingStore()
{
	// NOTE (0x1454d8410): Mothership store offers query (see the file NOTE). Not implementable: requires the MOTHERSHIP online subsystem plugin, which is not part of
	// the project (no headers, no module); nothing is faked.
}
