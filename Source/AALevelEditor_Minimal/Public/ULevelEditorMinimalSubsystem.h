// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AALevelEditor_MinimalTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "ULevelEditorMinimalSubsystem.generated.h"

class ALevelEditorPawn;
class APawn;
class ULevelEditorConfiguration;

// shipping size 0x138
UCLASS(Blueprintable, BlueprintType)
class AALEVELEDITOR_MINIMAL_API ULevelEditorMinimalSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	// Non-reflected native multicast delegates (shipping +0x30..+0x88, before the UPROPERTYs). None is bound in shipping C++;
	// the broadcasts are in ALevelEditorPawn. Names are inferred from those broadcast sites.
	// +0x30: only constructed/destroyed (ctor 0x145306410, dtor 0x145306510); no broadcast or bind exists in shipping, so the
	// signature cannot be observed. Declared as a simple multicast delegate for the layout.
	FSimpleMulticastDelegate OnDelegate30; // shipping +0x30
	// +0x48: Broadcast() in ALevelEditorPawn::SetupPlayerInputComponent 0x14530c920 (0x1452d8194[22284]), once the local input is set up.
	FSimpleMulticastDelegate OnLevelEditorInputSetup; // shipping +0x48
	// +0x60: inlined Broadcast(static_cast<I*>(EditorPawn)) in ALevelEditorPawn 0x14530b4f0, when the pawn first enters.
	// The parameter is ALevelEditorPawn's native (non-UINTERFACE) base at +0x320 (vtable 0x148519848, see the NOTE in ULevelEditorMinimalSubsystem.cpp),
	//   which is not declared (it would change ALevelEditorPawn's reflected layout); APawn* stands in for the pointer parameter.
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnLevelEditorPawnStarted, APawn*);
	FOnLevelEditorPawnStarted OnLevelEditorPawnStarted; // shipping +0x60
	// +0x78: Broadcast() in ALevelEditorPawn::EndPlay 0x14530aa80 (0x1452d7532[22284]), when the pawn had entered.
	FSimpleMulticastDelegate OnLevelEditorPawnEnded; // shipping +0x78

	UPROPERTY()
	TObjectPtr<ULevelEditorConfiguration> MainConfiguration; // 0x0090
	UPROPERTY()
	TMap<TObjectPtr<APawn>, TObjectPtr<ALevelEditorPawn>> PlayersInLevelEditor; // 0x0098
	UPROPERTY()
	TMap<TObjectPtr<ALevelEditorPawn>, TObjectPtr<APawn>> Inverse_PlayersInLevelEditor; // 0x00E8

	// Non-virtual helpers (names inferred from behaviour).
	void RegisterPlayer(APawn* Pawn, ALevelEditorPawn* EditorPawn);   // 0x1452d6b90[22284]
	void UnregisterPawn(APawn* Pawn);                                  // 0x1452d6c40[22284]
	void UnregisterLevelEditorPawn(ALevelEditorPawn* EditorPawn);      // 0x145309250
};
