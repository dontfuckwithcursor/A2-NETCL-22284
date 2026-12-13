// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1447304e0): owned function CHANGED since CL 22284 (0x1446a2ec0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14471f2b0): owned function CHANGED since CL 22284 (0x1446a30b0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447bc180): owned function CHANGED since CL 22284 (0x1446d1270); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446d62e0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447bb0e0): owned function CHANGED since CL 22284 (0x1446e0a10); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446f6670); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: vtable sweep: Initialize (slot 88, 0x1447bb0e0) and Deinitialize (slot 89, 0x1447bc180 -> 0x1446f6670[22284]) are the sandbox engine
// NOTE:   service (cloud) credential handling; both are left to the user's Mothership backend work (see the TODOs).
#include "USandboxCloud.h"

// slot 88, 0x1447bb0e0
void USandboxCloud::Initialize(FSubsystemCollectionBase& Collection)
{
	// TODO(mothership 0x1447bb0e0 / 0x1447d9db0 / 0x1446d62e0[22284]): shipping first loads the service credentials (0x1447d9db0) into
	//   KeyID / SecretKey / SessionKey: env SANDBOX_ENGINE_SERVICE_ACCESS_KEY_ID + SANDBOX_ENGINE_SERVICE_SECRET_ACCESS_KEY, else the command
	//   line "SandboxEngineServiceAccessKeyID=" / "SandboxEngineServiceSecretAccessKey=" / "SandboxEngineServiceSecretSessionKey=", else
	//   [Credentials] KeyID / SecretKey / SessionKey of <dir>/Config/AwsCredentials.ini (LogSandboxCloud 0x149d25b78: 0x14811a818 /
	//   0x14811a940 Error, 0x14811aa20 Warning). On success it sends an AWS SigV4-signed (0x1446d62e0[22284], service "sts", region us-east-2,
	//   signed header "host:sts.us-east-2.amazonaws.com", timestamp UtcNow) HTTP POST to
	//   "https://sts.us-east-2.amazonaws.com?Action=GetCallerIdentity&Version=2011-06-15" (canonical path
	//   "/?Action=GetCallerIdentity&Version=2011-06-15", empty payload), each signed header split at ':' into SetHeader, with
	//   OnProcessRequestComplete bound to this (delegate vtable 0x14804f568[22284]).
}

// slot 89, 0x1446f6670[22284]
void USandboxCloud::Deinitialize()
{
	// TODO(mothership 0x1446f6670[22284]): shipping writes the credentials back with a temporary FConfigCacheIni (ctor 0x1410bc7c0):
	//   [Credentials] KeyID (+0x78), SecretKey (+0x88) and, when set, SessionKey (+0x98) into <dir>/Config/AwsCredentials.ini (dir 0x1411236a0,
	//   only when 0x1410d1980 is true), then flushes it.
}

// ctor 0x14471f2b0 (shipping; UWorldSubsystem() first)
USandboxCloud::USandboxCloud()
{
	// NOTE: shipping initializes four non-reflected FStrings that this class does not model (its KeyID / SecretKey sit at +0x78 / +0x88):
	//   +0x30 = "a2-sandboxprojects" (bucket), +0x40 = "us-east-2" (region),
	//   +0x50 and +0x60 = "https://" + bucket + ".s3." + region + ".amazonaws.com/" (both built the same way).
}
