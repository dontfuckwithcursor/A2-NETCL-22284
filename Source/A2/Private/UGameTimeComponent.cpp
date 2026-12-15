// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1446b9ff0): cited-game function CHANGED since CL 22284 (0x14463fe20); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446bd840): cited-game function CHANGED since CL 22284 (0x144643f30); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446bdc30): cited-game function CHANGED since CL 22284 (0x1446443b0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14477d6c0): cited-game function CHANGED since CL 22284 (0x1446cb640); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453e7ca0): cited-game function CHANGED since CL 22284 (0x1446cd5e0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447534f0): cited-game function CHANGED since CL 22284 (0x1446e4b00); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144767990): cited-game function CHANGED since CL 22284 (0x1446e56d0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145374ea0): owned function CHANGED since CL 22284 (0x1453223c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145392610); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145398340); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453f9e10): cited-game function CHANGED since CL 22284 (0x1453a07e0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453f9e90): cited-game function CHANGED since CL 22284 (0x1453a08a0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453f9f50): cited-game function CHANGED since CL 22284 (0x1453a0960); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453fa140): cited-game function CHANGED since CL 22284 (0x1453a0b90); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453fb190): cited-game function CHANGED since CL 22284 (0x1453a10f0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453a1160); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453efba0): owned function CHANGED since CL 22284 (0x1453a4580); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453fe670): owned function CHANGED since CL 22284 (0x1453a7380); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453aaae0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14540b4a0): cited-game function CHANGED since CL 22284 (0x1453b2e20); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145412370): owned function CHANGED since CL 22284 (0x1453b8260); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145414b40): cited-game function CHANGED since CL 22284 (0x1453bacb0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145416a30): cited-game function CHANGED since CL 22284 (0x1453c0410); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145418090): cited-game function CHANGED since CL 22284 (0x1453c17b0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145418310): cited-game function CHANGED since CL 22284 (0x1453c1a20); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14541aee0): cited-game function CHANGED since CL 22284 (0x1453c3de0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14541b140): cited-game function CHANGED since CL 22284 (0x1453c3f80); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14541b230): cited-game function CHANGED since CL 22284 (0x1453c4060); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145458600): cited-game function CHANGED since CL 22284 (0x1453c8040); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14541e780): owned function CHANGED since CL 22284 (0x1453c8af0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: done: all 21 UFUNCTIONs (BindLuauClasses is empty in shipping) and the clock helpers 0x1453f9f50 / 0x1453fb190 / 0x1453fb200.
// NOTE: The clock fields (ClockStartedAt, ...) are Luau-replicated: the C++ writes go through the ULuauBehavior property bag by name, and
// NOTE: Server time = GameState->GetServerWorldTimeSeconds() (AGameStateBase slot 228) * 1000, truncated to float as in shipping.
// NOTE: Overrides from the vtable: TickComponent (slot 121) and ULuauBehavior slots 195/199/200/202/203/206.
#include "UGameTimeComponent.h"
#include "NetVarRef.h"
#include "NetworkedVariable.h"
#include "imgui.h"
#include "NetVarStore.h"
#include "Engine/World.h"
#include "GameFramework/GameStateBase.h"

TOptional<float> GReplayServerTimeMs;

