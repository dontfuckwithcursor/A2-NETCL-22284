// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "OVRPlatformTypes.generated.h"


UENUM(BlueprintType)
enum class EOvrAbuseReportType : uint8
{
	Unknown = 0,
	Object = 1,
	User = 2,
};

UENUM(BlueprintType)
enum class EOvrAccountAgeCategory : uint8
{
	Unknown = 0,
	Ch = 1,
	Tn = 2,
	Ad = 3,
};

UENUM(BlueprintType)
enum class EOvrAchievementType : uint8
{
	Unknown = 0,
	Simple = 1,
	Bitfield = 2,
	Count = 3,
};

UENUM(BlueprintType)
enum class EOvrAppAgeCategory : uint8
{
	Unknown = 0,
	Ch = 1,
	Nch = 2,
};

UENUM(BlueprintType)
enum class EOvrAppInstallResult : uint8
{
	Unknown = 0,
	LowStorage = 1,
	NetworkError = 2,
	DuplicateRequest = 3,
	InstallerError = 4,
	UserCancelled = 5,
	AuthorizationError = 6,
	Success = 7,
};

UENUM(BlueprintType)
enum class EOvrAppStatus : uint8
{
	Unknown = 0,
	Entitled = 1,
	DownloadQueued = 2,
	Downloading = 3,
	Installing = 4,
	Installed = 5,
	Uninstalling = 6,
	InstallQueued = 7,
};

UENUM(BlueprintType)
enum class EOvrBidirectionalArrayIteratorInputPins : uint8
{
	Execute = 0,
	NextPage = 1,
	PreviousPage = 2,
};

UENUM(BlueprintType)
enum class EOvrChallengeCreationType : uint8
{
	Unknown = 0,
	UserCreated = 1,
	DeveloperCreated = 2,
};

UENUM(BlueprintType)
enum class EOvrChallengeViewerFilter : uint8
{
	Unknown = 0,
	AllVisible = 1,
	Participating = 2,
	Invited = 3,
	ParticipatingOrInvited = 4,
};

UENUM(BlueprintType)
enum class EOvrChallengeVisibility : uint8
{
	Unknown = 0,
	InviteOnly = 1,
	Public = 2,
	Private = 3,
};

UENUM(BlueprintType)
enum class EOvrForwardArrayIteratorInputPins : uint8
{
	Execute = 0,
	NextPage = 1,
};

UENUM(BlueprintType)
enum class EOvrKeyValuePairType : uint8
{
	String = 0,
	Int = 1,
	Double = 2,
	Unknown = 3,
};

UENUM(BlueprintType)
enum class EOvrLaunchResult : uint8
{
	Unknown = 0,
	Success = 1,
	FailedRoomFull = 2,
	FailedGameAlreadyStarted = 3,
	FailedRoomNotFound = 4,
	FailedUserDeclined = 5,
	FailedOtherReason = 6,
};

UENUM(BlueprintType)
enum class EOvrLaunchType : uint8
{
	Unknown = 0,
	Normal = 1,
	Invite = 2,
	Coordinated = 3,
	Deeplink = 4,
};

UENUM(BlueprintType)
enum class EOvrLeaderboardFilterType : uint8
{
	None = 0,
	Friends = 1,
	Unknown = 2,
	UserIds = 3,
};

UENUM(BlueprintType)
enum class EOvrLeaderboardStartAt : uint8
{
	Top = 0,
	CenteredOnViewer = 1,
	CenteredOnViewerOrTop = 2,
	Unknown = 3,
};

UENUM(BlueprintType)
enum class EOvrLivestreamingStartStatus : uint8
{
	Success = 1,
	Unknown = 0,
	NoPackageSet = 255,
	NoFbConnect = 254,
	NoSessionId = 253,
	MissingParameters = 252,
};

