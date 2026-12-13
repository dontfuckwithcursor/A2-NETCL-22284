// @wip (CL 31419: CL 22284 UA2AMothershipAuthStateMachine carried, renamed UAxMothershipAuthStateMachine and moved to AxOnline; not yet verified against the 31419 binary)
// CL 22284 marker was: @reconstructed
// NOTE: Real vtable 0x14849a940 (ictor 0x14520a750 inlines this ctor after the base ctor 0x14520b610, so vtables.json shows the
// NOTE:   base's). Verified diff vs the base vtable 0x148499e68 (mc #37): slot 0 dtor 0x14520dfa0, slot 88 Initialize 0x145212ba0,
// NOTE:   slot 89 Deinitialize 0x1452102e0, slot 90 0x145209ae0, slot 99 0x143712cd0. (The earlier "no overrides beyond the dtor" was wrong.)
// NOTE: ctor: the base ctor 0x14520b610 owns +0x30..+0x78 (UAxAuthStateMachine members, not this class's); this class's own
// NOTE:   members +0x80..+0x108 are zeroed (18 qwords) in the ictor. Type of those members is unknown until Initialize is read.
// NOTE: Auth code: reconstruct exactly as shipping, never bypass or weaken any check (team rule).
// NOTE: The framework (UAxAuthStateMachine +0x30..+0x78) and the result members read by UA2AuthSubsystem (+0x80 / +0x90 / +0xD0 / +0xE0 /
// NOTE:   +0xF0) are now declared. Initialize 0x145212ba0 builds five states (ctors 0x14520af50 / 0x14520b4f0 / 0x14520b190 / 0x14520b2b0 /
// NOTE:   0x14520b070) and names the machine "Mothership Auth State Machine".
// TODO(mothership 0x145212ba0): Initialize 0x145212ba0 (0x776 bytes), Deinitialize 0x1452102e0, slot 90 0x145209ae0, slot 99 0x143712cd0 and the five
//   state classes (ctors above; Enter = vtable slot 0 of each) talk to the MOTHERSHIP backend through the "MOTHERSHIP" online subsystem
//   (OnlineSubsystemMothership client). Results expected by UA2AuthSubsystem 0x14542b3f0[22284]: +0x80 platform account id, +0x90 display name,
//   +0xD0 Mothership id, +0xE0 Mothership token, +0xF0 player tags; completion = OnStateMachineComplete(bool bSuccess, const FString& Error).
//   State shapes (Enter = vtable slot 0; states 2-5 run a lambda through 0x1454087f0[22284] on the machine (+0x2C weak ptr)):
//     state 1 (vt 0x14849a4a0, Enter 0x145216ca0): resolves the owner and runs 0x14520e4a0 (framework step, no backend call).
//     states 2-4 (vt 0x14849a830 / 0x14849a868 / 0x14849a8a0; lambdas 0x1452188e0 / 0x145218660 / 0x145218770): bind the state's
//       delegate (+0x60) to 0x145211760 / 0x145211a20 / 0x145211d00 and issue OVRPlatform requests 0x14493c9d0 / 0x14493ceb0 /
//       0x14493d000 (UOvrPlatformSubsystem, Meta plugin not in this project: platform user, user proof (nonce) and access token;
//       results land in +0x80 account id / +0xC0 proof).
//     state 5 (vt 0x14849a8d0, lambda 0x145218620 -> 0x14520d260, "Finishing Motherhsip Auth"): OSS = FOnlineSubsystemModule
//       ("OnlineSubsystem") vtable +0x50 GetOnlineSubsystem("MOTHERSHIP") (else Error "Could not get Mothership subsystem--is ...");
//       Identity = OSS vtable +0x80 (GetIdentityInterface; null -> "Could not get Mothership subsystem ID i...");
//       machine +0x60 = Identity vtable +0x70 AddOnLoginCompleteDelegate_Handle(0, <this, 0x145211e70>);
//       Identity vtable +0x68 Login(0, FOnlineAccountCredentials{Type = "RIFT", Id = machine +0x80, Token = machine +0xC0}).
#include "UAxMothershipAuthStateMachine.h"
