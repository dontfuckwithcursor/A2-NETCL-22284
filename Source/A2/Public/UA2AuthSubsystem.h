// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UAxAuthSubsystem.h"
#include "UA2AuthSubsystem.generated.h"


// shipping size 0x198
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2AuthSubsystem : public UAxAuthSubsystem
{
	GENERATED_BODY()
public:
	// Native (non-reflected) counterparts of the blueprint delegates. In shipping each one directly follows its dynamic
	// delegate (TMulticastDelegate = 0x18 bytes). AVRPlayerController binds +0x40 and +0x68 with AddUObject(bool, const FString&).
	DECLARE_MULTICAST_DELEGATE_TwoParams(FA2LoginFlowCompleteDelegate, bool /*bWasSuccess*/, const FString& /*Error*/);
	FA2LoginFlowCompleteDelegate OnEOSLoginFlowComplete; // shipping +0x40
	FA2LoginFlowCompleteDelegate OnMothershipLoginFlowComplete; // shipping +0x68
	FA2LoginFlowCompleteDelegate OnPlatformLoginFlowComplete; // shipping +0x90 (inferred from the layout pattern; unverified)
	DECLARE_MULTICAST_DELEGATE_OneParam(FA2DisplayNameChangedDelegate, const FString& /*NewName*/);
	FA2DisplayNameChangedDelegate OnDisplayNameChanged; // shipping +0xA8 (broadcast by A2ChangeDisplayName before the BP delegate)

	// Non-reflected state (shipping offsets)
	FDelegateHandle EOSStateMachineCompleteHandle; // shipping +0x140
	FDelegateHandle MothershipStateMachineCompleteHandle; // shipping +0x148
	bool bEOSLoggedIn = false; // shipping +0x173 (A2IsEOSLoggedIn)
	bool bMothershipLoggedIn = false; // shipping +0x174 (A2IsMothershipLoggedIn)
	bool bDashboardLoggedIn = false; // shipping +0x190 (A2IsDashboardLoggedIn 0x1454abff0)
	bool bPlatformLoginDone = false; // shipping +0x175 (Login() runs the platform step 0x145432750[22284] while false)
	FDelegateHandle DashboardStateMachineCompleteHandle; // shipping +0x150 (StartDashboardLogin 0x145432750[22284])
	bool bOnlineSubsystemCallbacksBound = false; // shipping +0x171 (BindOnlineSubsystemCallbacks 0x14542cef0[22284]). Name INFERRED.
	void BindOnlineSubsystemCallbacks(); // 0x14542cef0[22284]
	void StartDashboardLogin();          // 0x145432750[22284]
	void HandleEOSStateMachineComplete(bool bSuccess, const FString& Error);        // 0x145218d30
	void HandleMothershipStateMachineComplete(bool bSuccess, const FString& Error); // 0x14542b3f0[22284]
	void HandleDashboardStateMachineComplete(bool bSuccess, const FString& Error);  // 0x145428a30[22284]

	UFUNCTION(BlueprintCallable, Category="A2")
	bool A2IsDashboardLoggedIn(); // thunk 0x14530fa10
};