UENUM(BlueprintType)
enum class EOvrLogEventName : uint8
{
	Unknown = 0,
	AdClick = 1,
	AdImpression = 2,
	VrCompleteRegistration = 3,
	VrTutorialCompletion = 4,
	Contact = 5,
	CustomizeProduct = 6,
	Donate = 7,
	FindLocation = 8,
	VrRate = 9,
	Schedule = 10,
	VrSearch = 11,
	SmartTrial = 12,
	SubmitApplication = 13,
	Subscribe = 14,
	VrContentView = 15,
	VrSdkInitialize = 16,
	VrSdkBackgroundStatusAvailable = 17,
	VrSdkBackgroundStatusDenied = 18,
	VrSdkBackgroundStatusRestricted = 19,
	VrAddPaymentInfo = 20,
	VrAddToCart = 21,
	VrAddToWishlist = 22,
	VrInitiatedCheckout = 23,
	VrPurchase = 24,
	VrCatalogUpdate = 25,
	VrPurchaseFailed = 26,
	VrPurchaseRestored = 27,
	SubscriptionInitiatedCheckout = 28,
	SubscriptionFailed = 29,
	SubscriptionRestore = 30,
	VrLevelAchieved = 31,
	VrAchievementUnlocked = 32,
	VrSpentCredits = 33,
	VrObtainPushToken = 34,
	VrPushOpened = 35,
	VrActivateApp = 36,
	VrDeactivateApp = 37,
};

UENUM(BlueprintType)
enum class EOvrLogEventParameter : uint8
{
	Unknown = 0,
	VrCurrency = 1,
	VrRegistrationMethod = 2,
	VrContentType = 3,
	VrContent = 4,
	VrContentId = 5,
	VrSearchString = 6,
	VrSuccess = 7,
	VrMaxRatingValue = 8,
	VrPaymentInfoAvailable = 9,
	VrNumItems = 10,
	VrLevel = 11,
	VrDescription = 12,
	AdType = 13,
	VrOrderId = 14,
	EventName = 15,
	LogTime = 16,
	ImplicitlyLogged = 17,
	InBackground = 18,
	VrPushCampaign = 19,
	VrPushAction = 20,
	VrIapProductType = 21,
	VrContentTitle = 22,
	VrTransactionId = 23,
	VrTransactionDate = 24,
	VrIapSubsPeriod = 25,
	VrIapIsStartTrial = 26,
	VrIapHasFreeTrial = 27,
	VrIapTrialPeriod = 28,
	VrIapTrialPrice = 29,
	SessionId = 30,
};

UENUM(BlueprintType)
enum class EOvrMediaContentType : uint8
{
	Unknown = 0,
	Photo = 1,
};

UENUM(BlueprintType)
enum class EOvrMultiplayerErrorErrorKey : uint8
{
	Unknown = 0,
	DestinationUnavailable = 1,
	DlcRequired = 2,
	General = 3,
	GroupFull = 4,
	InviterNotJoinable = 5,
	LevelNotHighEnough = 6,
	LevelNotUnlocked = 7,
	NetworkTimeout = 8,
	NoLongerAvailable = 9,
	UpdateRequired = 10,
	TutorialRequired = 11,
};

UENUM(BlueprintType)
enum class EOvrNetSyncConnectionStatus : uint8
{
	Unknown = 0,
	Connecting = 1,
	Disconnected = 2,
	Connected = 3,
};

UENUM(BlueprintType)
enum class EOvrNetSyncDisconnectReason : uint8
{
	Unknown = 0,
	LocalTerminated = 1,
	ServerTerminated = 2,
	Failed = 3,
	Lost = 4,
};

UENUM(BlueprintType)
enum class EOvrNetSyncVoipMicSource : uint8
{
	Unknown = 0,
	None = 1,
	Internal = 2,
};

UENUM(BlueprintType)
enum class EOvrNetSyncVoipStreamMode : uint8
{
	Unknown = 0,
	Ambisonic = 1,
	Mono = 2,
};

UENUM(BlueprintType)
enum class EOvrPageRequestOutputPins : uint8
{
	Then = 0,
	PageReady = 1,
	NoMorePages = 2,
	Failure = 3,
};

UENUM(BlueprintType)
enum class EOvrPartyUpdateAction : uint8
{
	Unknown = 0,
	Join = 1,
	Leave = 2,
	Invite = 3,
	Uninvite = 4,
};

