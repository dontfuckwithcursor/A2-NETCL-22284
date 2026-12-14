// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/PlayerController.h"
#include "UImGuiDebuggable.h"
#include "UObject/NoExportTypes.h"
#include "InputActionValue.h"
#include "AVRPlayerController.generated.h"

class AVRPawn;
class UA2OnlineCommunicationsComponent;
class UCameraComponent;
class UGrabConfig;
class UInputAction;
class UInputMappingContext;
class UMotionControllerComponent;
class UObject;
class USceneComponent;
class UServerSwitcherComponent;
class AVRPlayerController;

/** One entry of the per-hand "unpredicted history" ring buffers (shipping element size 0x70, TArray::Init 0x1455d4b00).
 *  Written by AVRPlayerController::UpdateUnpredictedHistory (0x1455d7f70) at index UnpredictedHistoryIndex.
 *  Field names are inferred from that writer (position relative to the previous head location, controller rotation, two derived vectors, a time). */
struct FVRUnpredictedHistoryPoint
{
	FVector Location = FVector::ZeroVector;        // +0x00
	FRotator Rotation = FRotator::ZeroRotator;     // +0x18
	FVector LinearVelocity = FVector::ZeroVector;  // +0x30
	FVector AngularVelocity = FVector::ZeroVector; // +0x48
	double Timestamp = -1.0;                       // +0x60
	bool bEstimated = false;                       // +0x68 true when written while tracking was lost (lost-frame counter > 0)
	uint8 UnknownFlags69[7] = {};                  // +0x69 tail padding to the 8-byte struct alignment (0x70): never written by 0x1455d7f70 nor read by 0x1455d3e10/0x145510350[22284]; zeroed by BeginPlay's default element
};
/** Native (non-UObject) listener owned by AVRPlayerController (array at shipping +0xC20; deleted in EndPlay).
 *  Tick calls vtable slot 1 for each listener until one returns true. */
class IVRControllerStateListener
{
public:
	virtual ~IVRControllerStateListener() = default;
	virtual bool OnControllerStateUpdated(AVRPlayerController* PlayerController, const FVRControllerState& State, float DeltaTime) = 0;
};
/** shipping qword_149C5CED8: the station-dashboard client key, written by the dashboard login response 0x1454b6150[22284]
 *  (UA2StationDashboardSubsystem side, not reconstructed there yet) and read by AVRPlayerController::LoginToStationDashboardFromClient. */
