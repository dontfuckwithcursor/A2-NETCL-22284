// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Pawn.h"
#include "NetVarRef.h"
#include "USpectatorCamera.h"
#include "ASpectatorCameraManagerPawn.generated.h"

class APlayerController;
class APlayerRenderer;
class UA2GameUserSettings;
class UA2GravityComponent;
class UA2PlayerModerationComponent;
class UA2SpectatorEntity;
class UAxMothershipTransactionComponent;
class UCameraLoader;
class UInputAction;
class UInputMappingContext;
class ULuauCameraPlugin;
class ULuauInputPlugin;
class ULuauScriptRunner;
class USpectatorCamera;

// 0x1454c6750[22284]: the spectator "code LODs" toggle (cvars, character LODs, primitive draw distances, inclusion/exclusion volumes).
A2_API void SetSpectatorCodeLODs(UWorld* World, bool bEnable);
// 0x1455aaed0: arms the pending flag and re-applies SetSpectatorCodeLODs(World, bEnable) 5 s later (SpectatorManager provides the world).
A2_API void ScheduleSpectatorCodeLODs(UObject* SpectatorManager, bool bEnable);

// shipping size 0x560
UCLASS(Blueprintable, BlueprintType, Config=Game)
class A2_API ASpectatorCameraManagerPawn : public APawn
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FCameraModeChangedEvent, const FTransition&, Transition);
	UPROPERTY()
	TObjectPtr<UA2GameUserSettings> GameUserSettings; // 0x04A0
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UA2PlayerModerationComponent> PlayerModerationComponent; // 0x04A8
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UAxMothershipTransactionComponent> MothershipTransactionComponent; // 0x04B0
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<ULuauScriptRunner> scriptRunner; // 0x04B8
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<ULuauCameraPlugin> cameraPlugin; // 0x04C0
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UCameraLoader> cameraLoader; // 0x04C8
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<ULuauInputPlugin> inputPlugin; // 0x04D0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2GravityComponent> gravityComponent; // 0x04D8
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UA2SpectatorEntity> Entity; // 0x04E0
	UPROPERTY(Instanced)
	TObjectPtr<USpectatorCamera> activeCamera; // 0x04E8
	UPROPERTY(BlueprintAssignable)
	FCameraModeChangedEvent onCameraModeChanged; // 0x0510
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputMappingContext> spectatorInputMapping; // 0x0520
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputExitSpectator; // 0x0528
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputToggleSpectatorUI; // 0x0530
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputToggleCustomSpectatorUI; // 0x0538
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputEnableGodVoice; // 0x0540
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputDisableGodVoice; // 0x0548
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputEnableMic; // 0x0550
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputDisableMic; // 0x0558

	UFUNCTION()
	void HidePlayerHead(APlayerRenderer* PlayerRenderer, const bool bHideHead); // thunk 0x145397600
	UFUNCTION(Server, Reliable)
	void Server_ExitSpectator(APlayerController* PlayerController); // thunk 0x145397d90
	UFUNCTION()
	void SetHideNearestHead(bool Value); // thunk 0x145398460

	ASpectatorCameraManagerPawn();                                           // 0x14551f4a0
	virtual void BeginPlay() override;                                       // 0x1455257e0
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // 0x14552b7e0
	virtual void Tick(float DeltaSeconds) override;                          // 0x145552320 (0x1454cc8a0[22284])
	virtual void PossessedBy(AController* NewController) override;           // 0x1454bc600[22284]
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override; // 0x1454c9c20[22284]

	// shipping +0x320..+0x47F (non-reflected, between APawn and the NetVars handle). Names INFERRED.
	bool bFirstTickDone = false;          // +0x320 Tick 0x1454cc8a0[22284] runs InitializeSpectator once while clear
	bool bIsLocalSpectator = false;       // +0x321 InitializeSpectator(IsLocallyControlled()); the camera follow runs only while set
	FString ActiveCameraName;             // +0x328 SetActiveCamera 0x1454cbde0[22284]
	TOptional<USpectatorCamera::FFollowTransition> Transition; // +0x340 (IsSet +0x3B0) the camera-switch blend
	FVector PreviousLocation = FVector::ZeroVector;  // +0x3C0
	FQuat PreviousRotation = FQuat::Identity;        // +0x3E0
	FVector CurrentLocation = FVector::ZeroVector;   // +0x400 root location of the last Tick
	FQuat CurrentRotation = FQuat::Identity;         // +0x420
	FVector LinearVelocity = FVector::ZeroVector;    // +0x440 (CurrentLocation - PreviousLocation) / DeltaSeconds
	FQuat AngularVelocity = FQuat(0.0, 0.0, 0.0, 0.0); // +0x460 FQuat((Current * Previous^-1).Rotator()) / DeltaSeconds, component-wise

	// 0x1454c99f0[22284]: first-Tick setup (Entity pawn, controller attach, API server pawn, camera reload for the local spectator). Name INFERRED.
	void InitializeSpectator(bool bLocallyControlled);
	// 0x1454cbde0[22284]: switches activeCamera (+0x4E0) to Camera with a blend of BlendTime seconds (ease control points EaseIn / EaseOut,
	// clamped to [0,1]); World must be non-null. Name INFERRED.
	void SetActiveCamera(USpectatorCamera* Camera, FString Name, float BlendTime, float EaseIn, float EaseOut, UWorld* World);

	// shipping +0x480..+0x49F (non-reflected): the BeginPlay NetVars subscription (registry +0x480, id +0x488, debug name +0x490), released
	// by EndPlay 0x1454a9dc0[22284] unless the reason is Quit.
	FNetVarSubscriptionHandle NetVarsSubscription;
	bool bFlag4A0 = false;               // CL 22284 +0x4A0 (allowSpectatorVoip); gone in CL 31419 (+0x4A0 is GameUserSettings). Kept for the stubbed HandleEnableMic reference.
	bool bHideNearestHead = false;       // shipping +0x4F0 (non-reflected; SetHideNearestHead 0x14554d090)
	APlayerRenderer* HiddenHeadEntity = nullptr; // shipping +0x4F8 (non-reflected; the renderer found by FindNearestPlayerRenderer)
	TArray<FName> EmptyItemSlots;        // shipping +0x500 (non-reflected, new in CL 31419; name INFERRED): 24 NAME_None item ids, set in BeginPlay; applied to a
	                                     // renderer to clear its wearables (SetRendererHiddenForSpectator)

	// 0x14552d090: the APlayerRenderer (TActorIterator) whose head component (+0x388) is closest to this pawn's root. Name INFERRED.
	APlayerRenderer* FindNearestPlayerRenderer() const;
	// 0x145531690 (CL 31419; name INFERRED): hides (bHide) or restores the renderer's head, wearables and name tag for this spectator.
	void SetRendererHiddenForSpectator(APlayerRenderer* Renderer, bool bHide);

	// 0x14549e340[22284], no CL 31419 counterpart (the 31419 BeginPlay has no config.spectator subscription): NetVars config.spectator subscription callback (bFlag4A0 = allowSpectatorVoip; local spectators without it are muted).
	void OnSpectatorConfigChanged();
	// Enhanced-input handlers bound by SetupPlayerInputComponent 0x1454c9c20[22284].
	void HandleExitSpectatorInput();      // folded empty function 0x140faad80
	void HandleToggleSpectatorUI();       // 0x1454d1110[22284]
	void HandleToggleCustomSpectatorUI(); // 0x1454d10a0[22284]
	void HandleEnableMic();               // 0x1454a9a70[22284]
	void HandleDisableMic();              // 0x1454a7cb0[22284]
	void HandleEnableGodVoice();          // 0x1454a9a20[22284]
	void HandleDisableGodVoice();         // 0x1454a7c60[22284]
};
