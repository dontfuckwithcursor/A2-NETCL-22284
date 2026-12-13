// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Engine/LatentActionManager.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "OVRPlatformTypes.h"
#include "UOvrPageRequestsBlueprintLibrary.generated.h"

class UObject;

// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class OVRPLATFORM_API UOvrPageRequestsBlueprintLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	static void FetchAchievementDefinitionPage(UObject* WorldContextObject, const EOvrForwardArrayIteratorInputPins& InExecs, EOvrPageRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrAchievementDefinitionPages& AchievementDefinitionPages, TArray<FOvrAchievementDefinition>& AchievementDefinitionArray, bool& bHasNextPage, FString& ErrorMsg); // thunk 0x14492d530
	UFUNCTION(BlueprintCallable, Category="A2")
	static void FetchAchievementProgressPage(UObject* WorldContextObject, const EOvrForwardArrayIteratorInputPins& InExecs, EOvrPageRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrAchievementProgressPages& AchievementProgressPages, TArray<FOvrAchievementProgress>& AchievementProgressArray, bool& bHasNextPage, FString& ErrorMsg); // thunk 0x14492d8c0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void FetchApplicationInvitePage(UObject* WorldContextObject, const EOvrForwardArrayIteratorInputPins& InExecs, EOvrPageRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrApplicationInvitePages& ApplicationInvitePages, TArray<FOvrApplicationInvite>& ApplicationInviteArray, bool& bHasNextPage, FString& ErrorMsg); // thunk 0x14492dc60
	UFUNCTION(BlueprintCallable, Category="A2")
	static void FetchBlockedUserPage(UObject* WorldContextObject, const EOvrForwardArrayIteratorInputPins& InExecs, EOvrPageRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrBlockedUserPages& BlockedUserPages, TArray<FOvrBlockedUser>& BlockedUserArray, bool& bHasNextPage, FString& ErrorMsg); // thunk 0x14492e050
	UFUNCTION(BlueprintCallable, Category="A2")
	static void FetchChallengeEntryPage(UObject* WorldContextObject, const EOvrBidirectionalArrayIteratorInputPins& InExecs, EOvrPageRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrChallengeEntryPages& ChallengeEntryPages, TArray<FOvrChallengeEntry>& ChallengeEntryArray, bool& bHasNextPage, bool& bHasPreviousPage, FString& ErrorMsg); // thunk 0x14492e3c0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void FetchChallengePage(UObject* WorldContextObject, const EOvrBidirectionalArrayIteratorInputPins& InExecs, EOvrPageRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrChallengePages& ChallengePages, TArray<FOvrChallenge>& ChallengeArray, bool& bHasNextPage, bool& bHasPreviousPage, FString& ErrorMsg); // thunk 0x14492e7c0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void FetchCowatchViewerPage(UObject* WorldContextObject, const EOvrForwardArrayIteratorInputPins& InExecs, EOvrPageRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrCowatchViewerPages& CowatchViewerPages, TArray<FOvrCowatchViewer>& CowatchViewerArray, bool& bHasNextPage, FString& ErrorMsg); // thunk 0x14492ec70
	UFUNCTION(BlueprintCallable, Category="A2")
	static void FetchDestinationPage(UObject* WorldContextObject, const EOvrForwardArrayIteratorInputPins& InExecs, EOvrPageRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrDestinationPages& DestinationPages, TArray<FOvrDestination>& DestinationArray, bool& bHasNextPage, FString& ErrorMsg); // thunk 0x14492f000
	UFUNCTION(BlueprintCallable, Category="A2")
	static void FetchLeaderboardEntryPage(UObject* WorldContextObject, const EOvrBidirectionalArrayIteratorInputPins& InExecs, EOvrPageRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrLeaderboardEntryPages& LeaderboardEntryPages, TArray<FOvrLeaderboardEntry>& LeaderboardEntryArray, bool& bHasNextPage, bool& bHasPreviousPage, FString& ErrorMsg); // thunk 0x14492f3c0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void FetchLeaderboardPage(UObject* WorldContextObject, const EOvrForwardArrayIteratorInputPins& InExecs, EOvrPageRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrLeaderboardPages& LeaderboardPages, TArray<FOvrLeaderboard>& LeaderboardArray, bool& bHasNextPage, FString& ErrorMsg); // thunk 0x14492f7c0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void FetchProductPage(UObject* WorldContextObject, const EOvrForwardArrayIteratorInputPins& InExecs, EOvrPageRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrProductPages& ProductPages, TArray<FOvrProduct>& ProductArray, bool& bHasNextPage, FString& ErrorMsg); // thunk 0x14492fb90
	UFUNCTION(BlueprintCallable, Category="A2")
	static void FetchPurchasePage(UObject* WorldContextObject, const EOvrForwardArrayIteratorInputPins& InExecs, EOvrPageRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrPurchasePages& PurchasePages, TArray<FOvrPurchase>& PurchaseArray, bool& bHasNextPage, FString& ErrorMsg); // thunk 0x14492ff50
	UFUNCTION(BlueprintCallable, Category="A2")
	static void FetchUserCapabilityPage(UObject* WorldContextObject, const EOvrForwardArrayIteratorInputPins& InExecs, EOvrPageRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrUserCapabilityPages& UserCapabilityPages, TArray<FOvrUserCapability>& UserCapabilityArray, bool& bHasNextPage, FString& ErrorMsg); // thunk 0x144930310
	UFUNCTION(BlueprintCallable, Category="A2")
	static void FetchUserPage(UObject* WorldContextObject, const EOvrForwardArrayIteratorInputPins& InExecs, EOvrPageRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrUserPages& UserPages, TArray<FOvrUser>& UserArray, bool& bHasNextPage, FString& ErrorMsg); // thunk 0x1449306c0

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
