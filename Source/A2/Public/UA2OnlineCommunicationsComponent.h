// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UAxOnlineCommunicationsComponent.h"
#include "InputActionValue.h"
#include "UA2OnlineCommunicationsComponent.generated.h"

class AVRPawn;

class IConsoleObject;
// shipping size 0x1B0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2OnlineCommunicationsComponent : public UAxOnlineCommunicationsComponent
{
	GENERATED_BODY()
public:

	UA2OnlineCommunicationsComponent(); // 0x14520b780 (default ctor via FObjectInitializer::Get)
	virtual void BeginPlay() override; // 0x1454b1720
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // 0x1454bb080
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // 0x1452178e0

	// Non-reflected members (shipping offsets; names are guesses from use)
	uint8 Pad_00A9[0x7] = {};
	FDelegateHandle LoginStateChangedHandle; // shipping +0xB0 (set when the login token arrives, 0x145216150)
	FDelegateHandle VOIPSubsystemDelegateHandle; // shipping +0xB8 (BeginPlay binds to UA2VOIPSubsystem +0x70; EndPlay removes it)
	uint8 Pad_00C0[0x8] = {};
	bool bLoginTokenReceived = false; // shipping +0xC8
	uint8 Pad_00C9[0x3] = {};
	float UnknownFloatCC = 0.05f; // shipping +0xCC
	float UnknownFloatD0 = 10.f; // shipping +0xD0
	float UnknownFloatD4 = 15.f; // shipping +0xD4
	double LastPositionUpdateTime = 0.0; // shipping +0xD8 (world time of the last positional update; interval UnknownFloatCC). Name INFERRED.
	FVector LastOwnerLocation = FVector::ZeroVector; // shipping +0xE0 (BeginPlay caches the owner root's location)
	FVector LastOwnerForward = FVector::ZeroVector; // shipping +0xF8
	FVector LastOwnerUp = FVector::ZeroVector; // shipping +0x110
	bool bUnknown128 = false; // shipping +0x128 (ForceVivoxReconnect clears it)
	uint8 Pad_0129[0x7] = {};
	FString ChannelIds[3]; // shipping +0x130: spatial, echo, PTT
	FString JoinTokens[3]; // shipping +0x160: spatial, echo, PTT
	class UA2VOIPSubsystem* VOIPSubsystem = nullptr; // shipping +0x190 (game-instance subsystem, cached in BeginPlay)
	IConsoleObject* PositionalSettingsCommand = nullptr; // shipping +0x198: the "a2.ChangeVoipPositionalSettings" command registered in BeginPlay
	                                                    // for the local player controller, unregistered in EndPlay. Name INFERRED.

	/** CL 31419 0x1454c0d40 (name INFERRED): inputGodVoice (Triggered). Pressed: global voice for players with the GlobalVoip
	 *  dashboard permission, or with the IsDevMode feature flag; released: back to the normal channel. */
	void OnGodVoiceInput(const FInputActionValue& Value);
	/** CL 31419 0x1454cc350 (name INFERRED): inputPushToTalk (Triggered). In the PushToTalk / PushToMute mic modes the input mutes or
	 *  unmutes the microphone and the HUD icon. */
	void OnPushToTalkInput(const FInputActionValue& Value);
	/** shipping 0x1454438a0[22284]: push-to-talk pressed; bound by AVRPlayerController::SetupInputComponent to inputPTT (Triggered). */
	void StartPushToTalk(const FInputActionValue& Value);
	/** shipping 0x1454221b0[22284]: push-to-talk released; bound to inputPTT (Completed). */
	void StopPushToTalk(const FInputActionValue& Value);
	UPROPERTY(Transient)
	TObjectPtr<AVRPawn> LocalVRPawn; // 0x01A8
};