UENUM(BlueprintType)
enum class EOvrPermissionGrantStatus : uint8
{
	Unknown = 0,
	Granted = 1,
	Denied = 2,
	Blocked = 3,
};

UENUM(BlueprintType)
enum class EOvrPlatformInitializeResult : uint8
{
	Success = 0,
	Uninitialized = 255,
	PreLoaded = 254,
	FileInvalid = 253,
	SignatureInvalid = 252,
	UnableToVerify = 251,
	VersionMismatch = 250,
	Unknown = 249,
	InvalidCredentials = 248,
	NotEntitled = 247,
};

UENUM(BlueprintType)
enum class EOvrReportRequestResponse : uint8
{
	Unknown = 0,
	Handled = 1,
	Unhandled = 2,
	Unavailable = 3,
};

UENUM(BlueprintType)
enum class EOvrRequestOutputPins : uint8
{
	Then = 0,
	Success = 1,
	Failure = 2,
};

UENUM(BlueprintType)
enum class EOvrRichPresenceExtraContext : uint8
{
	Unknown = 0,
	None = 1,
	CurrentCapacity = 2,
	StartedAgo = 3,
	EndingIn = 4,
	LookingForAMatch = 5,
};

UENUM(BlueprintType)
enum class EOvrSdkAccountType : uint8
{
	Unknown = 0,
	Oculus = 1,
	FacebookGameroom = 2,
};

UENUM(BlueprintType)
enum class EOvrServiceProvider : uint8
{
	Unknown = 0,
	Dropbox = 1,
	Facebook = 2,
	Google = 3,
	Instagram = 4,
	RemoteMedia = 5,
};

UENUM(BlueprintType)
enum class EOvrShareMediaStatus : uint8
{
	Unknown = 0,
	Shared = 1,
	Canceled = 2,
};

UENUM(BlueprintType)
enum class EOvrSystemVoipStatus : uint8
{
	Unknown = 0,
	Unavailable = 1,
	Suppressed = 2,
	Active = 3,
};

UENUM(BlueprintType)
enum class EOvrTimeWindow : uint8
{
	Unknown = 0,
	OneHour = 1,
	OneDay = 2,
	OneWeek = 3,
	ThirtyDays = 4,
	NinetyDays = 5,
};

UENUM(BlueprintType)
enum class EOvrUserOrdering : uint8
{
	Unknown = 0,
	None = 1,
	PresenceAlphabetical = 2,
};

UENUM(BlueprintType)
enum class EOvrUserPresenceStatus : uint8
{
	Unknown = 0,
	Online = 1,
	Offline = 2,
};

UENUM(BlueprintType)
enum class EOvrVoipBitrate : uint8
{
	Unknown = 0,
	B16000 = 1,
	B24000 = 2,
	B32000 = 3,
	B64000 = 4,
	B96000 = 5,
	B128000 = 6,
};

UENUM(BlueprintType)
enum class EOvrVoipDtxState : uint8
{
	Unknown = 0,
	Enabled = 1,
	Disabled = 2,
};

UENUM(BlueprintType)
enum class EOvrVoipMuteState : uint8
{
	Unknown = 0,
	Muted = 1,
	Unmuted = 2,
};

UENUM(BlueprintType)
enum class EOvrVoipSampleRate : uint8
{
	Unknown = 0,
	HZ24000 = 1,
	HZ44100 = 2,
	HZ48000 = 3,
};

// size 0x2
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrAbuseReportOptions
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool PreventPeopleChooser = false; // 0x0000
	UPROPERTY(BlueprintReadWrite, Category="A2")
	EOvrAbuseReportType ReportType = (EOvrAbuseReportType)0; // 0x0001
};

// size 0x10
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrAbuseReportRecording
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString RecordingUuid; // 0x0000
};

// size 0x28
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrAchievementDefinition
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	EOvrAchievementType AchievementType = (EOvrAchievementType)0; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString ApiName; // 0x0008
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 BitfieldLength = 0; // 0x0018
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int64 Target = 0; // 0x0020
};

