#include "UAxVOIPSubsystem.h"

// native thunk 0x1452195d0
void UAxVOIPSubsystem::MuteInput(const bool bMute)
{
	// TODO: reconstruct from IDA
}

// 0x145214fe0: Vivox client (+0x260) -> AudioOutputDevices (vt+0x30) -> SetMuted (vt+0x58). The Vivox SDK is a stand-in here
// (CODE_DEVIATIONS D-31419-STANDIN-PLUGINS), so there is no client to call.
void UAxVOIPSubsystem::MuteOutput(const bool bMute)
{
}