// CL 31419 0x1453fb190 first returns the replay playback override (TOptional<float> 0x149d7b2a4 / set flag 0x149d7b2a8, written only by
// UA2ReplaySystem::ApplyFrame 0x145511960); without it the value is the server time below.
double UGameTimeComponent::GetServerTimeMs() const
{
	if (GReplayServerTimeMs.IsSet())
	{
		return GReplayServerTimeMs.GetValue();
	}
	return (float)(GetWorld()->GetGameState()->GetServerWorldTimeSeconds() * 1000.0);
}
double UGameTimeComponent::GetElapsedGameMs() const
{
	if (ClockStartedAt == 0.0)
	{
		return ClockProgress;
	}
	const double Elapsed = GetServerTimeMs() - ClockStartedAt;
	if (ClockPunishment == 0.0)
	{
		return Elapsed + ClockProgress;
	}
	if (Elapsed >= ClockPunishment)
	{
		return (Elapsed - ClockPunishment) + ClockProgress;
	}
	return ClockProgress;
}
double UGameTimeComponent::GetCountdownElapsedMs(float NowMs) const
{
	if (SecondaryStartedAt == 0.0)
	{
		return ClockProgress;
	}
	const float Now = (NowMs == 0.f) ? (float)GetServerTimeMs() : NowMs;
	return (double)Now - SecondaryStartedAt;
}
double UGameTimeComponent::GetGameClockMs(float NowMs) const
{
	const double Elapsed = (NowMs == 0.f) ? GetElapsedGameMs() : (double)NowMs;
	if (IsMainCountdown)
	{
		if (Elapsed > ClockEndLength)
		{
			return ShouldClockBounce ? Elapsed - ClockEndLength : 0.0;
		}
		return ClockEndLength - Elapsed;
	}
	if (ClockEndLength != 0.0 && Elapsed > ClockEndLength)
	{
		return ClockEndLength;
	}
	return Elapsed;
}
void UGameTimeComponent::SetLuauNumber(FName Field, float Value)
{
	SetGameDataNumber(Field, Value); // 0x1446b9ff0 + 0x1446bd840
}
void UGameTimeComponent::SetLuauBool(FName Field, bool Value)
{
	SetGameDataBool(Field, Value); // 0x1446b9ff0 + 0x1446bdc30
}
// native thunk 0x145375130 (empty body)
void UGameTimeComponent::BindLuauClasses(ULuauVM* LuauVM)
{
}

// native thunk 0x145375610, impl 0x1453f9e10
FText UGameTimeComponent::GetCountdownMinutes()
{
	const double Elapsed = GetCountdownElapsedMs();
	double Remaining = SecondaryEndLength;
	if (IsSecondaryCountdown)
	{
		Remaining = (Elapsed > SecondaryEndLength) ? 0.0 : SecondaryEndLength - Elapsed;
	}
	else if (SecondaryEndLength == 0.0 || Elapsed <= SecondaryEndLength)
	{
		Remaining = Elapsed;
	}
	const float Minutes = FMath::Fmod(Remaining * 0.00001666666666666667, 99.0);
	return FText::FromString(FString::Printf(TEXT("%02d"), (int32)Minutes));
}

// native thunk 0x145375660, impl 0x1453f9e90
FText UGameTimeComponent::GetCountdownSeconds()
{
	const double Elapsed = GetCountdownElapsedMs();
	double Remaining = SecondaryEndLength;
	if (IsSecondaryCountdown)
	{
		Remaining = (Elapsed > SecondaryEndLength) ? 0.0 : SecondaryEndLength - Elapsed;
	}
	else if (SecondaryEndLength == 0.0 || Elapsed <= SecondaryEndLength)
	{
		Remaining = Elapsed;
	}
	const float Seconds = FMath::Fmod(Remaining * 0.001, 60.0);
	return FText::FromString(FString::Printf(TEXT("%02d"), (int32)Seconds));
}

// native thunk 0x1453756b0, impl 0x1453fa040
FText UGameTimeComponent::GetGameMinutes()
{
	const float Minutes = FMath::Fmod(GetGameClockMs() * 0.00001666666666666667, 99.0);
	return FText::FromString(FString::Printf(TEXT("%02d"), (int32)Minutes));
}

// native thunk 0x145375700, impl 0x1453fa0c0
FText UGameTimeComponent::GetGameSeconds()
{
	const float Seconds = FMath::Fmod(GetGameClockMs() * 0.001, 60.0);
	return FText::FromString(FString::Printf(TEXT("%02d"), (int32)Seconds));
}

// native thunk 0x145375750, impl 0x1453fa140
FText UGameTimeComponent::GetGameTime()
{
	const double ClockMs = GetGameClockMs();
	const float Minutes = FMath::Fmod(ClockMs * 0.00001666666666666667, 99.0);
	const FString MinutesString = FString::Printf(TEXT("%02d"), (int32)Minutes);
	const float Seconds = FMath::Fmod(ClockMs * 0.001, 60.0);
	const FString SecondsString = FString::Printf(TEXT("%02d"), (int32)Seconds);
	const float Milliseconds = FMath::Fmod(ClockMs, 1000.0);
	const FString MillisecondsString = FString::Printf(TEXT("%03d"), (int32)Milliseconds);
	const FString CentisecondsString = FString::Printf(TEXT("%02d"), FCString::Atoi(*MillisecondsString) / 10);
	return FText::FromString(MinutesString + TEXT(":") + SecondsString + TEXT(".") + CentisecondsString);
}