// size 0x18
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrAchievementDefinitionPages
{
	GENERATED_BODY()

};

// size 0x38
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrAchievementProgress
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Bitfield; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int64 Count = 0; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool IsUnlocked = false; // 0x0018
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Name; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FDateTime UnlockTime; // 0x0030
};

// size 0x18
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrAchievementProgressPages
{
	GENERATED_BODY()

};

// size 0x18
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrAchievementUpdate
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool JustUnlocked = false; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Name; // 0x0008
};

// size 0x8
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrId
{
	GENERATED_BODY()

	UPROPERTY()
	uint64 Id = 0; // 0x0000
};

// size 0x78
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrAdvancedAbuseReportOptions
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category="A2")
	TMap<FString, FString> DeveloperDefinedContext; // 0x0000
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString ObjectType; // 0x0050
	UPROPERTY(BlueprintReadWrite, Category="A2")
	EOvrAbuseReportType ReportType = (EOvrAbuseReportType)0; // 0x0060
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TArray<FOvrId> SuggestedUsers; // 0x0068
};

// size 0x18
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrAppDownloadProgressResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	int64 DownloadBytes = 0; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int64 DownloadedBytes = 0; // 0x0008
	UPROPERTY(BlueprintReadOnly, Category="A2")
	EOvrAppStatus StatusCode = (EOvrAppStatus)0; // 0x0010
};

// size 0x10
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrAppDownloadResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	EOvrAppInstallResult AppInstallResult = (EOvrAppInstallResult)0; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int64 Timestamp = 0; // 0x0008
};

// size 0x40
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrDestination
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString ApiName; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString DeeplinkMessage; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString DisplayName; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString ShareableUri; // 0x0030
};

// size 0xA0
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrUser
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString DisplayName; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId ID; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString ImageUrl; // 0x0018
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString OculusID; // 0x0028
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Presence; // 0x0038
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString PresenceDeeplinkMessage; // 0x0048
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString PresenceDestinationApiName; // 0x0058
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString PresenceLobbySessionId; // 0x0068
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString PresenceMatchSessionId; // 0x0078
	UPROPERTY(BlueprintReadOnly, Category="A2")
	EOvrUserPresenceStatus PresenceStatus = (EOvrUserPresenceStatus)0; // 0x0088
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString SmallImageUrl; // 0x0090
};

// size 0x110
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrApplicationInvite
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrDestination Destination; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId ID; // 0x0040
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool IsActive = false; // 0x0048
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString LobbySessionId; // 0x0050
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString MatchSessionId; // 0x0060
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrUser Recipient; // 0x0070
};

// size 0x18
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrApplicationInvitePages
{
	GENERATED_BODY()

};

// size 0x48
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrApplicationOptions
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString DeeplinkMessage; // 0x0000
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString DestinationApiName; // 0x0010
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString LobbySessionId; // 0x0020
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString MatchSessionId; // 0x0030
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FOvrId RoomId; // 0x0040
};

// size 0x48
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrApplicationVersion
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 CurrentCode = 0; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString CurrentName; // 0x0008
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 LatestCode = 0; // 0x0018
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString LatestName; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int64 ReleaseDate = 0; // 0x0030
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Size; // 0x0038
};

// size 0x30
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrLanguagePackInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString EnglishName; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString NativeName; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Tag; // 0x0020
};

// size 0x88
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrAssetDetails
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId AssetId; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString AssetType; // 0x0008
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString DownloadStatus; // 0x0018
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Filepath; // 0x0028
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString IapStatus; // 0x0038
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrLanguagePackInfo Language; // 0x0048
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Metadata; // 0x0078
};

// size 0x28
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrAssetFileDeleteResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId AssetFileId; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId AssetId; // 0x0008
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Filepath; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool Success = false; // 0x0020
};

// size 0x28
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrAssetFileDownloadCancelResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId AssetFileId; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId AssetId; // 0x0008
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Filepath; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool Success = false; // 0x0020
};

