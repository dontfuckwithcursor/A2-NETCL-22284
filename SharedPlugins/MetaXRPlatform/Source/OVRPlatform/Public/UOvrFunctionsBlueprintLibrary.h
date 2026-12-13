// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "OVRPlatformTypes.h"
#include "UOvrFunctionsBlueprintLibrary.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class OVRPLATFORM_API UOvrFunctionsBlueprintLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	static FOvrLaunchDetails ApplicationLifecycle_GetLaunchDetails(); // thunk 0x14491df30
	UFUNCTION(BlueprintCallable, Category="A2")
	static void ApplicationLifecycle_LogDeeplinkResult(const FString& TrackingID, EOvrLaunchResult Result); // thunk 0x14491df80
	UFUNCTION(BlueprintCallable, Category="A2")
	static FOvrId Platform_GetLoggedInUserID(); // thunk 0x144920a50
	UFUNCTION(BlueprintCallable, Category="A2")
	static FString Platform_GetLoggedInUserLocale(); // thunk 0x144920a90
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool Platform_IsInitialized(); // thunk 0x144920b10
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Platform_SetDeveloperAccessToken(const FString& AccessToken); // thunk 0x144920b40
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Voip_Accept(const FOvrId& UserID); // thunk 0x144921f50
	UFUNCTION(BlueprintCallable, Category="A2")
	static EOvrVoipDtxState Voip_GetIsConnectionUsingDtx(const FOvrId& PeerID); // thunk 0x144921fd0
	UFUNCTION(BlueprintCallable, Category="A2")
	static EOvrVoipBitrate Voip_GetLocalBitrate(const FOvrId& PeerID); // thunk 0x144922060
	UFUNCTION(BlueprintCallable, Category="A2")
	static int64 Voip_GetOutputBufferMaxSize(); // thunk 0x1449220f0
	UFUNCTION(BlueprintCallable, Category="A2")
	static int64 Voip_GetPCMSize(const FOvrId& SenderID); // thunk 0x144922120
	UFUNCTION(BlueprintCallable, Category="A2")
	static EOvrVoipBitrate Voip_GetRemoteBitrate(const FOvrId& PeerID); // thunk 0x1449221b0
	UFUNCTION(BlueprintCallable, Category="A2")
	static int32 Voip_GetSyncTimestamp(const FOvrId& UserID); // thunk 0x144922240
	UFUNCTION(BlueprintCallable, Category="A2")
	static int64 Voip_GetSyncTimestampDifference(int32 Lhs, int32 Rhs); // thunk 0x1449222d0
	UFUNCTION(BlueprintCallable, Category="A2")
	static EOvrVoipMuteState Voip_GetSystemVoipMicrophoneMuted(); // thunk 0x1449223a0
	UFUNCTION(BlueprintCallable, Category="A2")
	static EOvrSystemVoipStatus Voip_GetSystemVoipStatus(); // thunk 0x1449223d0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Voip_SetMicrophoneMuted(EOvrVoipMuteState State); // thunk 0x144922400
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Voip_SetNewConnectionOptions(const FOvrVoipOptions& VoipOptions); // thunk 0x144922470
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Voip_SetOutputSampleRate(EOvrVoipSampleRate Rate); // thunk 0x1449224e0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Voip_Start(const FOvrId& UserID); // thunk 0x144922550
	UFUNCTION(BlueprintCallable, Category="A2")
	static void Voip_Stop(const FOvrId& UserID); // thunk 0x1449225d0

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