// native thunk 0x145375a20, impl 0x1453fa840
float UGameTimeComponent::GetMsInGameClock()
{
	return (float)GetGameClockMs();
}

// native thunk 0x145375ac0, impl 0x1453fd5d0
bool UGameTimeComponent::IsCountdownRunning()
{
	if (SecondaryStartedAt == 0.0)
	{
		return false;
	}
	if (SecondaryEndLength == 0.0)
	{
		return true;
	}
	return GetCountdownElapsedMs() < SecondaryEndLength;
}

// native thunk 0x145375bf0, impl 0x145401920
void UGameTimeComponent::LuaSetGameBegun(bool HasBegun)
{
	SetLuauBool(FName("HasGameBegunTemp"), HasBegun);
}

// native thunk 0x145376040, impl 0x14540b4a0
void UGameTimeComponent::PauseTimer()
{
	const double Progress = GetElapsedGameMs();
	SetLuauNumber(FName("ClockStartedAt"), 0.f);
	SetLuauNumber(FName("SecondaryStartedAt"), 0.f);
	SetLuauNumber(FName("ClockPunishment"), 0.f);
	SetLuauNumber(FName("ClockProgress"), (float)Progress);
}

// native thunk 0x145376760, impl 0x145414b40
void UGameTimeComponent::ResetTimer()
{
	SetLuauNumber(FName("ClockStartedAt"), 0.f);
	SetLuauNumber(FName("SecondaryStartedAt"), 0.f);
	SetLuauNumber(FName("ClockPunishment"), 0.f);
	SetLuauNumber(FName("ClockProgress"), 0.f);
}

// native thunk 0x1453768a0, impl 0x145415ad0
void UGameTimeComponent::SetClockBounce(bool HasBegun)
{
	SetLuauBool(FName("ShouldClockBounce"), HasBegun);
}

// native thunk 0x145376c40, impl 0x145416a30
void UGameTimeComponent::SetRoundTime(double ms)
{
	SetLuauNumber(FName("ClockEndLength"), (float)ms);
}

// native thunk 0x145376cc0
void UGameTimeComponent::SetTimer10Min()
{
	SetRoundTime(600000.0);
}

// native thunk 0x145376cf0
void UGameTimeComponent::SetTimer1Min()
{
	SetRoundTime(60000.0);
}

// native thunk 0x145376d20
void UGameTimeComponent::SetTimer5Min()
{
	SetRoundTime(300000.0);
}

// native thunk 0x145376d50
bool UGameTimeComponent::ShouldBeTicking()
{

	// impl 0x145417ea0
	return ClockStartedAt > 0.0 || SecondaryStartedAt > 0.0;
}

// native thunk 0x145376da0, impl 0x145418090
void UGameTimeComponent::SkipCountdown()
{
	SetLuauNumber(FName("ClockStartedAt"), (float)(GetWorld()->GetGameState()->GetServerWorldTimeSeconds() * 1000.0));
	SetLuauNumber(FName("SecondaryStartedAt"), (float)(GetWorld()->GetGameState()->GetServerWorldTimeSeconds() * 1000.0) - SecondaryEndLength);
	SetLuauNumber(FName("ClockPunishment"), 0.f);
	SetLuauNumber(FName("ClockProgress"), (float)GetElapsedGameMs());
}

// native thunk 0x145376de0, impl 0x145418310
void UGameTimeComponent::SkipTimerToEnd()
{
	SetLuauNumber(FName("ClockStartedAt"), (float)(GetWorld()->GetGameState()->GetServerWorldTimeSeconds() * 1000.0));
	SetLuauNumber(FName("SecondaryStartedAt"), 0.f);
	SetLuauNumber(FName("ClockPunishment"), 0.f);
	SetLuauNumber(FName("ClockProgress"), (float)ClockEndLength);
}

