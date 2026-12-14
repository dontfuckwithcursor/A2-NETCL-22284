// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1452f59c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454aa300); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14554b4d0): cited-game function CHANGED since CL 22284 (0x1454c0dc0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14554e230): cited-game function CHANGED since CL 22284 (0x1454c7cf0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1455022c0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done. Real vtable 0x14862c760: same UWorldSubsystem virtuals as UGrabbableComponentCache's base (no own
// NOTE:   overrides); InternalConstructor 0x14539a520 only default-constructs the array, OriginalPostProcessSettings
// NOTE:   (0x143dd1340 = FPostProcessSettings ctor) and zeroes +0x730. No UFUNCTIONs.
// NOTE: SetSpectatorPostProcessOverrides (0x14554e230, bin3) added. Only the values are saved, they're never restored here; the
// NOTE:   overrides make the camera use its current values. 0x1455d43f0 = AVRPlayerController vrCamera getter (inlined as
// NOTE:   PC->vrCamera); 0x14390b570 = GEngine->GetGameUserSettings(); 0x1430df470 = UGameUserSettings::SetVSyncEnabled.
// NOTE: RestoreSpectatorPostProcessSettings (0x14554b4d0, bin3 #3) added: inverse copy of the same 9 fields (offsets verified).
// NOTE: TakeOwnership (0x1454aa300[22284], mc #40, for AVRPawn's Server_AttemptTakeOwnershipOfSpectatorManager): log text via logrec
// NOTE:   (SpectatorManager.cpp:38/45/53, LogTemp); SpawnActorDeferred (0x143aaa9a0 with AlwaysSpawn + MultiplyWithRoot = 0x0101 at
// NOTE:   params +0x30, bDeferConstruction), APlayerState::SetIsSpectator 0x143d7e4d0, UGameplayStatics::FinishSpawningActor 0x1439092f0.
#include "USpectatorManager.h"
#include "USpectatorManagerSettings.h"
#include "ASpectatorCameraManagerPawn.h"
#include "AAxPlayerState.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerState.h"
#include "Kismet/GameplayStatics.h"
#include "AVRPlayerController.h"
#include "Camera/CameraComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/GameUserSettings.h"

// shipping 0x14554e230
void USpectatorManager::SetSpectatorPostProcessOverrides(bool bEnable)
{
	AVRPlayerController* PC = Cast<AVRPlayerController>(GetWorld()->GetFirstPlayerController());
	if (!PC)
	{
		return;
	}
	UCameraComponent* Camera = PC->vrCamera;
	if (!Camera)
	{
		return;
	}

	FPostProcessSettings& PP = Camera->PostProcessSettings;
	UGameUserSettings* UserSettings = nullptr;
	if (bEnable)
	{
		OriginalPostProcessSettings.BloomIntensity = PP.BloomIntensity;
		OriginalPostProcessSettings.BloomThreshold = PP.BloomThreshold;
		OriginalPostProcessSettings.DepthOfFieldFstop = PP.DepthOfFieldFstop;
		OriginalPostProcessSettings.DepthOfFieldFocalDistance = PP.DepthOfFieldFocalDistance;
		OriginalPostProcessSettings.DepthOfFieldSensorWidth = PP.DepthOfFieldSensorWidth;
		OriginalPostProcessSettings.SceneFringeIntensity = PP.SceneFringeIntensity;
		OriginalPostProcessSettings.MotionBlurAmount = PP.MotionBlurAmount;
		OriginalPostProcessSettings.VignetteIntensity = PP.VignetteIntensity;
		OriginalPostProcessSettings.AutoExposureBias = PP.AutoExposureBias;

		PP.bOverride_BloomIntensity = true;
		PP.bOverride_BloomThreshold = true;
		PP.bOverride_DepthOfFieldFocalDistance = true;
		PP.bOverride_DepthOfFieldFstop = true;
		PP.bOverride_DepthOfFieldSensorWidth = true;
		PP.bOverride_SceneFringeIntensity = true;
		PP.bOverride_MotionBlurAmount = true;
		PP.bOverride_VignetteIntensity = true;
		PP.bOverride_AutoExposureBias = true;

		UserSettings = GEngine->GetGameUserSettings();
		UserSettings->SetVSyncEnabled(true);
	}
	else
	{
		PP.bOverride_BloomIntensity = false;
		PP.bOverride_BloomThreshold = false;
		PP.bOverride_DepthOfFieldFocalDistance = false;
		PP.bOverride_DepthOfFieldFstop = false;
		PP.bOverride_DepthOfFieldSensorWidth = false;
		PP.bOverride_SceneFringeIntensity = false;
		PP.bOverride_MotionBlurAmount = false;
		PP.bOverride_VignetteIntensity = false;
		PP.bOverride_AutoExposureBias = false;

		UserSettings = GEngine->GetGameUserSettings();
		UserSettings->SetVSyncEnabled(false);
	}
	UserSettings->ApplySettings(true);
}
// shipping 0x14554b4d0
void USpectatorManager::RestoreSpectatorPostProcessSettings()
{
	AVRPlayerController* PC = Cast<AVRPlayerController>(GetWorld()->GetFirstPlayerController());
	if (!PC)
	{
		return;
	}
	UCameraComponent* Camera = PC->vrCamera;
	if (!Camera)
	{
		return;
	}
	FPostProcessSettings& PP = Camera->PostProcessSettings;
	PP.BloomIntensity = OriginalPostProcessSettings.BloomIntensity;
	PP.BloomThreshold = OriginalPostProcessSettings.BloomThreshold;
	PP.DepthOfFieldFstop = OriginalPostProcessSettings.DepthOfFieldFstop;
	PP.DepthOfFieldFocalDistance = OriginalPostProcessSettings.DepthOfFieldFocalDistance;
	PP.DepthOfFieldSensorWidth = OriginalPostProcessSettings.DepthOfFieldSensorWidth;
	PP.SceneFringeIntensity = OriginalPostProcessSettings.SceneFringeIntensity;
	PP.MotionBlurAmount = OriginalPostProcessSettings.MotionBlurAmount;
	PP.VignetteIntensity = OriginalPostProcessSettings.VignetteIntensity;
	PP.AutoExposureBias = OriginalPostProcessSettings.AutoExposureBias;
}
// shipping 0x1454aa300[22284] (name inferred)
void USpectatorManager::TakeOwnership(APlayerController* PlayerController)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}
// native thunk 0x14539b9f0
bool USpectatorManager::bIsSpectating = false;

