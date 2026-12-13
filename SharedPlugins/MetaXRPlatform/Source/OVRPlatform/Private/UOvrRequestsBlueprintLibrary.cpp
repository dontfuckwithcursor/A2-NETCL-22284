#include "UOvrRequestsBlueprintLibrary.h"

// native thunk 0x144924e50
void UOvrRequestsBlueprintLibrary::AbuseReport_ReportRequestHandled(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, EOvrReportRequestResponse Response, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144925060
void UOvrRequestsBlueprintLibrary::Achievements_AddCount(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& Name, int64 Count, FOvrAchievementUpdate& AchievementUpdate, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144925360
void UOvrRequestsBlueprintLibrary::Achievements_AddFields(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& Name, const FString& Fields, FOvrAchievementUpdate& AchievementUpdate, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1449256b0
void UOvrRequestsBlueprintLibrary::Achievements_GetAllDefinitions(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrAchievementDefinitionPages& AchievementDefinitionPages, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144925910
void UOvrRequestsBlueprintLibrary::Achievements_GetAllProgress(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrAchievementProgressPages& AchievementProgressPages, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144925b70
void UOvrRequestsBlueprintLibrary::Achievements_GetDefinitionsByName(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const TArray<FString>& Names, FOvrAchievementDefinitionPages& AchievementDefinitionPages, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144925e60
void UOvrRequestsBlueprintLibrary::Achievements_GetProgressByName(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const TArray<FString>& Names, FOvrAchievementProgressPages& AchievementProgressPages, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144926150
void UOvrRequestsBlueprintLibrary::Achievements_Unlock(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& Name, FOvrAchievementUpdate& AchievementUpdate, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144926410
void UOvrRequestsBlueprintLibrary::Application_CancelAppDownload(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrAppDownloadResult& AppDownloadResult, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144926620
void UOvrRequestsBlueprintLibrary::Application_CheckAppDownloadProgress(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrAppDownloadProgressResult& AppDownloadProgressResult, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144926840
void UOvrRequestsBlueprintLibrary::Application_GetVersion(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrApplicationVersion& ApplicationVersion, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144926a80
void UOvrRequestsBlueprintLibrary::Application_InstallAppUpdateAndRelaunch(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrApplicationOptions& DeeplinkOptions, FOvrAppDownloadResult& AppDownloadResult, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144926d70
void UOvrRequestsBlueprintLibrary::Application_LaunchOtherApp(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& AppID, const FOvrApplicationOptions& DeeplinkOptions, FString& StringPayload, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1449270c0
void UOvrRequestsBlueprintLibrary::Application_StartAppDownload(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrAppDownloadResult& AppDownloadResult, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1449272d0
void UOvrRequestsBlueprintLibrary::AssetFile_Delete(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& AssetFileID, FOvrAssetFileDeleteResult& AssetFileDeleteResult, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144927540
void UOvrRequestsBlueprintLibrary::AssetFile_DeleteById(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& AssetFileID, FOvrAssetFileDeleteResult& AssetFileDeleteResult, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1449277b0
void UOvrRequestsBlueprintLibrary::AssetFile_DeleteByName(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& AssetFileName, FOvrAssetFileDeleteResult& AssetFileDeleteResult, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144927a70
void UOvrRequestsBlueprintLibrary::AssetFile_Download(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& AssetFileID, FOvrAssetFileDownloadResult& AssetFileDownloadResult, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144927ce0
void UOvrRequestsBlueprintLibrary::AssetFile_DownloadById(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& AssetFileID, FOvrAssetFileDownloadResult& AssetFileDownloadResult, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144927f50
void UOvrRequestsBlueprintLibrary::AssetFile_DownloadByName(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& AssetFileName, FOvrAssetFileDownloadResult& AssetFileDownloadResult, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144928210
void UOvrRequestsBlueprintLibrary::AssetFile_DownloadCancel(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& AssetFileID, FOvrAssetFileDownloadCancelResult& AssetFileDownloadCancelResult, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144928480
void UOvrRequestsBlueprintLibrary::AssetFile_DownloadCancelById(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& AssetFileID, FOvrAssetFileDownloadCancelResult& AssetFileDownloadCancelResult, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1449286f0
void UOvrRequestsBlueprintLibrary::AssetFile_DownloadCancelByName(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& AssetFileName, FOvrAssetFileDownloadCancelResult& AssetFileDownloadCancelResult, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1449289b0
void UOvrRequestsBlueprintLibrary::AssetFile_GetList(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, TArray<FOvrAssetDetails>& AssetDetailsArray, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144928c60
void UOvrRequestsBlueprintLibrary::AssetFile_Status(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& AssetFileID, FOvrAssetDetails& AssetDetails, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144928f40
void UOvrRequestsBlueprintLibrary::AssetFile_StatusById(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& AssetFileID, FOvrAssetDetails& AssetDetails, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144929220
void UOvrRequestsBlueprintLibrary::AssetFile_StatusByName(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& AssetFileName, FOvrAssetDetails& AssetDetails, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144929560
void UOvrRequestsBlueprintLibrary::Avatar_LaunchAvatarEditor(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrAvatarEditorOptions& Options, FOvrAvatarEditorResult& AvatarEditorResult, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144929820
void UOvrRequestsBlueprintLibrary::Challenges_Create(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& LeaderboardName, const FOvrChallengeOptions& ChallengeOptions, FOvrChallenge& Challenge, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144929cc0
void UOvrRequestsBlueprintLibrary::Challenges_DeclineInvite(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& ChallengeID, FOvrChallenge& Challenge, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144929f50
void UOvrRequestsBlueprintLibrary::Challenges_Delete(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& ChallengeID, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14492a150
void UOvrRequestsBlueprintLibrary::Challenges_Get(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& ChallengeID, FOvrChallenge& Challenge, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14492a3e0
void UOvrRequestsBlueprintLibrary::Challenges_GetEntries(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& ChallengeID, int32 Limit, EOvrLeaderboardFilterType Filter, EOvrLeaderboardStartAt StartAt, FOvrChallengeEntryPages& ChallengeEntryPages, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14492a750
void UOvrRequestsBlueprintLibrary::Challenges_GetEntriesAfterRank(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& ChallengeID, int32 Limit, int64 AfterRank, FOvrChallengeEntryPages& ChallengeEntryPages, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14492aa70
void UOvrRequestsBlueprintLibrary::Challenges_GetEntriesByIds(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& ChallengeID, int32 Limit, EOvrLeaderboardStartAt StartAt, const TArray<FOvrId>& UserIDs, FOvrChallengeEntryPages& ChallengeEntryPages, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14492ae30
void UOvrRequestsBlueprintLibrary::Challenges_GetList(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrChallengeOptions& ChallengeOptions, int32 Limit, FOvrChallengePages& ChallengePages, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14492b2b0
void UOvrRequestsBlueprintLibrary::Challenges_Join(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& ChallengeID, FOvrChallenge& Challenge, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14492b540
void UOvrRequestsBlueprintLibrary::Challenges_Leave(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& ChallengeID, FOvrChallenge& Challenge, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14492b7d0
void UOvrRequestsBlueprintLibrary::Challenges_UpdateInfo(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& ChallengeID, const FOvrChallengeOptions& ChallengeOptions, FOvrChallenge& Challenge, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14492bc30
void UOvrRequestsBlueprintLibrary::Cowatching_GetPresenterData(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FString& StringPayload, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14492be50
void UOvrRequestsBlueprintLibrary::Cowatching_GetViewersData(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrCowatchViewerPages& CowatchViewerPages, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14492c0b0
void UOvrRequestsBlueprintLibrary::Cowatching_IsInSession(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrCowatchingState& CowatchingState, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14492c2c0
void UOvrRequestsBlueprintLibrary::Cowatching_JoinSession(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14492c480
void UOvrRequestsBlueprintLibrary::Cowatching_LaunchInviteDialog(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14492c640
void UOvrRequestsBlueprintLibrary::Cowatching_LeaveSession(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14492c800
void UOvrRequestsBlueprintLibrary::Cowatching_RequestToPresent(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14492c9c0
void UOvrRequestsBlueprintLibrary::Cowatching_ResignFromPresenting(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14492cb80
void UOvrRequestsBlueprintLibrary::Cowatching_SetPresenterData(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& VideoTitle, const FString& PresenterData, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14492ce60
void UOvrRequestsBlueprintLibrary::Cowatching_SetViewerData(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& ViewerData, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14492d0b0
void UOvrRequestsBlueprintLibrary::DeviceApplicationIntegrity_GetIntegrityToken(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& ChallengeNonce, FString& StringPayload, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14492d370
void UOvrRequestsBlueprintLibrary::Entitlement_GetIsViewerEntitled(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144930ad0
void UOvrRequestsBlueprintLibrary::GroupPresence_Clear(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144930c90
void UOvrRequestsBlueprintLibrary::GroupPresence_GetInvitableUsers(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrInviteOptions& Options, FOvrUserPages& UserPages, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144930f70
void UOvrRequestsBlueprintLibrary::GroupPresence_GetSentInvites(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrApplicationInvitePages& ApplicationInvitePages, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1449311d0
void UOvrRequestsBlueprintLibrary::GroupPresence_LaunchInvitePanel(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrInviteOptions& Options, FOvrInvitePanelResultInfo& InvitePanelResultInfo, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144931480
void UOvrRequestsBlueprintLibrary::GroupPresence_LaunchMultiplayerErrorDialog(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrMultiplayerErrorOptions& Options, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144931690
void UOvrRequestsBlueprintLibrary::GroupPresence_LaunchRejoinDialog(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& LobbySessionId, const FString& MatchSessionId, const FString& DestinationApiName, FOvrRejoinDialogResult& RejoinDialogResult, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144931a60
void UOvrRequestsBlueprintLibrary::GroupPresence_LaunchRosterPanel(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrRosterOptions& Options, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144931cb0
void UOvrRequestsBlueprintLibrary::GroupPresence_SendInvites(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const TArray<FOvrId>& UserIDs, FOvrSendInvitesResult& SendInvitesResult, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144931f90
void UOvrRequestsBlueprintLibrary::GroupPresence_Set(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrGroupPresenceOptions& GroupPresenceOptions, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144932330
void UOvrRequestsBlueprintLibrary::GroupPresence_SetDeeplinkMessageOverride(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& DeeplinkMessage, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144932580
void UOvrRequestsBlueprintLibrary::GroupPresence_SetDestination(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& ApiName, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1449327d0
void UOvrRequestsBlueprintLibrary::GroupPresence_SetIsJoinable(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, bool IsJoinable, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1449329d0
void UOvrRequestsBlueprintLibrary::GroupPresence_SetLobbySession(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& Id, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144932c20
void UOvrRequestsBlueprintLibrary::GroupPresence_SetMatchSession(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& Id, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144932e70
void UOvrRequestsBlueprintLibrary::IAP_ConsumePurchase(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& Sku, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1449330c0
void UOvrRequestsBlueprintLibrary::IAP_GetProductsBySKU(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const TArray<FString>& Skus, FOvrProductPages& ProductPages, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1449333b0
void UOvrRequestsBlueprintLibrary::IAP_GetViewerPurchases(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrPurchasePages& PurchasePages, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144933610
void UOvrRequestsBlueprintLibrary::IAP_GetViewerPurchasesDurableCache(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrPurchasePages& PurchasePages, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144933870
void UOvrRequestsBlueprintLibrary::IAP_LaunchCheckoutFlow(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& Sku, FOvrPurchase& Purchase, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144933b60
void UOvrRequestsBlueprintLibrary::LanguagePack_GetCurrent(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrAssetDetails& AssetDetails, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144933df0
void UOvrRequestsBlueprintLibrary::LanguagePack_SetCurrent(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& Tag, FOvrAssetFileDownloadResult& AssetFileDownloadResult, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1449340b0
void UOvrRequestsBlueprintLibrary::Leaderboard_Get(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& LeaderboardName, FOvrLeaderboardPages& LeaderboardPages, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144934390
void UOvrRequestsBlueprintLibrary::Leaderboard_GetEntries(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& LeaderboardName, int32 Limit, EOvrLeaderboardFilterType Filter, EOvrLeaderboardStartAt StartAt, FOvrLeaderboardEntryPages& LeaderboardEntryPages, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144934750
void UOvrRequestsBlueprintLibrary::Leaderboard_GetEntriesAfterRank(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& LeaderboardName, int32 Limit, int64 AfterRank, FOvrLeaderboardEntryPages& LeaderboardEntryPages, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144934ac0
void UOvrRequestsBlueprintLibrary::Leaderboard_GetEntriesByIds(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& LeaderboardName, int32 Limit, EOvrLeaderboardStartAt StartAt, const TArray<FOvrId>& UserIDs, FOvrLeaderboardEntryPages& LeaderboardEntryPages, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144934ed0
void UOvrRequestsBlueprintLibrary::Leaderboard_WriteEntry(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& LeaderboardName, int64 Score, const TArray<uint8>& ExtraData, bool ForceUpdate, FOvrLeaderboardUpdateStatus& LeaderboardUpdateStatus, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1449352b0
void UOvrRequestsBlueprintLibrary::Leaderboard_WriteEntryWithSupplementaryMetric(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& LeaderboardName, int64 Score, int64 SupplementaryMetric, const TArray<uint8>& ExtraData, bool ForceUpdate, FOvrLeaderboardUpdateStatus& LeaderboardUpdateStatus, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1449356f0
void UOvrRequestsBlueprintLibrary::Media_ShareToFacebook(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FString& PostTextSuggestion, const FString& FilePath, EOvrMediaContentType ContentType, FOvrShareMediaResult& ShareMediaResult, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144935a70
void UOvrRequestsBlueprintLibrary::Notification_MarkAsRead(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& NotificationID, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144935c70
void UOvrRequestsBlueprintLibrary::Party_GetCurrent(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrParty& Party, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144935f30
void UOvrRequestsBlueprintLibrary::RichPresence_Clear(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1449360f0
void UOvrRequestsBlueprintLibrary::RichPresence_GetDestinations(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrDestinationPages& DestinationPages, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144936350
void UOvrRequestsBlueprintLibrary::RichPresence_Set(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrRichPresenceOptions& RichPresenceOptions, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144936a40
void UOvrRequestsBlueprintLibrary::User_Get(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& UserID, FOvrUser& User, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144936d30
void UOvrRequestsBlueprintLibrary::User_GetAccessToken(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FString& StringPayload, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144936f50
void UOvrRequestsBlueprintLibrary::User_GetBlockedUsers(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrBlockedUserPages& BlockedUserPages, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1449371b0
void UOvrRequestsBlueprintLibrary::User_GetLoggedInUser(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrUser& User, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144937460
void UOvrRequestsBlueprintLibrary::User_GetLoggedInUserFriends(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrUserPages& UserPages, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1449376c0
void UOvrRequestsBlueprintLibrary::User_GetOrgScopedID(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& UserID, FOvrOrgScopedID& OrgScopedID, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144937920
void UOvrRequestsBlueprintLibrary::User_GetSdkAccounts(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, TArray<FOvrSdkAccount>& SdkAccountArray, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144937b40
void UOvrRequestsBlueprintLibrary::User_GetUserProof(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrUserProof& UserProof, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144937d60
void UOvrRequestsBlueprintLibrary::User_LaunchBlockFlow(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& UserID, FOvrLaunchBlockFlowResult& LaunchBlockFlowResult, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144937fc0
void UOvrRequestsBlueprintLibrary::User_LaunchFriendRequestFlow(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& UserID, FOvrLaunchFriendRequestFlowResult& LaunchFriendRequestFlowResult, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144938220
void UOvrRequestsBlueprintLibrary::User_LaunchUnblockFlow(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, const FOvrId& UserID, FOvrLaunchUnblockFlowResult& LaunchUnblockFlowResult, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144936620
void UOvrRequestsBlueprintLibrary::UserAgeCategory_Get(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrUserAccountAgeCategory& UserAccountAgeCategory, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144936830
void UOvrRequestsBlueprintLibrary::UserAgeCategory_Report(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, EOvrAppAgeCategory AgeCategory, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144938480
void UOvrRequestsBlueprintLibrary::Voip_GetMicrophoneAvailability(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, FOvrMicrophoneAvailabilityState& MicrophoneAvailabilityState, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144938690
void UOvrRequestsBlueprintLibrary::Voip_SetSystemVoipSuppressed(UObject* WorldContextObject, EOvrRequestOutputPins& OutExecs, const FLatentActionInfo& LatentInfo, bool Suppressed, FOvrSystemVoipState& SystemVoipState, FString& ErrorMsg)
{
	// TODO: reconstruct from IDA
}


#include "UObject/LinkerLoad.h"
void UOvrRequestsBlueprintLibrary::Serialize(FArchive& Ar)
{
	Super::Serialize(Ar);
	FLinkerLoad* Linker = GetLinker();
	if (Ar.IsLoading() && Linker && Ar.GetLinker() == static_cast<FLinker*>(Linker) && Linker->ExportMap.IsValidIndex(GetLinkerIndex()))
	{
		const FObjectExport& Export = Linker->ExportMap[GetLinkerIndex()];
		const int64 End = Export.SerialOffset + Export.SerialSize;
		if (Ar.Tell() < End)
		{
			Ar.Seek(End);
		}
	}
}