// size 0x18
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrAssetFileDownloadResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId AssetId; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Filepath; // 0x0008
};

// size 0x28
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrAssetFileDownloadUpdate
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId AssetFileId; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId AssetId; // 0x0008
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int64 BytesTotal = 0; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int64 BytesTransferred = 0; // 0x0018
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool Completed = false; // 0x0020
};

// size 0x10
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrAvatarEditorOptions
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString SourceOverride; // 0x0000
};

// size 0x1
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrAvatarEditorResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool RequestSent = false; // 0x0000
};

// size 0x8
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrBlockedUser
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId Id; // 0x0000
};

// size 0x18
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrBlockedUserPages
{
	GENERATED_BODY()

};

// size 0x58
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrLeaderboard
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString ApiName; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrDestination Destination; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId ID; // 0x0050
};

// size 0x18
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrUserPages
{
	GENERATED_BODY()

};

// size 0xD0
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrChallenge
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	EOvrChallengeCreationType CreationType = (EOvrChallengeCreationType)0; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Description; // 0x0008
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FDateTime EndDate; // 0x0018
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId ID; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrUserPages InvitedUsers; // 0x0028
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrLeaderboard Leaderboard; // 0x0040
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrUserPages Participants; // 0x0098
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FDateTime StartDate; // 0x00B0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Title; // 0x00B8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	EOvrChallengeVisibility Visibility = (EOvrChallengeVisibility)0; // 0x00C8
};

// size 0xE0
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrChallengeEntry
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString DisplayScore; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<uint8> ExtraData; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId ID; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 Rank = 0; // 0x0028
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int64 Score = 0; // 0x0030
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FDateTime Timestamp; // 0x0038
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrUser User; // 0x0040
};

// size 0x18
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrChallengeEntryPages
{
	GENERATED_BODY()

};

// size 0x50
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrChallengeOptions
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString Description; // 0x0000
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FDateTime EndDate; // 0x0010
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool IncludeActiveChallenges = false; // 0x0018
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool IncludeFutureChallenges = false; // 0x0019
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool IncludePastChallenges = false; // 0x001A
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString LeaderboardName; // 0x0020
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FDateTime StartDate; // 0x0030
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString Title; // 0x0038
	UPROPERTY(BlueprintReadWrite, Category="A2")
	EOvrChallengeViewerFilter ViewerFilter = (EOvrChallengeViewerFilter)0; // 0x0048
	UPROPERTY(BlueprintReadWrite, Category="A2")
	EOvrChallengeVisibility Visibility = (EOvrChallengeVisibility)0; // 0x0049
};

// size 0x18
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrChallengePages
{
	GENERATED_BODY()

};

// size 0x18
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrCowatchViewer
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Data; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId Id; // 0x0010
};

// size 0x18
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrCowatchViewerPages
{
	GENERATED_BODY()

};

// size 0x20
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrCowatchViewerUpdate
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrCowatchViewerPages DataList; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId Id; // 0x0018
};

// size 0x1
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrCowatchingState
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool InSession = false; // 0x0000
};

// size 0x18
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrDestinationPages
{
	GENERATED_BODY()

};

// size 0x30
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrError
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 Code = 0; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString DisplayableMessage; // 0x0008
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 HttpCode = 0; // 0x0018
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Message; // 0x0020
};

// size 0x40
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrGroupPresenceJoinIntent
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString DeeplinkMessage; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString DestinationApiName; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString LobbySessionId; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString MatchSessionId; // 0x0030
};

// size 0x30
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrGroupPresenceLeaveIntent
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString DestinationApiName; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString LobbySessionId; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString MatchSessionId; // 0x0020
};

// size 0x48
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrGroupPresenceOptions
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString DeeplinkMessageOverride; // 0x0000
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString DestinationApiName; // 0x0010
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool IsJoinable = false; // 0x0020
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString LobbySessionId; // 0x0028
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString MatchSessionId; // 0x0038
};

