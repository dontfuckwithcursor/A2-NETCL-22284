// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145417960): owned function CHANGED since CL 22284 (0x145379770); re-reconstruct from the 31419 binary
// NOTE: addr-audit 2026-12-05: Hex-Rays data refs re-resolved against the exe (+0x10 selector-base fix applied).
// NOTE: done: SetupInputComponent (vtable 0x145417960). Binary has 5 more APlayerController slots than stock, so the "slot 455 CleanupGameViewport"
// NOTE: label is really stock slot 450 SetupInputComponent; its body confirms it (parent call, then the Enhanced Input mapping and BindAction).
// NOTE: Findings: 0x143d284b0 = APlayerController::SetShowMouseCursor; 0x144836b20 = ULocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>.
// NOTE: OnToggleDebugCam 0x1453f3f00 toggles through the cheat manager. The ctor only sets vtables.
// NOTE: uncertain: interface vtable +0x90/+0x98 read as ClearAllMappings/AddMappingContext (two adjacent calls; the second takes context, priority, options).
#include "AA2DebugCameraController.h"
#include "GameFramework/CheatManager.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "InputAction.h"

void AA2DebugCameraController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	InputSubsystem->ClearAllMappings();
	FModifyContextOptions Options;
	Options.bIgnoreAllPressedKeysUntilRelease = true;
	Options.bForceImmediately = false;
	Options.bNotifyUserSettings = false;
	InputSubsystem->AddMappingContext(inputMapping, 0, Options);

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent);
	EnhancedInput->BindAction(inputToggleDebugCam, ETriggerEvent::Triggered, this, &AA2DebugCameraController::OnToggleDebugCam);

	SetShowMouseCursor(true);
}

void AA2DebugCameraController::OnToggleDebugCam(const FInputActionValue& Value)
{
	// 0x1453f3f00: the cheat manager (+0x400) toggles the debug camera when it belongs to a debug camera controller
	if (CheatManager != nullptr && CheatManager->GetOuter() != nullptr && CheatManager->GetOuter()->IsA<ADebugCameraController>())
	{
		CheatManager->ToggleDebugCamera(); // UCheatManager vtable +0x378
		FlushPressedKeys();                // APlayerController slot 433 (PlayerInput +0x410)
	}
}
