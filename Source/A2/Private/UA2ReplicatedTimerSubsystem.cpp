#include "UA2ReplicatedTimerSubsystem.h"
#include "UA2ReplicatedTimerComponent.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "GameFramework/GameStateBase.h"

// 0x145482690
void UA2ReplicatedTimerSubsystem::RegisterTimer(UA2ReplicatedTimerComponent* Timer, double StartTimestamp, float TimeRemaining, EReplicatedTimerGranularity Granularity)
{
	FRegisteredTimer& Entry = Timers.AddDefaulted_GetRef(); // grow 0x140ffe630
	Entry.StartTimestamp = StartTimestamp;
	Entry.StartTimeRemaining = TimeRemaining;
	Entry.TimeRemaining = TimeRemaining;
	Entry.Timer = Timer;
	Entry.Granularity = Granularity;
	Entry.NextDelegateIndex = -1;
	float Latest = 0.0f;
	for (int32 i = 0; i < Timer->Delegates.Num(); ++i) // every delegate, fired or not
	{
		const FA2ReplicatedTimerDelegate& Delegate = Timer->Delegates[i];
		FRegisteredTimer::FPendingDelegate& Pending = Entry.PendingDelegates.AddDefaulted_GetRef(); // grow 0x140ffe7a0
		Pending.Name = Delegate.Name;
		Pending.TimeToFire = Delegate.TimeToFire;
		if (Latest < Delegate.TimeToFire)
		{
			Entry.NextDelegateIndex = i;
			Latest = Delegate.TimeToFire;
		}
	}
	Timer->UpdateTimerText(TimeRemaining); // 0x145493960
	UE_LOG(LogA2ReplicatedTimers, Log, TEXT("Registered timer %s with a length of %f"), *Timer->GetReadableName(), TimeRemaining); // :38
}

// inlined into 0x145492f00
void UA2ReplicatedTimerSubsystem::UnregisterTimer(UA2ReplicatedTimerComponent* Timer)
{
	const int32 Index = Timers.IndexOfByPredicate([Timer](const FRegisteredTimer& Entry) { return Entry.Timer == Timer; });
	if (Index == INDEX_NONE)
	{
		return;
	}
	Timers.RemoveAt(Index, 1, EAllowShrinking::No); // in place: free PendingDelegates, memmove the tail, --Num
	UE_LOG(LogA2ReplicatedTimers, Log, TEXT("Unregistered timer %s"), *Timer->GetReadableName()); // :48
}

// 0x145486e30
void UA2ReplicatedTimerSubsystem::Tick(float DeltaTime)
{
	if (Timers.Num() == 0)
	{
		return;
	}
	AGameStateBase* GameState = GetWorld()->GetGameState(); // 0x143f71200, +0x160
	if (GameState == nullptr)
	{
		return;
	}
	const double ServerTime = GameState->GetServerWorldTimeSeconds(); // vtable +0x720
	static const float GranularityScale[] = { 1.0f, 10.0f, 100.0f }; // 0x1486662d0
	TArray<int32> Finished;
	Finished.Reserve(Timers.Num()); // 0x140fdd120
	for (int32 i = 0; i < Timers.Num(); ++i)
	{
		FRegisteredTimer& Entry = Timers[i];
		const float Elapsed = (float)(ServerTime - Entry.StartTimestamp);
		const float OldRemaining = Entry.TimeRemaining;
		if (Elapsed < 0.0f)
		{
			continue;
		}
		Entry.TimeRemaining = Entry.StartTimeRemaining - Elapsed;
		if (Entry.NextDelegateIndex != -1 && !(Entry.TimeRemaining > Entry.PendingDelegates[Entry.NextDelegateIndex].TimeToFire))
		{
			const FRegisteredTimer::FPendingDelegate& Pending = Entry.PendingDelegates[Entry.NextDelegateIndex];
			UE_LOG(LogA2ReplicatedTimers, Verbose, TEXT("Firing Delegate %s from timer %s"), *Pending.Name.ToString(), *Entry.Timer->GetReadableName()); // :91
			Entry.Timer->OnDelegateFired.Broadcast(Pending.Name); // +0xB8, 0x14348f090
			Entry.NextDelegateIndex = -1;
			float Latest = 0.0f;
			for (int32 d = 0; d < Entry.PendingDelegates.Num(); ++d)
			{
				const float TimeToFire = Entry.PendingDelegates[d].TimeToFire;
				if (TimeToFire < Entry.TimeRemaining && TimeToFire > Latest)
				{
					Entry.NextDelegateIndex = d;
					Latest = TimeToFire;
				}
			}
		}
		const float Scale = GranularityScale[(int8)Entry.Granularity];
		if (FMath::FloorToInt(Entry.TimeRemaining * Scale) != FMath::FloorToInt(OldRemaining * Scale))
		{
			UE_LOG(LogA2ReplicatedTimers, VeryVerbose, TEXT("Updating timer text %s with new TimeRemaining %f"), *Entry.Timer->GetReadableName(), Entry.TimeRemaining); // :111
			Entry.Timer->UpdateTimerText(Entry.TimeRemaining);
		}
		if (!(Entry.TimeRemaining > 0.0f))
		{
			Finished.Add(i); // 0x140fdc700
		}
	}
	for (int32 f = Finished.Num() - 1; f >= 0; --f)
	{
		const int32 Index = Finished[f];
		UA2ReplicatedTimerComponent* Timer = Timers[Index].Timer;
		UE_LOG(LogA2ReplicatedTimers, Verbose, TEXT("Finishing timer %s"), *Timer->GetReadableName()); // :125
		Timer->bRegisteredWithSubsystem = false; // +0x118
		if (Timer->GetOwner()->GetLocalRole() == ROLE_Authority)
		{
			Timer->TimerCompleted(); // NetMulticast caller 0x145334da0
		}
		Timers.RemoveAt(Index); // free + memmove + --Num, then 0x141756d00 (shrink)
	}
}

TStatId UA2ReplicatedTimerSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UA2ReplicatedTimerSubsystem, STATGROUP_Tickables);
}

