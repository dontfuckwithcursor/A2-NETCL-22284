// @wip (CL 31419: CL 22284 UA2AuthStateMachine carried, renamed UAxAuthStateMachine and moved to AxOnline; not yet verified against the 31419 binary)
// CL 22284 marker was: @reconstructed
// NOTE: Abstract base. ctor 0x14520b610 zero-inits the framework members (+0x30 completion delegate, +0x48 initial / +0x58 current state,
// NOTE:   +0x68 name, +0x78 finished). ShouldCreateSubsystem returns true; Initialize/Deinitialize are not overridden here.
// NOTE: Slot 78 (approximate name GetFunctionCallspace) forwards to a global object (qword_149A35970), most likely the inherited
// NOTE:   engine implementation.
#include "UAxAuthStateMachine.h"

DEFINE_LOG_CATEGORY_STATIC(LogA2AuthStateMachine, Log, All); // byte 0x149d6ac78

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UAxAuthStateMachine, OnStateMachineComplete) == 0x30, "UAxAuthStateMachine +0x30");
static_assert(STRUCT_OFFSET(UAxAuthStateMachine, InitialState) == 0x48, "UAxAuthStateMachine +0x48");
static_assert(STRUCT_OFFSET(UAxAuthStateMachine, CurrentState) == 0x58, "UAxAuthStateMachine +0x58");
static_assert(STRUCT_OFFSET(UAxAuthStateMachine, MachineName) == 0x68, "UAxAuthStateMachine +0x68");
static_assert(STRUCT_OFFSET(UAxAuthStateMachine, bFinished) == 0x78, "UAxAuthStateMachine +0x78");
static_assert(sizeof(UAxAuthStateMachine) == 0x80, "UAxAuthStateMachine size 0x80");
#endif

// 0x145416800[22284]
void UAxAuthStateMachine::Begin()
{
	if (CurrentState == InitialState)
	{
		if (CurrentState.IsValid())
		{
			UE_LOG(LogA2AuthStateMachine, Log, TEXT("Starting %s"), *MachineName);
			CurrentState->Enter(); // vtable slot 0
			return;
		}
	}
	else if (CurrentState.IsValid())
	{
		UE_LOG(LogA2AuthStateMachine, Error, TEXT("Tried to Begin %s but the state machine was already in-progress. If you intended to rerun a state machine, call Reset first!"), *MachineName);
		return;
	}
	UE_LOG(LogA2AuthStateMachine, Error, TEXT("Tried to Begin %s but the first state was null! This is likely a code bug."), *MachineName);
}

// 0x14543c7f0[22284]
void UAxAuthStateMachine::Reset()
{
	UE_LOG(LogA2AuthStateMachine, Log, TEXT("Resetting %s"), *MachineName);
	CurrentState = InitialState;
	bFinished = false;
}