// native thunk 0x145376e20, impl 0x14541aee0
void UGameTimeComponent::StartCountdown(double ms)
{
	SetLuauNumber(FName("SecondaryStartedAt"), (float)(GetWorld()->GetGameState()->GetServerWorldTimeSeconds() * 1000.0));
	SetLuauNumber(FName("SecondaryEndLength"), (float)ms);
}

// native thunk 0x145376ea0, impl 0x14541b140
void UGameTimeComponent::StartTimer()
{
	SetLuauNumber(FName("ClockStartedAt"), (float)(GetWorld()->GetGameState()->GetServerWorldTimeSeconds() * 1000.0));
}

// native thunk 0x145376ec0, impl 0x14541b230
void UGameTimeComponent::StartTimerWithCountdown(double ms)
{
	SetLuauNumber(FName("ClockStartedAt"), (float)(GetWorld()->GetGameState()->GetServerWorldTimeSeconds() * 1000.0));
	SetLuauNumber(FName("SecondaryStartedAt"), (float)(GetWorld()->GetGameState()->GetServerWorldTimeSeconds() * 1000.0));
	SetLuauNumber(FName("ClockPunishment"), (float)ms);
	SetLuauNumber(FName("ClockProgress"), (float)GetElapsedGameMs());
	SetLuauNumber(FName("SecondaryEndLength"), (float)ms);
}


