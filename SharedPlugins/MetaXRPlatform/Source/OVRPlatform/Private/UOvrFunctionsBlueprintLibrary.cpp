#include "UOvrFunctionsBlueprintLibrary.h"

// native thunk 0x14491df30
FOvrLaunchDetails UOvrFunctionsBlueprintLibrary::ApplicationLifecycle_GetLaunchDetails()
{
	// TODO: reconstruct from IDA
	return FOvrLaunchDetails();
}

// native thunk 0x14491df80
void UOvrFunctionsBlueprintLibrary::ApplicationLifecycle_LogDeeplinkResult(const FString& TrackingID, EOvrLaunchResult Result)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144920a50
FOvrId UOvrFunctionsBlueprintLibrary::Platform_GetLoggedInUserID()
{
	// TODO: reconstruct from IDA
	return FOvrId();
}

// native thunk 0x144920a90
FString UOvrFunctionsBlueprintLibrary::Platform_GetLoggedInUserLocale()
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x144920b10
bool UOvrFunctionsBlueprintLibrary::Platform_IsInitialized()
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x144920b40
void UOvrFunctionsBlueprintLibrary::Platform_SetDeveloperAccessToken(const FString& AccessToken)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144921f50
void UOvrFunctionsBlueprintLibrary::Voip_Accept(const FOvrId& UserID)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144921fd0
EOvrVoipDtxState UOvrFunctionsBlueprintLibrary::Voip_GetIsConnectionUsingDtx(const FOvrId& PeerID)
{
	// TODO: reconstruct from IDA
	return EOvrVoipDtxState();
}

// native thunk 0x144922060
EOvrVoipBitrate UOvrFunctionsBlueprintLibrary::Voip_GetLocalBitrate(const FOvrId& PeerID)
{
	// TODO: reconstruct from IDA
	return EOvrVoipBitrate();
}

// native thunk 0x1449220f0
int64 UOvrFunctionsBlueprintLibrary::Voip_GetOutputBufferMaxSize()
{
	// TODO: reconstruct from IDA
	return int64();
}

// native thunk 0x144922120
int64 UOvrFunctionsBlueprintLibrary::Voip_GetPCMSize(const FOvrId& SenderID)
{
	// TODO: reconstruct from IDA
	return int64();
}

// native thunk 0x1449221b0
EOvrVoipBitrate UOvrFunctionsBlueprintLibrary::Voip_GetRemoteBitrate(const FOvrId& PeerID)
{
	// TODO: reconstruct from IDA
	return EOvrVoipBitrate();
}

// native thunk 0x144922240
int32 UOvrFunctionsBlueprintLibrary::Voip_GetSyncTimestamp(const FOvrId& UserID)
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x1449222d0
int64 UOvrFunctionsBlueprintLibrary::Voip_GetSyncTimestampDifference(int32 Lhs, int32 Rhs)
{
	// TODO: reconstruct from IDA
	return int64();
}

// native thunk 0x1449223a0
EOvrVoipMuteState UOvrFunctionsBlueprintLibrary::Voip_GetSystemVoipMicrophoneMuted()
{
	// TODO: reconstruct from IDA
	return EOvrVoipMuteState();
}

// native thunk 0x1449223d0
EOvrSystemVoipStatus UOvrFunctionsBlueprintLibrary::Voip_GetSystemVoipStatus()
{
	// TODO: reconstruct from IDA
	return EOvrSystemVoipStatus();
}

// native thunk 0x144922400
void UOvrFunctionsBlueprintLibrary::Voip_SetMicrophoneMuted(EOvrVoipMuteState State)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144922470
void UOvrFunctionsBlueprintLibrary::Voip_SetNewConnectionOptions(const FOvrVoipOptions& VoipOptions)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1449224e0
void UOvrFunctionsBlueprintLibrary::Voip_SetOutputSampleRate(EOvrVoipSampleRate Rate)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144922550
void UOvrFunctionsBlueprintLibrary::Voip_Start(const FOvrId& UserID)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1449225d0
void UOvrFunctionsBlueprintLibrary::Voip_Stop(const FOvrId& UserID)
{
	// TODO: reconstruct from IDA
}


#include "UObject/LinkerLoad.h"
void UOvrFunctionsBlueprintLibrary::Serialize(FArchive& Ar)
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