extern A2_API FString GA2StationDashboardClientKey;
// shipping size 0xD40
UCLASS(Blueprintable, BlueprintType, Config=Game, NotPlaceable)
class A2_API AVRPlayerController : public APlayerController, public IImGuiDebuggable
{
	GENERATED_BODY()
public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FA2OnThrustersStateChanged, const AVRPawn*, Pawn, const bool, bOn);
	// +0x860..+0x87F = IImGuiDebuggable base (0x20 bytes); +0x880..+0x887 own.
	/** shipping +0x880 (ctor 0x1455d0f80 writes 0.02f): newest-sample window of GetThrowVelocity (0x1455d3e10). Samples newer than
	 *  (latest - ThrowDampenTime) get their linear-velocity influence reduced (down to 0.5) when dampening is on ("oldestTimeToDampen"). */
	float ThrowDampenTime = 0.02f; // +0x880
	uint8 Pad_0884[0x4] = {};
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FA2OnClientSetStationDashboardRoles);
	UPROPERTY(Transient)
	TArray<FRollbackPlayerInputs> LocalRollbackInputBuffer; // 0x0890
	UPROPERTY(EditDefaultsOnly, Category="A2")
	int32 maxUnpredictedHistoryPoints = 0; // 0x08DC
	bool bVRBegunPlay = false; // shipping +0xA08 (set in BeginPlay, cleared in EndPlay, gates Tick)
	uint8 Pad_0A09[0x7] = {};
	UPROPERTY(ReplicatedUsing=OnRep_MothershipId)
	FString MothershipId; // 0x08E8
	UPROPERTY(Replicated)
	FString MothershipToken; // 0x08F8
	UPROPERTY()
	FString StationDashboardPlayerId; // 0x0908
	UPROPERTY()
	TArray<FFleetPermEnum> StationDashboardPermissions; // 0x0918
	UPROPERTY(Transient)
	TObjectPtr<AVRPawn> OwnedVRPawnOnServer; // 0x0930
	FVector RightHandLocalLinearVelocity = FVector::ZeroVector; // shipping +0xA58 (last tracked velocity in rightMotionController space)
	FVector LeftHandLocalLinearVelocity = FVector::ZeroVector;  // shipping +0xA70
	float RightHandAngularSpeed = 0.f;  // shipping +0xA88 (|angular velocity| at the last tracked frame)
	float LeftHandAngularSpeed = 0.f;   // shipping +0xA8C
	int32 RightHandLostTrackingFrames = 0; // shipping +0xA90 (frames extrapolated since tracking was lost)
	int32 LeftHandLostTrackingFrames = 0;  // shipping +0xA94
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<UGrabConfig> grabConfigDefault; // 0x0980
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<UGrabConfig> grabConfigRift; // 0x0988
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<UGrabConfig> grabConfigQuestLink; // 0x0990
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<UGrabConfig> grabConfigQuestNative; // 0x0998
	FDelegateHandle EOSLoginFlowCompleteHandle; // shipping +0xAB8
	FDelegateHandle MothershipLoginFlowCompleteHandle; // shipping +0xAC0
	UPROPERTY()
	TObjectPtr<UGrabConfig> activeGrabConfig; // 0x09B0
	FDelegateHandle MothershipTokenRequestHandle; // shipping +0xAD0 (only ever removed, never assigned, in shipping)
	uint8 CachedDeviceType = 200; // shipping +0xAD8 (200 = not queried yet; Tick fills it from the OculusXR device type)
	uint8 Pad_0AD9[0x7] = {};
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> InputEnableSpectator; // 0x09C8
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString PresenceString; // 0x09D0
	FString VivoxParticipantId; // shipping +0xAF8
	FVRControllerState ControllerState; // shipping +0xB08 (size 0x110)
	uint8 Pad_0C18[0x8] = {};
	TArray<IVRControllerStateListener*> ControllerStateListeners; // shipping +0xC20 (owned; deleted in EndPlay)
	UPROPERTY(BlueprintAssignable)
	FA2OnClientSetStationDashboardRoles OnClientSetStationDashboardRoles; // 0x0B48
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> vrRoot; // 0x0B88
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UCameraComponent> vrCamera; // 0x0B90
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> vrOffset; // 0x0B98
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UMotionControllerComponent> leftMotionController; // 0x0BA0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UMotionControllerComponent> rightMotionController; // 0x0BA8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2OnlineCommunicationsComponent> onlineCommunicationsComponent; // 0x0BB0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UServerSwitcherComponent> serverSwitcherComponent; // 0x0BB8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputMappingContext> InputMappingAllInputs; // 0x0BC0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputMappingContext> InputMappingAndroid; // 0x0BC8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputMappingContext> InputMappingWindowsNoVR; // 0x0BD0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputMappingContext> InputMappingThumbstickTurn; // 0x0BD8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputMappingContext> InputMappingArcade; // 0x0BE0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TArray<TObjectPtr<UInputMappingContext>> imGuiDebugKeyboardMappings; // 0x0BE8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputLeftThumbsUp; // 0x0BF8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> InputLeftThumbstickPress; // 0x0C00
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> InputLeftThumbstick; // 0x0C08
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputRightThumbsUp; // 0x0C10
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> InputRightThumbstickPress; // 0x0C18
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> InputRightThumbstick; // 0x0C20
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputLeftPoint; // 0x0C28
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputRightPoint; // 0x0C30
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputATouch; // 0x0C38
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputBTouch; // 0x0C40
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputXTouch; // 0x0C48
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputYTouch; // 0x0C50
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputToggleDebugCam; // 0x0C58
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputSpawnTestBall; // 0x0C60
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputToggleLevelEditor; // 0x0C68
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputLeftThruster; // 0x0C70
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputRightThruster; // 0x0C78
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputBigBooster; // 0x0C80
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputLeftTrig; // 0x0C88
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputRightTrig; // 0x0C90
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputLeftGrip; // 0x0C98
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputRightGrip; // 0x0CA0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputLeftBrake; // 0x0CA8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputRightBrake; // 0x0CB0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputArcadeStickAnalog; // 0x0CB8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputArcadeButtonO; // 0x0CC0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputArcadeButtonX; // 0x0CC8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputButtonMenu; // 0x0CD0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputTurn; // 0x0CD8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputTurnLeftHand; // 0x0CE0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputLeftStun; // 0x0CE8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputRightStun; // 0x0CF0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> debug; // 0x0CF8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputGodVoice; // 0x0D00
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputPushToTalk; // 0x0D08
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputToggleImgui; // 0x0D10
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputSaveInstantReplay; // 0x0D18
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UInputAction> ShowDebugWindow; // 0x0D20
	FVector PreviousHeadLocation = FVector::ZeroVector; // shipping +0x9C8 (head location of the previous Tick; used for the vrRoot recentering delta)
	TArray<FVRUnpredictedHistoryPoint> LeftHandUnpredictedHistory;  // shipping +0x9E0
	TArray<FVRUnpredictedHistoryPoint> RightHandUnpredictedHistory; // shipping +0x9F0
	int32 UnpredictedHistoryIndex = 0; // shipping +0xA00 (index into the two history ring buffers at +0x9E0/+0x9F0)
	UPROPERTY(BlueprintAssignable)
	FA2OnThrustersStateChanged OnThrustersStateChanged; // 0x0D28

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	AVRPlayerController();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void CalcCamera(float DeltaTime, struct FMinimalViewInfo& OutResult) override;
	virtual void OnPossess(APawn* InPawn) override;
	virtual void Tick(float DeltaSeconds) override;

	/** Non-reflected state (offsets from the shipping binary). */
	bool bThrustersOn = false; // shipping +0xC40
	uint8 Pad_0C41[0x7] = {};

	/** shipping: global bool at 0x149C5D2C0[22284] written by Client_SetDevInputsEnabled */
	static bool bDevInputsEnabled;

	/** 0x1455d3e10 ("THROW:" logs, VRPlayerController.cpp:1533-1582). Averages the hand's unpredicted-history samples newer than
	 *  (latest timestamp - TimeFromPast): angular velocity plain average, linear velocity = direction of the (optionally dampened)
	 *  average scaled to the largest sample speed. Outputs are zeroed first. Callers: AVRPawn IsHandPaddling/IsHandCarving/
	 *  IsHandMovingAlongSurface (0.002f, bApplyDampening false), UGrabComponent 0x1454a8f10[22284] (throw on release). */
	void GetThrowVelocity(double TimeFromPast, bool bLeftHand, bool bApplyDampening, FVector& OutLinearVelocity, FVector& OutAngularVelocity);

	/** 0x145510350[22284]: finite difference of the two newest unpredicted-history samples of one hand
	 *  ((newest - previous) velocities / dt); ZeroVector for both when dt <= 1e-8 or either timestamp <= 0.
	 *  Callers: AVRPawn IsHandPaddling, IsHandMovingAlongSurface. */
	void GetHandAcceleration(bool bLeftHand, FVector& OutLinearAcceleration, FVector& OutAngularAcceleration);

