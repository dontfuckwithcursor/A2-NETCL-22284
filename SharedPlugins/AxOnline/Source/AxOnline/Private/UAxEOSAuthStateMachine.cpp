// @wip (CL 31419: CL 22284 UA2EOSAuthStateMachine carried, renamed UAxEOSAuthStateMachine and moved to AxOnline; not yet verified against the 31419 binary)
// CL 22284 marker was: @reconstructed
// NOTE: No UFUNCTIONs. Overrides are NOT reconstructed because the auth state-machine framework (the state objects and the
// NOTE:   UAxAuthStateMachine fields at +0x48..+0x78) isn't declared yet; Initialize/Deinitialize would need it.
// NOTE: Findings (real behaviour, for whoever reconstructs UAxAuthStateMachine):
// NOTE:   ctor 0x14520a6b0: inline base ctor 0x14520b610, zeroes +0x80..+0xC8.
// NOTE:   slot 88 Initialize 0x145212520 (no Super call): builds 4 TSharedPtr states, each owning a back-pointer to this,
// NOTE:     appends each to the TArray<TSharedPtr<State>> at +0xC0, and links them start -> ... -> final:
// NOTE:       "EOS Auth Start" (0x14520ae30, vtable 0x14849a4a0) -> "EOS Meta Get Logged In User" (0x14520abf0)
// NOTE:       -> "EOS Meta Get Nonce" (0x14520ad10) -> "EOS Meta Auth Final Login" (0x14520aad0);
// NOTE:     the last three states' +0x18/+0x20 link points back at the "Get Logged In User" state (retry/fallback edge).
// NOTE:     Then the start state is stored as both current (+0x58/+0x60) and initial (+0x48/+0x50), and the machine name
// NOTE:     FString at +0x68 = "EOS Auth State Machine".
// NOTE:   slot 89 Deinitialize 0x1452102d0 (no Super call): releases every TSharedPtr in +0xC0 and empties the array.
// NOTE: This is the login flow only (Meta user -> nonce -> EOS login); nothing here is an entitlement check.
#include "UAxEOSAuthStateMachine.h"