// inline in the thunk
bool USpectatorManager::IsSpectating()
{
	return bIsSpectating;
}

// native thunk 0x14539cad0
void USpectatorManager::SetHideSpectators(bool bNewHideSpectators)
{

	// impl 0x14554d200
	if (bHideSpectators != bNewHideSpectators) // +0x40
	{
		bHideSpectators = bNewHideSpectators;
		OnHideSpectatorsChanged.Broadcast(); // +0x48, 0x140feb5b0
	}
}



#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// shipping 0x1454aa300[22284] (name inferred)
void USpectatorManager::TakeOwnership(APlayerController* PlayerController)
{
	if (PlayerController == nullptr || PlayerController->Player == nullptr) // +0x338
	{
		UE_LOG(LogTemp, Log, TEXT("UR A FAILURE")); // off_14856EBB0, SpectatorManager.cpp:38
		return;
	}
	const USpectatorManagerSettings* Settings = GetDefault<USpectatorManagerSettings>(); // CDO +0x110, created on demand (0x141239bd0)
	if (*Settings->SpectatorCameraManagerPawn == nullptr) // +0x38, IsChildOf ASpectatorCameraManagerPawn
	{
		UE_LOG(LogTemp, Error, TEXT("Spectator Camera Manager Pawn was not set")); // off_14856EC38, :45
		return;
	}
	APawn* OldPawn = PlayerController->GetPawn(); // +0x2D8
	if (OldPawn == nullptr)
	{
		UE_LOG(LogTemp, Log, TEXT("UR A FAILURE #2")); // off_14856ECB8, :53
		return;
	}
	// Shipping constructs and fills this one (Owner, Instigator) but spawns through SpawnActorDeferred's own parameters.
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = PlayerController;
	SpawnParams.Instigator = PlayerController->GetInstigator(); // 0x1434fa0e0
	const FTransform SpawnTransform = OldPawn->GetActorTransform(); // RootComponent (+0x1A8) ComponentToWorld, else FTransform::Identity
	ASpectatorCameraManagerPawn* NewPawn = GetWorld()->SpawnActorDeferred<ASpectatorCameraManagerPawn>(Settings->SpectatorCameraManagerPawn,
		SpawnTransform, PlayerController, PlayerController->GetInstigator(), ESpawnActorCollisionHandlingMethod::AlwaysSpawn); // 0x143aaa9a0
	PlayerController->PlayerState->SetIsSpectator(true); // +0x2A0, 0x143d7e4d0 (no null check)
	NewPawn->Controller = PlayerController; // APawn +0x2D0, result used unchecked
	PlayerController->Possess(NewPawn); // 0x14381f5b0
	UGameplayStatics::FinishSpawningActor(NewPawn, SpawnTransform, ESpawnActorScaleMethod::MultiplyWithRoot); // 0x1439092f0 (r8b = 1)
	Cast<AAxPlayerState>(PlayerController->PlayerState)->SetPresenceString(FString(TEXT("Spectator"))); // UHT caller 0x1452F59C0[22284], unchecked
	OldPawn->Destroy(); // AActor::Destroy(false)
}
#endif // CL 22284 reference (stubbed)