// size 0x20
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrHttpTransferUpdate
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<uint8> Bytes; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId ID; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool IsCompleted = false; // 0x0018
};

// size 0x48
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrInstalledApplication
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString ApplicationId; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString PackageName; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Status; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 VersionCode = 0; // 0x0030
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString VersionName; // 0x0038
};

// size 0x10
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrInviteOptions
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category="A2")
	TArray<FOvrId> SuggestedUsers; // 0x0000
};

// size 0x1
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrInvitePanelResultInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool InvitesSent = false; // 0x0000
};

// size 0x2
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrLaunchBlockFlowResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool DidBlock = false; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool DidCancel = false; // 0x0001
};

// size 0x80
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrLaunchDetails
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString DeeplinkMessage; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString DestinationApiName; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString LaunchSource; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	EOvrLaunchType LaunchType = (EOvrLaunchType)0; // 0x0030
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString LobbySessionID; // 0x0038
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString MatchSessionID; // 0x0048
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString TrackingID; // 0x0058
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrUserPages Users; // 0x0068
};

// size 0x2
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrLaunchFriendRequestFlowResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool DidCancel = false; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool DidSendRequest = false; // 0x0001
};

// size 0x18
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrLaunchInvitePanelFlowResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrUserPages InvitedUsers; // 0x0000
};

// size 0x10
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrLaunchReportFlowResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool DidCancel = false; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId UserReportId; // 0x0008
};

// size 0x2
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrLaunchUnblockFlowResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool DidCancel = false; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool DidUnblock = false; // 0x0001
};

// size 0x10
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrSupplementaryMetric
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId ID; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int64 Metric = 0; // 0x0008
};

// size 0xF0
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrLeaderboardEntry
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString DisplayScore; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<uint8> ExtraData; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId ID; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 Rank = 0; // 0x0028
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int64 Score = 0; // 0x0030
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrSupplementaryMetric SupplementaryMetric; // 0x0038
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FDateTime Timestamp; // 0x0048
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrUser User; // 0x0050
};

// size 0x18
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrLeaderboardEntryPages
{
	GENERATED_BODY()

};

// size 0x18
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrLeaderboardPages
{
	GENERATED_BODY()

};

// size 0x18
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrLeaderboardUpdateStatus
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool DidUpdate = false; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<FOvrId> UpdatedChallengeIds; // 0x0008
};

// size 0x28
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrLinkedAccount
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString AccessToken; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	EOvrServiceProvider ServiceProvider = (EOvrServiceProvider)0; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString UserId; // 0x0018
};

// size 0x1
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrLivestreamingApplicationStatus
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool StreamingEnabled = false; // 0x0000
};

// size 0x1
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrLivestreamingStartResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	EOvrLivestreamingStartStatus StreamingResult = (EOvrLivestreamingStartStatus)0; // 0x0000
};

// size 0xC
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrLivestreamingStatus
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool CommentsVisible = false; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool IsPaused = false; // 0x0001
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool LivestreamingEnabled = false; // 0x0002
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 LivestreamingType = 0; // 0x0004
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool MicEnabled = false; // 0x0008
};

// size 0x18
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrLivestreamingVideoStats
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 CommentCount = 0; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 ReactionCount = 0; // 0x0004
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString TotalViews; // 0x0008
};

// size 0x8
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrMicrophone
{
	GENERATED_BODY()

};

// size 0x1
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrMicrophoneAvailabilityState
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool MicrophoneAvailable = false; // 0x0000
};

// size 0x1
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrMultiplayerErrorOptions
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category="A2")
	EOvrMultiplayerErrorErrorKey ErrorKey = (EOvrMultiplayerErrorErrorKey)0; // 0x0000
};

// size 0x30
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrNetSyncConnection
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	int64 ConnectionId = 0; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	EOvrNetSyncDisconnectReason DisconnectReason = (EOvrNetSyncDisconnectReason)0; // 0x0008
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId SessionId; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	EOvrNetSyncConnectionStatus Status = (EOvrNetSyncConnectionStatus)0; // 0x0018
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString ZoneId; // 0x0020
};

