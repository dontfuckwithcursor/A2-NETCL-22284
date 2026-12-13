// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1454aa4b0): cited-game function CHANGED since CL 22284 (0x14540f890); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454c3fb0): owned function CHANGED since CL 22284 (0x14542d9b0); re-reconstruct from the 31419 binary
// NOTE: Done (structure only): SendEvent (0x1454d26c0). 
// NOTE: Left: the Mothership online-subsystem calls. The A2 module has no OnlineSubsystem/Json dependency in the generated
// NOTE: Build.cs, so they're described here instead of called:
// NOTE:   OSS = FModuleManager::LoadModuleChecked<FOnlineSubsystemModule>("OnlineSubsystem").GetOnlineSubsystem("MOTHERSHIP")
// NOTE:   (module vfunc +0x50); Events = OSS vfunc +0xA0 (TSharedPtr, game interface), cast to the Mothership events interface;
// NOTE:   Parms -> FJsonObject with one FJsonValueString per entry (0x1448c0ef0 / 0x145496530);
// NOTE:   Identity = OSS vfunc +0x80 (GetIdentityInterface); UserId = Identity vfunc +0xF0 (GetUniquePlayerId(0));
// NOTE:   if UserId is valid (vfunc +0x30 size > 1): Events vfunc 0 (UserId, EventName or TEXT(""), JsonObject).
// NOTE: Original source: A2/Private/Online/A2AnalyticsSubsystem.cpp (log lines 31/39/47/68/81 below).
// NOTE: The real vtable is 0x148522670. Done (bin1c): slot 88 Initialize 0x1454c3fb0 (registers a2.SendTestEvent).
#include "UA2AnalyticsSubsystem.h"
#include "HAL/IConsoleManager.h"

DEFINE_LOG_CATEGORY_STATIC(LogA2AnalyticsSubsystem, Log, All);

// native thunk 0x145310380
// impl 0x1454d26c0
void UA2AnalyticsSubsystem::SendEvent(const FString& EventName, const TMap<FString, FString>& Parms)
{
	// TODO(mothership 0x1454d26c0): Mothership analytics send (request shape in the NOTE above: Events vfunc 0 (UserId, EventName,
	// FJsonObject{<Parms key>: FJsonValueString(<Parms value>)...})). Failure logs, in shipping order:
	//   UE_LOG(LogA2AnalyticsSubsystem, Error, TEXT("Could not get Mothership subsystem--is there something off with initialization?"));
	//   UE_LOG(LogA2AnalyticsSubsystem, Error, TEXT("Could not get Mothership events subsystem--is there something off with initialization?"));
	//   UE_LOG(LogA2AnalyticsSubsystem, Error, TEXT("Could not cast to Mothership events subsystem--is there something off with initialization?"));
	//   UE_LOG(LogA2AnalyticsSubsystem, Error, TEXT("Could not get Mothership identity subsystem--is there something off with initialization?"));
	//   UE_LOG(LogA2AnalyticsSubsystem, Error, TEXT("Could not get User at index 0, have you logged in?"));
	(void)EventName;
	(void)Parms;
}

// slot 88, shipping 0x1454c3fb0 (no Super call in shipping)
void UA2AnalyticsSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	// IConsoleManager::Get() = singleton qword_1496A3760 (created by 0x141003bd0); vfunc +0xA0 = RegisterConsoleCommand.
	IConsoleManager::Get().RegisterConsoleCommand(TEXT("a2.SendTestEvent"), TEXT("Send test telemetry event"),
		FConsoleCommandDelegate::CreateLambda([this]()
		{
			// lambda body 0x1454aa4b0 (delegate instance vtable 0x148674850)
			TMap<FString, FString> Parms;
			Parms.Add(FString("Foo"), FString("Bar"));
			Parms.Add(FString("Baz"), FString("Bin"));
			SendEvent(FString("TEST_A2_EVENT"), Parms);
		}),
		ECVF_Default);
}