protected:
	/** 0x145510F50[22284]: bound to UA2AuthSubsystem::OnEOSLoginFlowComplete */
	void HandleEOSLoginFlowComplete(bool bWasSuccess, const FString& Error);
	/** 0x145511070[22284]: bound to UA2AuthSubsystem::OnMothershipLoginFlowComplete */
	void HandleMothershipLoginFlowComplete(bool bWasSuccess, const FString& Error);
	/** 0x145511BA0[22284]: body of Client_RequestMothershipToken; re-binds itself to OnMothershipLoginFlowComplete when not logged in yet */
	void HandleMothershipTokenRequest(bool bWasSuccess, const FString& Error);
	/** 0x145510030[22284]: "Focusing game window" (VRPlayerController.cpp:324) */
	void FocusGameWindow();

	/** binary vtable slot 455 (0x145512290[22284]); the decomp header calls it CleanupGameViewport (layout shifted by +5). */
	virtual void SetupInputComponent() override;
	/** 0x1455d4bd0: picks the grab config for the detected Oculus device type ("Found oculus headset type!", VRPlayerController.cpp:1854). */
	void SelectGrabConfigForDevice();
	/** 0x1455d7f70: samples the motion-controller tracking for one hand into History[UnpredictedHistoryIndex]. */
	void UpdateUnpredictedHistory(TArray<FVRUnpredictedHistoryPoint>& History, bool bLeftHand);