// size 0x28
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrNetSyncOptions
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString VoipGroup; // 0x0000
	UPROPERTY(BlueprintReadWrite, Category="A2")
	EOvrNetSyncVoipStreamMode VoipStreamDefault = (EOvrNetSyncVoipStreamMode)0; // 0x0010
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString ZoneId; // 0x0018
};

// size 0x30
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrNetSyncSession
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	int64 ConnectionId = 0; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool Muted = false; // 0x0008
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId SessionId; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId UserId; // 0x0018
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString VoipGroup; // 0x0020
};

// size 0x18
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrNetSyncSessionsChangedNotification
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	int64 ConnectionId = 0; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<FOvrNetSyncSession> Sessions; // 0x0008
};

// size 0x30
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrNetSyncSetSessionPropertyResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrNetSyncSession Session; // 0x0000
};

// size 0x8
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrNetSyncVoipAttenuationValue
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	float Decibels = 0.f; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	float Distance = 0.f; // 0x0004
};

// size 0x8
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrOrgScopedID
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId ID; // 0x0000
};

// size 0x20
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrPacket
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<uint8> Bytes; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId SenderID; // 0x0010
};

// size 0xD8
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrParty
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId ID; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrUserPages InvitedUsers; // 0x0008
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrUser Leader; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrUserPages Users; // 0x00C0
};

// size 0x8
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrPartyID
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId ID; // 0x0000
};

// size 0x50
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrPartyUpdateNotification
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	EOvrPartyUpdateAction Action = (EOvrPartyUpdateAction)0; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId PartyId; // 0x0008
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId SenderId; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString UpdateTimestamp; // 0x0018
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString UserAlias; // 0x0028
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId UserId; // 0x0038
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString UserName; // 0x0040
};

// size 0x10
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrPid
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Id; // 0x0000
};

// size 0x1
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrPlatformInitialize
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	EOvrPlatformInitializeResult Result = (EOvrPlatformInitializeResult)0; // 0x0000
};

// size 0x40
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrProduct
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Description; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString FormattedPrice; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Name; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString SKU; // 0x0030
};

// size 0x18
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrProductPages
{
	GENERATED_BODY()

};

// size 0x50
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrPurchase
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString DeveloperPayload; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FDateTime ExpirationTime; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FDateTime GrantTime; // 0x0018
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString PurchaseID; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString ReportingId; // 0x0030
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString SKU; // 0x0040
};

// size 0x18
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrPurchasePages
{
	GENERATED_BODY()

};

// size 0x1
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrRejoinDialogResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool RejoinSelected = false; // 0x0000
};

// size 0x28
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrRichPresenceOptions
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString ApiName; // 0x0000
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString DeeplinkMessageOverride; // 0x0010
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool IsJoinable = false; // 0x0020
};

// size 0x10
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrRosterOptions
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category="A2")
	TArray<FOvrId> SuggestedUsers; // 0x0000
};

// size 0x10
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrSdkAccount
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	EOvrSdkAccountType AccountType = (EOvrSdkAccountType)0; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId UserId; // 0x0008
};

// size 0x18
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrSendInvitesResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrApplicationInvitePages Invites; // 0x0000
};

// size 0x1
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrShareMediaResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	EOvrShareMediaStatus Status = (EOvrShareMediaStatus)0; // 0x0000
};

// size 0x2
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrSystemVoipState
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	EOvrVoipMuteState MicrophoneMuted = (EOvrVoipMuteState)0; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	EOvrSystemVoipStatus Status = (EOvrSystemVoipStatus)0; // 0x0001
};

// size 0x1
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrUserAccountAgeCategory
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	EOvrAccountAgeCategory AgeCategory = (EOvrAccountAgeCategory)0; // 0x0000
};

// size 0x38
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrUserCapability
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Description; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool IsEnabled = false; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Name; // 0x0018
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString ReasonCode; // 0x0028
};

// size 0x18
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrUserCapabilityPages
{
	GENERATED_BODY()

};

