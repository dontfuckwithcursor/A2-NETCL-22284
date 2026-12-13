// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Engine/LatentActionManager.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "OVRPlatformTypes.h"
#include "UOvrRequestsBlueprintLibrary.generated.h"

class UObject;

// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class OVRPLATFORM_API UOvrRequestsBlueprintLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	static void AbuseReport_ReportRequestHandled(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, EOvrReportRequestResponse Response, FString& ErrorMsg); // thunk 0x144924e50
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Achievements_AddCount(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& Name, int64 Count, FOvrAchievementUpdate& AchievementUpdate, FString& ErrorMsg); // thunk 0x144925060
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Achievements_AddFields(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& Name, const FString& Fields, FOvrAchievementUpdate& AchievementUpdate, FString& ErrorMsg); // thunk 0x144925360
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Achievements_GetAllDefinitions(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrAchievementDefinitionPages& AchievementDefinitionPages, FString& ErrorMsg); // thunk 0x1449256b0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Achievements_GetAllProgress(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrAchievementProgressPages& AchievementProgressPages, FString& ErrorMsg); // thunk 0x144925910
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Achievements_GetDefinitionsByName(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const TArray<FString>& Names, FOvrAchievementDefinitionPages& AchievementDefinitionPages, FString& ErrorMsg); // thunk 0x144925b70
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Achievements_GetProgressByName(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const TArray<FString>& Names, FOvrAchievementProgressPages& AchievementProgressPages, FString& ErrorMsg); // thunk 0x144925e60
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Achievements_Unlock(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& Name, FOvrAchievementUpdate& AchievementUpdate, FString& ErrorMsg); // thunk 0x144926150
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Application_CancelAppDownload(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrAppDownloadResult& AppDownloadResult, FString& ErrorMsg); // thunk 0x144926410
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Application_CheckAppDownloadProgress(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrAppDownloadProgressResult& AppDownloadProgressResult, FString& ErrorMsg); // thunk 0x144926620
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Application_GetVersion(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrApplicationVersion& ApplicationVersion, FString& ErrorMsg); // thunk 0x144926840
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Application_InstallAppUpdateAndRelaunch(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrApplicationOptions& DeeplinkOptions, FOvrAppDownloadResult& AppDownloadResult, FString& ErrorMsg); // thunk 0x144926a80
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Application_LaunchOtherApp(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& AppID, const FOvrApplicationOptions& DeeplinkOptions, FString& StringPayload, FString& ErrorMsg); // thunk 0x144926d70
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Application_StartAppDownload(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrAppDownloadResult& AppDownloadResult, FString& ErrorMsg); // thunk 0x1449270c0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void AssetFile_Delete(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& AssetFileID, FOvrAssetFileDeleteResult& AssetFileDeleteResult, FString& ErrorMsg); // thunk 0x1449272d0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void AssetFile_DeleteById(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& AssetFileID, FOvrAssetFileDeleteResult& AssetFileDeleteResult, FString& ErrorMsg); // thunk 0x144927540
	UFUNCTION(BlueprintCallable, Category="A2")
	static void AssetFile_DeleteByName(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& AssetFileName, FOvrAssetFileDeleteResult& AssetFileDeleteResult, FString& ErrorMsg); // thunk 0x1449277b0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void AssetFile_Download(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& AssetFileID, FOvrAssetFileDownloadResult& AssetFileDownloadResult, FString& ErrorMsg); // thunk 0x144927a70
	UFUNCTION(BlueprintCallable, Category="A2")
	static void AssetFile_DownloadById(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& AssetFileID, FOvrAssetFileDownloadResult& AssetFileDownloadResult, FString& ErrorMsg); // thunk 0x144927ce0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void AssetFile_DownloadByName(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& AssetFileName, FOvrAssetFileDownloadResult& AssetFileDownloadResult, FString& ErrorMsg); // thunk 0x144927f50
	UFUNCTION(BlueprintCallable, Category="A2")
	static void AssetFile_DownloadCancel(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& AssetFileID, FOvrAssetFileDownloadCancelResult& AssetFileDownloadCancelResult, FString& ErrorMsg); // thunk 0x144928210
	UFUNCTION(BlueprintCallable, Category="A2")
	static void AssetFile_DownloadCancelById(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& AssetFileID, FOvrAssetFileDownloadCancelResult& AssetFileDownloadCancelResult, FString& ErrorMsg); // thunk 0x144928480
	UFUNCTION(BlueprintCallable, Category="A2")
	static void AssetFile_DownloadCancelByName(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& AssetFileName, FOvrAssetFileDownloadCancelResult& AssetFileDownloadCancelResult, FString& ErrorMsg); // thunk 0x1449286f0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void AssetFile_GetList(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, TArray<FOvrAssetDetails>& AssetDetailsArray, FString& ErrorMsg); // thunk 0x1449289b0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void AssetFile_Status(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& AssetFileID, FOvrAssetDetails& AssetDetails, FString& ErrorMsg); // thunk 0x144928c60
	UFUNCTION(BlueprintCallable, Category="A2")
	static void AssetFile_StatusById(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& AssetFileID, FOvrAssetDetails& AssetDetails, FString& ErrorMsg); // thunk 0x144928f40
	UFUNCTION(BlueprintCallable, Category="A2")
	static void AssetFile_StatusByName(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& AssetFileName, FOvrAssetDetails& AssetDetails, FString& ErrorMsg); // thunk 0x144929220
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Avatar_LaunchAvatarEditor(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrAvatarEditorOptions& Options, FOvrAvatarEditorResult& AvatarEditorResult, FString& ErrorMsg); // thunk 0x144929560
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Challenges_Create(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& LeaderboardName, const FOvrChallengeOptions& ChallengeOptions, FOvrChallenge& Challenge, FString& ErrorMsg); // thunk 0x144929820
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Challenges_DeclineInvite(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& ChallengeID, FOvrChallenge& Challenge, FString& ErrorMsg); // thunk 0x144929cc0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Challenges_Delete(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& ChallengeID, FString& ErrorMsg); // thunk 0x144929f50
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Challenges_Get(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& ChallengeID, FOvrChallenge& Challenge, FString& ErrorMsg); // thunk 0x14492a150
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Challenges_GetEntries(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& ChallengeID, int32 Limit, EOvrLeaderboardFilterType Filter, EOvrLeaderboardStartAt StartAt, FOvrChallengeEntryPages& ChallengeEntryPages, FString& ErrorMsg); // thunk 0x14492a3e0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Challenges_GetEntriesAfterRank(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& ChallengeID, int32 Limit, int64 AfterRank, FOvrChallengeEntryPages& ChallengeEntryPages, FString& ErrorMsg); // thunk 0x14492a750
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Challenges_GetEntriesByIds(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& ChallengeID, int32 Limit, EOvrLeaderboardStartAt StartAt, const TArray<FOvrId>& UserIDs, FOvrChallengeEntryPages& ChallengeEntryPages, FString& ErrorMsg); // thunk 0x14492aa70
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Challenges_GetList(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrChallengeOptions& ChallengeOptions, int32 Limit, FOvrChallengePages& ChallengePages, FString& ErrorMsg); // thunk 0x14492ae30
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Challenges_Join(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& ChallengeID, FOvrChallenge& Challenge, FString& ErrorMsg); // thunk 0x14492b2b0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Challenges_Leave(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& ChallengeID, FOvrChallenge& Challenge, FString& ErrorMsg); // thunk 0x14492b540
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Challenges_UpdateInfo(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& ChallengeID, const FOvrChallengeOptions& ChallengeOptions, FOvrChallenge& Challenge, FString& ErrorMsg); // thunk 0x14492b7d0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Cowatching_GetPresenterData(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FString& StringPayload, FString& ErrorMsg); // thunk 0x14492bc30
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Cowatching_GetViewersData(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrCowatchViewerPages& CowatchViewerPages, FString& ErrorMsg); // thunk 0x14492be50
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Cowatching_IsInSession(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrCowatchingState& CowatchingState, FString& ErrorMsg); // thunk 0x14492c0b0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Cowatching_JoinSession(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FString& ErrorMsg); // thunk 0x14492c2c0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Cowatching_LaunchInviteDialog(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FString& ErrorMsg); // thunk 0x14492c480
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Cowatching_LeaveSession(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FString& ErrorMsg); // thunk 0x14492c640
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Cowatching_RequestToPresent(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FString& ErrorMsg); // thunk 0x14492c800
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Cowatching_ResignFromPresenting(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FString& ErrorMsg); // thunk 0x14492c9c0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Cowatching_SetPresenterData(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& VideoTitle, const FString& PresenterData, FString& ErrorMsg); // thunk 0x14492cb80
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Cowatching_SetViewerData(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& ViewerData, FString& ErrorMsg); // thunk 0x14492ce60
	UFUNCTION(BlueprintCallable, Category="A2")
	static void DeviceApplicationIntegrity_GetIntegrityToken(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& ChallengeNonce, FString& StringPayload, FString& ErrorMsg); // thunk 0x14492d0b0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Entitlement_GetIsViewerEntitled(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FString& ErrorMsg); // thunk 0x14492d370
	UFUNCTION(BlueprintCallable, Category="A2")
	static void GroupPresence_Clear(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FString& ErrorMsg); // thunk 0x144930ad0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void GroupPresence_GetInvitableUsers(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrInviteOptions& Options, FOvrUserPages& UserPages, FString& ErrorMsg); // thunk 0x144930c90
	UFUNCTION(BlueprintCallable, Category="A2")
	static void GroupPresence_GetSentInvites(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrApplicationInvitePages& ApplicationInvitePages, FString& ErrorMsg); // thunk 0x144930f70
	UFUNCTION(BlueprintCallable, Category="A2")
	static void GroupPresence_LaunchInvitePanel(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrInviteOptions& Options, FOvrInvitePanelResultInfo& InvitePanelResultInfo, FString& ErrorMsg); // thunk 0x1449311d0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void GroupPresence_LaunchMultiplayerErrorDialog(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrMultiplayerErrorOptions& Options, FString& ErrorMsg); // thunk 0x144931480
	UFUNCTION(BlueprintCallable, Category="A2")
	static void GroupPresence_LaunchRejoinDialog(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& LobbySessionId, const FString& MatchSessionId, const FString& DestinationApiName, FOvrRejoinDialogResult& RejoinDialogResult, FString& ErrorMsg); // thunk 0x144931690
	UFUNCTION(BlueprintCallable, Category="A2")
	static void GroupPresence_LaunchRosterPanel(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrRosterOptions& Options, FString& ErrorMsg); // thunk 0x144931a60
	UFUNCTION(BlueprintCallable, Category="A2")
	static void GroupPresence_SendInvites(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const TArray<FOvrId>& UserIDs, FOvrSendInvitesResult& SendInvitesResult, FString& ErrorMsg); // thunk 0x144931cb0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void GroupPresence_Set(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrGroupPresenceOptions& GroupPresenceOptions, FString& ErrorMsg); // thunk 0x144931f90
	UFUNCTION(BlueprintCallable, Category="A2")
	static void GroupPresence_SetDeeplinkMessageOverride(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& DeeplinkMessage, FString& ErrorMsg); // thunk 0x144932330
	UFUNCTION(BlueprintCallable, Category="A2")
	static void GroupPresence_SetDestination(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& ApiName, FString& ErrorMsg); // thunk 0x144932580
	UFUNCTION(BlueprintCallable, Category="A2")
	static void GroupPresence_SetIsJoinable(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, bool IsJoinable, FString& ErrorMsg); // thunk 0x1449327d0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void GroupPresence_SetLobbySession(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& Id, FString& ErrorMsg); // thunk 0x1449329d0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void GroupPresence_SetMatchSession(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& Id, FString& ErrorMsg); // thunk 0x144932c20
	UFUNCTION(BlueprintCallable, Category="A2")
	static void IAP_ConsumePurchase(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& Sku, FString& ErrorMsg); // thunk 0x144932e70
	UFUNCTION(BlueprintCallable, Category="A2")
	static void IAP_GetProductsBySKU(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const TArray<FString>& Skus, FOvrProductPages& ProductPages, FString& ErrorMsg); // thunk 0x1449330c0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void IAP_GetViewerPurchases(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrPurchasePages& PurchasePages, FString& ErrorMsg); // thunk 0x1449333b0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void IAP_GetViewerPurchasesDurableCache(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrPurchasePages& PurchasePages, FString& ErrorMsg); // thunk 0x144933610
	UFUNCTION(BlueprintCallable, Category="A2")
	static void IAP_LaunchCheckoutFlow(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& Sku, FOvrPurchase& Purchase, FString& ErrorMsg); // thunk 0x144933870
	UFUNCTION(BlueprintCallable, Category="A2")
	static void LanguagePack_GetCurrent(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrAssetDetails& AssetDetails, FString& ErrorMsg); // thunk 0x144933b60
	UFUNCTION(BlueprintCallable, Category="A2")
	static void LanguagePack_SetCurrent(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& Tag, FOvrAssetFileDownloadResult& AssetFileDownloadResult, FString& ErrorMsg); // thunk 0x144933df0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Leaderboard_Get(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& LeaderboardName, FOvrLeaderboardPages& LeaderboardPages, FString& ErrorMsg); // thunk 0x1449340b0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Leaderboard_GetEntries(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& LeaderboardName, int32 Limit, EOvrLeaderboardFilterType Filter, EOvrLeaderboardStartAt StartAt, FOvrLeaderboardEntryPages& LeaderboardEntryPages, FString& ErrorMsg); // thunk 0x144934390
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Leaderboard_GetEntriesAfterRank(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& LeaderboardName, int32 Limit, int64 AfterRank, FOvrLeaderboardEntryPages& LeaderboardEntryPages, FString& ErrorMsg); // thunk 0x144934750
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Leaderboard_GetEntriesByIds(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& LeaderboardName, int32 Limit, EOvrLeaderboardStartAt StartAt, const TArray<FOvrId>& UserIDs, FOvrLeaderboardEntryPages& LeaderboardEntryPages, FString& ErrorMsg); // thunk 0x144934ac0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Leaderboard_WriteEntry(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& LeaderboardName, int64 Score, const TArray<uint8>& ExtraData, bool ForceUpdate, FOvrLeaderboardUpdateStatus& LeaderboardUpdateStatus, FString& ErrorMsg); // thunk 0x144934ed0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Leaderboard_WriteEntryWithSupplementaryMetric(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& LeaderboardName, int64 Score, int64 SupplementaryMetric, const TArray<uint8>& ExtraData, bool ForceUpdate, FOvrLeaderboardUpdateStatus& LeaderboardUpdateStatus, FString& ErrorMsg); // thunk 0x1449352b0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Media_ShareToFacebook(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& PostTextSuggestion, const FString& FilePath, EOvrMediaContentType ContentType, FOvrShareMediaResult& ShareMediaResult, FString& ErrorMsg); // thunk 0x1449356f0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Notification_MarkAsRead(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& NotificationID, FString& ErrorMsg); // thunk 0x144935a70
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Party_GetCurrent(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrParty& Party, FString& ErrorMsg); // thunk 0x144935c70
	UFUNCTION(BlueprintCallable, Category="A2")
	static void RichPresence_Clear(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FString& ErrorMsg); // thunk 0x144935f30
	UFUNCTION(BlueprintCallable, Category="A2")
	static void RichPresence_GetDestinations(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrDestinationPages& DestinationPages, FString& ErrorMsg); // thunk 0x1449360f0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void RichPresence_Set(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrRichPresenceOptions& RichPresenceOptions, FString& ErrorMsg); // thunk 0x144936350
	UFUNCTION(BlueprintCallable, Category="A2")
	static void User_Get(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& UserID, FOvrUser& User, FString& ErrorMsg); // thunk 0x144936a40
	UFUNCTION(BlueprintCallable, Category="A2")
	static void User_GetAccessToken(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FString& StringPayload, FString& ErrorMsg); // thunk 0x144936d30
	UFUNCTION(BlueprintCallable, Category="A2")
	static void User_GetBlockedUsers(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrBlockedUserPages& BlockedUserPages, FString& ErrorMsg); // thunk 0x144936f50
	UFUNCTION(BlueprintCallable, Category="A2")
	static void User_GetLoggedInUser(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrUser& User, FString& ErrorMsg); // thunk 0x1449371b0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void User_GetLoggedInUserFriends(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrUserPages& UserPages, FString& ErrorMsg); // thunk 0x144937460
	UFUNCTION(BlueprintCallable, Category="A2")
	static void User_GetOrgScopedID(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& UserID, FOvrOrgScopedID& OrgScopedID, FString& ErrorMsg); // thunk 0x1449376c0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void User_GetSdkAccounts(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, TArray<FOvrSdkAccount>& SdkAccountArray, FString& ErrorMsg); // thunk 0x144937920
	UFUNCTION(BlueprintCallable, Category="A2")
	static void User_GetUserProof(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrUserProof& UserProof, FString& ErrorMsg); // thunk 0x144937b40
	UFUNCTION(BlueprintCallable, Category="A2")
	static void User_LaunchBlockFlow(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& UserID, FOvrLaunchBlockFlowResult& LaunchBlockFlowResult, FString& ErrorMsg); // thunk 0x144937d60
	UFUNCTION(BlueprintCallable, Category="A2")
	static void User_LaunchFriendRequestFlow(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& UserID, FOvrLaunchFriendRequestFlowResult& LaunchFriendRequestFlowResult, FString& ErrorMsg); // thunk 0x144937fc0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void User_LaunchUnblockFlow(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& UserID, FOvrLaunchUnblockFlowResult& LaunchUnblockFlowResult, FString& ErrorMsg); // thunk 0x144938220
	UFUNCTION(BlueprintCallable, Category="A2")
	static void UserAgeCategory_Get(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrUserAccountAgeCategory& UserAccountAgeCategory, FString& ErrorMsg); // thunk 0x144936620
	UFUNCTION(BlueprintCallable, Category="A2")
	static void UserAgeCategory_Report(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, EOvrAppAgeCategory AgeCategory, FString& ErrorMsg); // thunk 0x144936830
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Voip_GetMicrophoneAvailability(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrMicrophoneAvailabilityState& MicrophoneAvailabilityState, FString& ErrorMsg); // thunk 0x144938480
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Voip_SetSystemVoipSuppressed(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, bool Suppressed, FOvrSystemVoipState& SystemVoipState, FString& ErrorMsg); // thunk 0x144938690

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
