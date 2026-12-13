// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "OVRPlatformTypes.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UOvrPlatformSubsystem.generated.h"


// shipping size 0x318
UCLASS(Blueprintable, BlueprintType)
class OVRPLATFORM_API UOvrPlatformSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable)
	FOvrNotification_AbuseReport_ReportButtonPressed OnAbuseReportReportButtonPressed; // 0x0048
	UPROPERTY(BlueprintAssignable)
	FOvrNotification_ApplicationLifecycle_LaunchIntentChanged OnApplicationLifecycleLaunchIntentChanged; // 0x0058
	UPROPERTY(BlueprintAssignable)
	FOvrNotification_AssetFile_DownloadUpdate OnAssetFileDownloadUpdate; // 0x0068
	UPROPERTY(BlueprintAssignable)
	FOvrNotification_Cowatching_ApiNotReady OnCowatchingApiNotReady; // 0x0078
	UPROPERTY(BlueprintAssignable)
	FOvrNotification_Cowatching_ApiReady OnCowatchingApiReady; // 0x0088
	UPROPERTY(BlueprintAssignable)
	FOvrNotification_Cowatching_InSessionChanged OnCowatchingInSessionChanged; // 0x0098
	UPROPERTY(BlueprintAssignable)
	FOvrNotification_Cowatching_Initialized OnCowatchingInitialized; // 0x00A8
	UPROPERTY(BlueprintAssignable)
	FOvrNotification_Cowatching_PresenterDataChanged OnCowatchingPresenterDataChanged; // 0x00B8
	UPROPERTY(BlueprintAssignable)
	FOvrNotification_Cowatching_SessionStarted OnCowatchingSessionStarted; // 0x00C8
	UPROPERTY(BlueprintAssignable)
	FOvrNotification_Cowatching_SessionStopped OnCowatchingSessionStopped; // 0x00D8
	UPROPERTY(BlueprintAssignable)
	FOvrNotification_Cowatching_ViewersDataChanged OnCowatchingViewersDataChanged; // 0x00E8
	UPROPERTY(BlueprintAssignable)
	FOvrNotification_GroupPresence_InvitationsSent OnGroupPresenceInvitationsSent; // 0x00F8
	UPROPERTY(BlueprintAssignable)
	FOvrNotification_GroupPresence_JoinIntentReceived OnGroupPresenceJoinIntentReceived; // 0x0108
	UPROPERTY(BlueprintAssignable)
	FOvrNotification_GroupPresence_LeaveIntentReceived OnGroupPresenceLeaveIntentReceived; // 0x0118
	UPROPERTY(BlueprintAssignable)
	FOvrNotification_HTTP_Transfer OnHTTPTransfer; // 0x0128
	UPROPERTY(BlueprintAssignable)
	FOvrNotification_Livestreaming_StatusChange OnLivestreamingStatusChange; // 0x0138
	UPROPERTY(BlueprintAssignable)
	FOvrNotification_NetSync_ConnectionStatusChanged OnNetSyncConnectionStatusChanged; // 0x0148
	UPROPERTY(BlueprintAssignable)
	FOvrNotification_NetSync_SessionsChanged OnNetSyncSessionsChanged; // 0x0158
	UPROPERTY(BlueprintAssignable)
	FOvrNotification_Party_PartyUpdate OnPartyPartyUpdate; // 0x0168
	UPROPERTY(BlueprintAssignable)
	FOvrNotification_Voip_MicrophoneAvailabilityStateUpdate OnVoipMicrophoneAvailabilityStateUpdate; // 0x0178
	UPROPERTY(BlueprintAssignable)
	FOvrNotification_Voip_SystemVoipState OnVoipSystemVoipState; // 0x0188
	UPROPERTY(BlueprintAssignable)
	FOvrNotification_Vrcamera_GetDataChannelMessageUpdate OnVrcameraGetDataChannelMessageUpdate; // 0x0198
	UPROPERTY(BlueprintAssignable)
	FOvrNotification_Vrcamera_GetSurfaceUpdate OnVrcameraGetSurfaceUpdate; // 0x01A8

	UFUNCTION(BlueprintCallable, Category="A2")
	void StartMessagePump(); // thunk 0x14493d5d0

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
