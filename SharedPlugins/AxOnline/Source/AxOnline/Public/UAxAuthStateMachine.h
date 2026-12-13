// @wip (CL 31419: CL 22284 UA2AuthStateMachine carried, renamed UAxAuthStateMachine and moved to AxOnline; not yet verified against the 31419 binary)
// CL 22284 marker was: @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AxOnlineTypes.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UAxAuthStateMachine.generated.h"

/** A state of a UAxAuthStateMachine (heap objects held by TSharedPtr; the subclasses' Initialize builds and links them). Slot 0 is the
 *  state's entry point (Begin 0x145416800[22284] calls it on the initial state); +0x28 is set while the state's async step is running.
 *  Names INFERRED. */
class AXONLINE_API FA2AuthState
{
public:
	virtual void Enter() = 0;     // vtable slot 0
	virtual ~FA2AuthState() {}
	bool bInProgress = false;     // shipping +0x28 (UA2AuthSubsystem::Login refuses to start a machine whose initial state has it set)
};

// shipping size 0x80
UCLASS(Blueprintable, BlueprintType, Abstract)
class AXONLINE_API UAxAuthStateMachine : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	// ---- Non-reflected framework (base ctor 0x14520b610 zero-inits +0x30..+0x78, +0x40 = 2). Names INFERRED. ----
	/** +0x30: broadcast when the machine finishes (bSuccess, Error). UA2AuthSubsystem binds its completion handlers here. */
	TMulticastDelegate<void(bool, const FString&)> OnStateMachineComplete;
	TSharedPtr<FA2AuthState> InitialState; // +0x48
	TSharedPtr<FA2AuthState> CurrentState; // +0x58
	FString MachineName;                   // +0x68 (log name, e.g. "EOS Auth State Machine")
	bool bFinished = false;                // +0x78

	/** 0x145416800[22284]: enters the initial state; logs and does nothing when the machine is not at its initial state or has no state. */
	void Begin();
	/** 0x14543c7f0[22284]: CurrentState = InitialState, bFinished = false. */
	void Reset();
	/** Inlined in UA2AuthSubsystem::Login 0x145432130[22284] (and its platform step 0x145432750[22284]): at the initial state and not in progress. */
	bool CanBegin() const { return CurrentState == InitialState && CurrentState.IsValid() && !CurrentState->bInProgress; }
};