// size 0x1
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrUserDataStoreUpdateResponse
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool Success = false; // 0x0000
};

// size 0x20
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrUserOptions
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category="A2")
	int32 MaxUsers = 0; // 0x0000
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TArray<EOvrServiceProvider> ServiceProviders; // 0x0008
	UPROPERTY(BlueprintReadWrite, Category="A2")
	EOvrTimeWindow TimeWindow = (EOvrTimeWindow)0; // 0x0018
};

// size 0x10
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrUserProof
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Nonce; // 0x0000
};

// size 0x10
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrUserReportID
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool DidCancel = false; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FOvrId ID; // 0x0008
};

// size 0x20
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrVariant
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EOvrKeyValuePairType Type = (EOvrKeyValuePairType)0; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FString StringValue; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 IntValue = 0; // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float FloatValue = 0.f; // 0x001C
};

// size 0x8
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrVoipDecoder
{
	GENERATED_BODY()

};

// size 0x8
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrVoipEncoder
{
	GENERATED_BODY()

};

// size 0x2
USTRUCT(BlueprintType)
struct OVRPLATFORM_API FOvrVoipOptions
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category="A2")
	EOvrVoipBitrate BitrateForNewConnections = (EOvrVoipBitrate)0; // 0x0000
	UPROPERTY(BlueprintReadWrite, Category="A2")
	EOvrVoipDtxState CreateNewConnectionUseDtx = (EOvrVoipDtxState)0; // 0x0001
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOvrNotification_AbuseReport_ReportButtonPressed, const FString&, ReportButtonPressed);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOvrNotification_ApplicationLifecycle_LaunchIntentChanged, const FString&, LaunchIntentChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOvrNotification_AssetFile_DownloadUpdate, const FOvrAssetFileDownloadUpdate&, DownloadUpdate);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOvrNotification_Cowatching_ApiNotReady, const FString&, ApiNotReady);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOvrNotification_Cowatching_ApiReady, const FString&, ApiReady);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOvrNotification_Cowatching_InSessionChanged, const FOvrCowatchingState&, InSessionChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOvrNotification_Cowatching_Initialized, const FString&, Initialized);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOvrNotification_Cowatching_PresenterDataChanged, const FString&, PresenterDataChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOvrNotification_Cowatching_SessionStarted, const FString&, SessionStarted);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOvrNotification_Cowatching_SessionStopped, const FString&, SessionStopped);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOvrNotification_Cowatching_ViewersDataChanged, const FOvrCowatchViewerUpdate&, ViewersDataChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOvrNotification_GroupPresence_InvitationsSent, const FOvrLaunchInvitePanelFlowResult&, InvitationsSent);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOvrNotification_GroupPresence_JoinIntentReceived, const FOvrGroupPresenceJoinIntent&, JoinIntentReceived);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOvrNotification_GroupPresence_LeaveIntentReceived, const FOvrGroupPresenceLeaveIntent&, LeaveIntentReceived);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOvrNotification_HTTP_Transfer, const FOvrHttpTransferUpdate&, Transfer);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOvrNotification_Livestreaming_StatusChange, const FOvrLivestreamingStatus&, StatusChange);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOvrNotification_NetSync_ConnectionStatusChanged, const FOvrNetSyncConnection&, ConnectionStatusChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOvrNotification_NetSync_SessionsChanged, const FOvrNetSyncSessionsChangedNotification&, SessionsChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOvrNotification_Party_PartyUpdate, const FOvrPartyUpdateNotification&, PartyUpdate);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOvrNotification_Voip_MicrophoneAvailabilityStateUpdate, const FString&, MicrophoneAvailabilityStateUpdate);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOvrNotification_Voip_SystemVoipState, const FOvrSystemVoipState&, SystemVoipState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOvrNotification_Vrcamera_GetDataChannelMessageUpdate, const FString&, GetDataChannelMessageUpdate);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOvrNotification_Vrcamera_GetSurfaceUpdate, const FString&, GetSurfaceUpdate);