public:
	/** shipping 0x14550e790[22284] (called by AVRPawn::OnProperLocalBegin 0x1455b9e40): sends the station-dashboard client key
	 *  (GA2StationDashboardClientKey) to the server through Server_LoginToStationDashboard. */
	void LoginToStationDashboardFromClient();
protected:
	/** 0x1455119A0[22284]: response of the station-dashboard LoginWithKey request made by Server_LoginToStationDashboard (VRPlayerController.cpp:1896). */
	void LoginWithKeyResponseHandler(FLoginServerResponse Response);

	/** 0x145510C40[22284]: response of A2StationDashboardClient::GetUserRoles; sets the entity role color, dev inputs (Admin) and replicated roles. */
	void GetUserRolesResponseHandler(TArray<FRoleResponse> Roles);

	/** Target of the 2 s one-shot timer set in BeginPlay. Its shipping body is empty (folded into a shared empty function), so the
	 *  original name is unknown. */
	void BeginPlayTimerCallback();

	/** 0x1455d3090: bound to InputEnableSpectator (Triggered); also called from BeginPlay. */
	void EnableSpectatorMode();

	// EnhancedInput handlers bound in SetupInputComponent (FEnhancedInputActionHandlerValueSignature).
	void OnLeftThumbsUpStarted(const FInputActionValue& Value);     // 0x1455117A0[22284]
	void OnLeftThumbsUpCompleted(const FInputActionValue& Value);   // 0x145511990[22284]
	void OnRightThumbsUpStarted(const FInputActionValue& Value);    // 0x145511CE0[22284]
	void OnRightThumbsUpCompleted(const FInputActionValue& Value);  // 0x145511ED0[22284]
	void OnLeftPointStarted(const FInputActionValue& Value);        // 0x145511790[22284]
	void OnLeftPointCompleted(const FInputActionValue& Value);      // 0x145511980[22284]
	void OnRightPointStarted(const FInputActionValue& Value);       // 0x145511CD0[22284]
	void OnRightPointCompleted(const FInputActionValue& Value);     // 0x145511EC0[22284]
	void OnATouchStarted(const FInputActionValue& Value);           // 0x14550E770[22284]
	void OnATouchCompleted(const FInputActionValue& Value);         // 0x14550E780[22284]
	void OnBTouchStarted(const FInputActionValue& Value);           // 0x14550E830[22284]
	void OnBTouchCompleted(const FInputActionValue& Value);         // 0x14550E840[22284]
	void OnXTouchStarted(const FInputActionValue& Value);           // 0x145515130[22284]
	void OnXTouchCompleted(const FInputActionValue& Value);         // 0x145515140[22284]
	void OnYTouchStarted(const FInputActionValue& Value);           // 0x145515150[22284]
	void OnYTouchCompleted(const FInputActionValue& Value);         // 0x145515160[22284]
	void OnLeftThrusterStarted(const FInputActionValue& Value);     // 0x145511810[22284]
	void OnLeftThrusterCompleted(const FInputActionValue& Value);   // 0x145511890[22284]
	void OnRightThrusterStarted(const FInputActionValue& Value);    // 0x145511D50[22284]
	void OnRightThrusterCompleted(const FInputActionValue& Value);  // 0x145511DD0[22284]
	void OnBigBoosterStarted(const FInputActionValue& Value);       // 0x14550F0F0[22284]
	void OnBigBoosterCompleted(const FInputActionValue& Value);     // 0x14550F100[22284]
	void OnBrakeStarted(const FInputActionValue& Value);            // 0x14550F110[22284]
	void OnBrakeCompleted(const FInputActionValue& Value);          // 0x14550F120[22284]
	void OnLeftTriggerTriggered(const FInputActionValue& Value);    // 0x145511920[22284]
	void OnLeftTriggerCompleted(const FInputActionValue& Value);    // 0x145511960[22284]
	void OnRightTriggerTriggered(const FInputActionValue& Value);   // 0x145511E60[22284]
	void OnRightTriggerCompleted(const FInputActionValue& Value);   // 0x145511EA0[22284]
	void OnLeftGripTriggered(const FInputActionValue& Value);       // 0x1455117B0[22284]
	void OnLeftGripCompleted(const FInputActionValue& Value);       // 0x1455117F0[22284]
	void OnRightGripTriggered(const FInputActionValue& Value);      // 0x145511CF0[22284]
	void OnRightGripCompleted(const FInputActionValue& Value);      // 0x145511D30[22284]
	void OnTurnTriggered(const FInputActionValue& Value);           // 0x145514AB0[22284]
	void OnTurnCompleted(const FInputActionValue& Value);           // 0x145514B20[22284]
	void OnTurnLeftHandTriggered(const FInputActionValue& Value);   // 0x145514AE0[22284]
	void OnTurnLeftHandCompleted(const FInputActionValue& Value);   // 0x145514B10[22284]

