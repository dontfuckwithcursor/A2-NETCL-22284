#include "UA2GauntletController.h"
#include "Engine/World.h"

// shipping global 0x149d7c4c8, static initializer 0x140f19ac0 (default verbosity Verbose)
DEFINE_LOG_CATEGORY_STATIC(LogA2Gauntlet, Verbose, All);

// native thunk 0x14531d4b0
void UA2GauntletController::BotCommand(const FString& cmd) const
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14531d570
void UA2GauntletController::GauntletCommand(const FString& cmd)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14531e200
void UA2GauntletController::OnServer(const FString& cmd)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14531eae0
void UA2GauntletController::SetNetVarString(const FString& name, const FString& val) const
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14531ebe0
void UA2GauntletController::Shutdown()
{

	// impl 0x145512a90
	RequestEngineExit(TEXT("Gauntlet Finished")); // 0x141101420
	EndTest(0); // UGauntletTestController 0x144a39e20
	UE_LOG(LogA2Gauntlet, Display, TEXT("A2GauntletController Stopped")); // record 0x1486764a8 (:158)
}

// native thunk 0x14531ec00
void UA2GauntletController::StartCapture()
{

	// impl 0x145512ad0
	UE_LOG(LogA2Gauntlet, Display, TEXT("A2GauntletController StartCapture")); // record 0x1486763a8 (:104)
	UWorld* World = GetWorld(); // vtable +0x188
	FOutputDevice& Ar = *GLog; // 0x14111b6f0
	World->Exec(GetWorld(), *FString("StartFPSChart"), Ar); // 0x1440240e0
}

// native thunk 0x14531ec20
void UA2GauntletController::StopCapture()
{

	// impl 0x1455134c0
	UE_LOG(LogA2Gauntlet, Display, TEXT("A2GauntletController StopCapture")); // record 0x148676428 (:121)
	UWorld* World = GetWorld(); // vtable +0x188
	FOutputDevice& Ar = *GLog; // 0x14111b6f0
	World->Exec(GetWorld(), *FString("StopFPSChart"), Ar); // 0x1440240e0
}