// shipping 0x1453a1160[22284]: the countdown (secondary) clock. Counting down: the time left (0 once past the end); counting up: the elapsed
// time, capped at SecondaryEndLength when one is set.
double UGameTimeComponent::GetCountdownClockMs(float NowMs) const
{
	const double Elapsed = (NowMs == 0.f) ? GetCountdownElapsedMs() : (double)NowMs;
	if (!IsSecondaryCountdown)
	{
		if (SecondaryEndLength == 0.0 || Elapsed <= SecondaryEndLength)
		{
			return Elapsed;
		}
		return SecondaryEndLength;
	}
	if (Elapsed <= SecondaryEndLength)
	{
		return SecondaryEndLength - Elapsed;
	}
	return 0.0;
}
// slot 121, 0x14541e780. Super first. Countdown: crossing its end fires OnCountdownEnd once (not on clients); on the authority each new
// countdown second (compared against the previous tick) under one minute fires OnGetCountdownTime. Main clock: while running, each new
// second fires OnGetGameTime (authority); crossing ClockEndLength fires OnTimerStopped once (not on clients). The previous-tick values
// are stored last.
void UGameTimeComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	const double ElapsedGameMs = GetElapsedGameMs(); // 0x1453f9f50
	double CountdownElapsedMs;
	if (SecondaryStartedAt == 0.0) // +0x480
	{
		CountdownElapsedMs = ClockProgress;
	}
	else
	{
		CountdownElapsedMs = GetCountdownElapsedMs(); // (float)(server seconds * 1000) - SecondaryStartedAt, inlined
		if (CountdownElapsedMs > SecondaryEndLength) // +0x498
		{
			if (SecondaryEndLength >= LastCountdownElapsedMs)
			{
				UWorld* World = GetWorld();
				if (World == nullptr || World->GetNetMode() != NM_Client)
				{
					OnCountdownEnd.Broadcast(); // +0x520
				}
			}
		}
		else if (GetOwner() != nullptr && GetOwner()->GetLocalRole() == ROLE_Authority)
		{
			const double PrevSeconds = FMath::Fmod(GetCountdownClockMs((float)LastCountdownElapsedMs) * 0.001, 60.0);
			const double Seconds = FMath::Fmod(GetCountdownClockMs((float)CountdownElapsedMs) * 0.001, 60.0);
			if (FMath::TruncToDouble(Seconds) != FMath::TruncToDouble(PrevSeconds) &&
				FMath::TruncToDouble(Seconds) != (double)StoredSecondaryTimerSecond) // +0x4D0
			{
				// Shipping takes the minutes and seconds of the PREVIOUS tick's clock here.
				const int32 Minutes = (int32)FMath::TruncToDouble(FMath::Fmod(GetCountdownClockMs((float)LastCountdownElapsedMs) * (1.0 / 60000.0), 99.0));
				StoredSecondaryTimerSecond = (int32)FMath::TruncToDouble((double)(60 * Minutes) + PrevSeconds);
				if (Minutes < 1)
				{
					OnGetCountdownTime.Broadcast((double)StoredSecondaryTimerSecond, HasGameBegunTemp); // +0x500
				}
			}
		}
	}

	if (ClockStartedAt != 0.0) // +0x478
	{
		if (ElapsedGameMs <= ClockEndLength) // +0x490
		{
			if (GetOwner() != nullptr && GetOwner()->GetLocalRole() == ROLE_Authority)
			{
				const double PrevSeconds = FMath::Fmod(GetGameClockMs((float)LastElapsedGameMs) * 0.001, 60.0);
				const double Seconds = FMath::Fmod(GetGameClockMs((float)ElapsedGameMs) * 0.001, 60.0);
				// minutes round-trip through "%02d" text and back (swprintf + _wtoi in shipping)
				const double MinutesValue = FMath::Fmod(GetGameClockMs((float)ElapsedGameMs) * (1.0 / 60000.0), 60.0);
				const int32 Minutes = FCString::Atoi(*FString::Printf(TEXT("%02d"), (int32)(float)MinutesValue));
				if (FMath::TruncToDouble(Seconds) != FMath::TruncToDouble(PrevSeconds) &&
					FMath::TruncToDouble(Seconds) != (double)StoredPrimaryTimerSecond) // +0x4D4
				{
					StoredPrimaryTimerSecond = (int32)FMath::TruncToDouble(PrevSeconds);
					OnGetGameTime.Broadcast((double)StoredPrimaryTimerSecond, (double)Minutes); // +0x4E0
				}
			}
		}
		else if (ClockEndLength >= LastElapsedGameMs)
		{
			UWorld* World = GetWorld();
			if (World == nullptr || World->GetNetMode() != NM_Client)
			{
				OnTimerStopped.Broadcast(); // +0x510
			}
		}
	}

	LastElapsedGameMs = ElapsedGameMs;          // +0x4C8
	LastCountdownElapsedMs = CountdownElapsedMs; // +0x4D0

	// CL 31419 0x14541ec2f: a tick disable queued by AScoreboard happens here (vtable +0x3D8 SetComponentTickEnabled(false)).
	if (bQueuedToDisableTick) // +0x478
	{
		SetComponentTickEnabled(false);
		bQueuedToDisableTick = false;
	}
}
// slot 196, 0x1453aaae0[22284] (no Super call). Only with a game state: every clock field is read from game data (numbers arrive as floats);
// the start times are written only when they changed.
void UGameTimeComponent::LuauSlot196_OnGameDataChanged()
{
	if (GetWorld()->GetGameState() == nullptr) // +0x160
	{
		return;
	}
	GetWorld()->GetGameState()->GetServerWorldTimeSeconds(); // result unused in shipping (vtable +0x720)

	auto Leaf = [](const TOptional<FNetVarRef>& Ref) -> FNetworkedVariable*
	{
		const FNetVarId& Id = Ref.GetValue().Id;
		return (Id.Local.PoolSelect == 0 ? Id.StoreData->Records0 : Id.StoreData->Records1).GetData()[Id.Local.Index]->Node;
	};
	auto ReadNumber = [this, &Leaf](const char* Field)
	{
		TOptional<FNetVarRef> Ref = GameDataRef.FindLeaf(FName(Field), false); // +0x288, 0x1446b9ff0
		const float Value = static_cast<FNetworkedNumber*>(Leaf(Ref))->Value;
		Ref.Reset();
		return Value;
	};
	auto ReadBool = [this, &Leaf](const char* Field)
	{
		TOptional<FNetVarRef> Ref = GameDataRef.FindLeaf(FName(Field), false);
		const bool Value = static_cast<FNetworkedBool*>(Leaf(Ref))->Value;
		Ref.Reset();
		return Value;
	};

	const float NewClockStartedAt = ReadNumber("ClockStartedAt");
	const float NewSecondaryStartedAt = ReadNumber("SecondaryStartedAt");
	ClockPunishment = ReadNumber("ClockPunishment");
	ClockProgress = ReadNumber("ClockProgress");
	IsMainCountdown = ReadBool("IsMainCountdown");
	IsSecondaryCountdown = ReadBool("IsSecondaryCountdown");
	ClockEndLength = ReadNumber("ClockEndLength");
	SecondaryEndLength = ReadNumber("SecondaryEndLength");
	ShouldClockBounce = ReadBool("ShouldClockBounce");
	HasGameBegunTemp = ReadBool("HasGameBegunTemp");
	if (NewClockStartedAt != ClockStartedAt)
	{
		ClockStartedAt = NewClockStartedAt;
	}
	if (NewSecondaryStartedAt != SecondaryStartedAt)
	{
		SecondaryStartedAt = NewSecondaryStartedAt;
	}
}
// slot 200, 0x145392610[22284]: Super (0x14477d6c0), then an inlined GetWorld() whose result is discarded.
void UGameTimeComponent::LuauSlot200_BindGameData()
{
	Super::LuauSlot200_BindGameData();
	(void)GetWorld();
}
// slot 201, 0x145398340[22284]: clears the byte at +0x4D8 (bSwapScoreSides), then the base unbind (0x1453e7ca0).
void UGameTimeComponent::LuauSlot201_UnbindNetVars()
{
	bSwapScoreSides = false;
	Super::LuauSlot201_UnbindNetVars();
}
// slot 203, 0x1453efba0: Super (0x1447534f0), then the four replicated clock numbers (0) appended to Properties.
void UGameTimeComponent::LuauSlot203_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties)
{
	Super::LuauSlot203_ApplyDefaults(Defaults, Properties);
	for (const char* Name : { "ClockStartedAt", "SecondaryStartedAt", "ClockPunishment", "ClockProgress" })
	{
		FNetworkedNumber* Node = new FNetworkedNumber(FName(Name), 0.0f); // Malloc 0x48, type 3
		NetVarTrackNumberAllocation(Node);
		const int32 Index = Properties->Children.Add(FNetVarNodePtr(Node));
		Properties->ChildIndices.Add(Node->Name, Index);
	}
}
// slot 204, 0x1453fe670: Super (0x144767990), then the "default__" clock settings.
void UGameTimeComponent::LuauSlot204_BuildDefaults(FNetworkedObject* Defaults)
{
	Super::LuauSlot204_BuildDefaults(Defaults);
	auto AddNode = [Defaults](FNetworkedVariable* Node)
	{
		const int32 Index = Defaults->Children.Add(FNetVarNodePtr(Node));
		Defaults->ChildIndices.Add(Node->Name, Index);
	};
	auto AddBool = [&AddNode](const char* Name, bool Value)
	{
		FNetworkedBool* Node = new FNetworkedBool(FName(Name), Value); // Malloc 0x40, type 2
		NetVarTrackBoolAllocation(Node);
		AddNode(Node);
	};
	auto AddNumber = [&AddNode](const char* Name, float Value)
	{
		FNetworkedNumber* Node = new FNetworkedNumber(FName(Name), Value); // Malloc 0x48, type 3
		NetVarTrackNumberAllocation(Node);
		AddNode(Node);
	};
	AddBool("default__IsMainCountdown", true);
	AddBool("default__IsSecondaryCountdown", true);
	AddNumber("default__ClockEndLength", 0.f);
	AddNumber("default__SecondaryEndLength", 0.f);
	AddBool("default__ShouldClockBounce", true);
	AddBool("default__HasGameBegunTemp", false);
}
// slot 207, 0x145412370: ImGui editors for the clock fields (edits are written straight into game data) and timer buttons.
void UGameTimeComponent::LuauSlot207_DrawImGuiDebug()
{
	double EditClockStartedAt = ClockStartedAt;
	double EditSecondaryStartedAt = SecondaryStartedAt;
	double EditClockPunishment = ClockPunishment;
	double EditClockProgress = ClockProgress;
	bool bEditMainCountdown = IsMainCountdown;
	bool bEditSecondaryCountdown = IsSecondaryCountdown;
	double EditClockEndLength = ClockEndLength;
	double EditSecondaryEndLength = SecondaryEndLength;
	bool bEditClockBounce = ShouldClockBounce;

	if (ImGui::InputDouble("ClockStartedAt", &EditClockStartedAt, 0.0, 0.0, "%.6f", 0))
	{
		SetGameDataNumber(FName("ClockStartedAt"), (float)EditClockStartedAt);
	}
	if (ImGui::InputDouble("SecondaryStartedAt", &EditSecondaryStartedAt, 0.0, 0.0, "%.6f", 0))
	{
		SetGameDataNumber(FName("SecondaryStartedAt"), (float)EditSecondaryStartedAt);
	}
	if (ImGui::InputDouble("ClockPunishment", &EditClockPunishment, 0.0, 0.0, "%.6f", 0))
	{
		SetGameDataNumber(FName("ClockPunishment"), (float)EditClockPunishment);
	}
	if (ImGui::InputDouble("ClockProgress", &EditClockProgress, 0.0, 0.0, "%.6f", 0))
	{
		SetGameDataNumber(FName("ClockProgress"), (float)EditClockProgress);
	}
	if (ImGui::Checkbox("IsMainCountdown", &bEditMainCountdown))
	{
		SetGameDataBool(FName("IsMainCountdown"), bEditMainCountdown);
	}
	if (ImGui::Checkbox("IsSecondaryCountdown", &bEditSecondaryCountdown))
	{
		// Shipping writes the IsMainCountdown edit value here (a copy-paste slip kept as is).
		SetGameDataBool(FName("IsSecondaryCountdown"), bEditMainCountdown);
	}
	if (ImGui::InputDouble("ClockEndLength", &EditClockEndLength, 0.0, 0.0, "%.6f", 0))
	{
		SetGameDataNumber(FName("ClockEndLength"), (float)EditClockEndLength);
	}
	if (ImGui::InputDouble("SecondaryEndLength", &EditSecondaryEndLength, 0.0, 0.0, "%.6f", 0))
	{
		SetGameDataNumber(FName("SecondaryEndLength"), (float)EditSecondaryEndLength);
	}
	if (ImGui::Checkbox("ShouldClockBounce", &bEditClockBounce))
	{
		SetGameDataBool(FName("ShouldClockBounce"), bEditClockBounce);
	}
	if (ImGui::Button("Start Timer"))
	{
		SetGameDataNumber(FName("ClockStartedAt"), (float)(GetWorld()->GetGameState()->GetServerWorldTimeSeconds() * 1000.0));
	}
	if (ImGui::Button("Pause Timer"))
	{
		const double Progress = GetElapsedGameMs();
		SetGameDataNumber(FName("ClockStartedAt"), 0.f);
		SetGameDataNumber(FName("SecondaryStartedAt"), 0.f);
		SetGameDataNumber(FName("ClockPunishment"), 0.f);
		SetGameDataNumber(FName("ClockProgress"), (float)Progress);
	}
	if (ImGui::Button("Skip Timer"))
	{
		SkipTimerToEnd();
	}
	if (ImGui::Button("Reset Timer"))
	{
		SetGameDataNumber(FName("ClockStartedAt"), 0.f);
		SetGameDataNumber(FName("SecondaryStartedAt"), 0.f);
		SetGameDataNumber(FName("ClockPunishment"), 0.f);
		SetGameDataNumber(FName("ClockProgress"), 0.f);
	}
	if (ImGui::Button("Skip Countdown"))
	{
		SkipCountdown();
	}
	if (ImGui::Button("Skip Timer to end"))
	{
		SkipTimerToEnd();
	}
}
// ctor 0x1453e3180 (shipping; ULuauBehavior() 0x144748860 first)
UGameTimeComponent::UGameTimeComponent()
{
	PrimaryComponentTick.bCanEverTick = true;  // byte +0x42: |= 2, &= ~4
	PrimaryComponentTick.bStartWithTickEnabled = false;
	ComponentName = FString("gameTime"); // +0x360
	StoredSecondaryTimerSecond = -1; // +0x4D0 (qword -1)
	StoredPrimaryTimerSecond = -1;   // +0x4D4
	DefaultNetVarNames = { FName("default__IsMainCountdown"), FName("default__IsSecondaryCountdown"), FName("default__ClockEndLength"),
		FName("default__SecondaryEndLength"), FName("default__ShouldClockBounce"), FName("default__HasGameBegunTemp") }; // +0x370
}