public:

	UFUNCTION(Client, Reliable)
	void Client_OwningConnectionInteraction(UObject* Object, const uint8 Argument); // thunk 0x1453d3970
	UFUNCTION(Client, Reliable)
	void Client_RequestMothershipToken(); // thunk 0x1453d3a40
	UFUNCTION(Client, Reliable)
	void Client_SetDevInputsEnabled(bool bEnable); // thunk 0x1453d3a60
	UFUNCTION(Client, Reliable)
	void Client_SetRoles(const TArray<FFleetPermEnum>& FleetPermissions); // thunk 0x1453d3af0
	UFUNCTION()
	FVector GetCameraForwardVector() const; // thunk 0x1453d3b90
	UFUNCTION(BlueprintPure, Category="A2")
	bool GetThrustersOn() const; // thunk 0x1453d3be0
	UFUNCTION(BlueprintPure, Category="A2")
	bool HasStationDashboardPermission(const EStationDashboardPermission& Permission, const bool IgnoreAdmin, const bool bRequireGlobalPermission) const; // thunk 0x1453d3c00
	// 0x1454c3e00 (all five callers are in this class): the first entry granting Permission (or Admin unless IgnoreAdmin) decides; a
	// global entry (FleetId None) always passes, a fleet entry only for the current fleet, and bRequireGlobalPermission accepts global entries only.
	static bool HasFleetPermission(const TArray<FFleetPermEnum>& Permissions, const EStationDashboardPermission& Permission, bool IgnoreAdmin, bool bRequireGlobalPermission);
	UFUNCTION()
	void OnLevelEditorRolePossiblySet(); // thunk 0x1453d3ea0
	UFUNCTION()
	void OnRep_MothershipId(); // thunk 0x1453d3ec0
	UFUNCTION(BlueprintCallable, Category="A2")
	void OverrideGrabConfigThrowHistoryMaxTime(float time); // thunk 0x1453d3ee0
	UFUNCTION(Server, Reliable)
	void Server_LoginToStationDashboard(const FString& ClientAPIKey); // thunk 0x1453d3f70
	UFUNCTION(Server, Reliable)
	void Server_OwningConnectionInteraction(UObject* Object, const uint8 Argument); // thunk 0x1453d4010
	UFUNCTION(Server, Reliable)
	void Server_SetVivoxParticipantID(const FString& ParticipantID); // thunk 0x1453d40e0
	UFUNCTION(Server, Reliable)
	void Server_ValidateMothershipToken(const FString& NewMothershipId, const FString& NewMothershipToken); // thunk 0x1453d4180
	UFUNCTION(Server, Reliable)
	void Server_VerifyLoginToken(const FString& InMothershipId, const FString& InMothershipToken); // thunk 0x1453d4280
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetArcadeControlsEnabled(const bool bEnabled) const; // thunk 0x1453d4380
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetPlayerScale(float newScale); // thunk 0x1453d4410
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetThumbstickTurnEnabled(const bool bEnabled); // thunk 0x1453d4490
	float PlayerScale = 0.f; // shipping +0x970 (non-reflected; SetPlayerScale 0x1455d69f0). Name INFERRED.
	bool bHasReceivedRoles = false; // shipping +0x928 (non-reflected; set by Client_SetRoles 0x1455d2690, cleared by OnLevelEditorRolePossiblySet). Name INFERRED.
};
