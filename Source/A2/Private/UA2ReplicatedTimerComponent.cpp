#include "UA2ReplicatedTimerComponent.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "GameFramework/GameStateBase.h"
#include "UA2ReplicatedTimerSubsystem.h"

// LogA2ReplicatedTimers: category 0x149d7bd20 (shared with A2ReplicatedTimerSubsystem.cpp).
DEFINE_LOG_CATEGORY(LogA2ReplicatedTimers);

UA2ReplicatedTimerComponent::UA2ReplicatedTimerComponent()
{
	// 0x1454663e0
	SetIsReplicatedByDefault(true); // 0x1437183b0
	PrimaryComponentTick.bCanEverTick = false; // +0x42 &= ~2
}

void UA2ReplicatedTimerComponent::BeginPlay()
{
	// slot 118, 0x14546df10
	AActor* Owner = GetOwner();
	if (!Owner->GetIsReplicated()) // +0x67 & 8
	{
		// LOGREC 0x148665f90 (A2ReplicatedTimerComponent.cpp:293)
		UE_LOG(LogA2ReplicatedTimers, Error, TEXT("Replicated Timer %s is placed on actor %s, which is not replicated. Timer will not function"), *GetReadableName(), *Owner->GetHumanReadableName()); // vtable +0x430, owner +0x6A8
	}
	if (GetOwner()->GetLocalRole() == ROLE_Authority) // +0x160
	{
		TimeRemaining = TimerLength; // +0x100 <- +0xD8
		MARK_PROPERTY_DIRTY_FROM_NAME(UA2ReplicatedTimerComponent, TimeRemaining, this); // rep index 5
	}
	Super::BeginPlay(); // 0x1436f9ba0 (shipping calls it last)
}

void UA2ReplicatedTimerComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UA2ReplicatedTimerComponent, TimerLength);
	DOREPLIFETIME(UA2ReplicatedTimerComponent, bIsTimerRunning);
	DOREPLIFETIME(UA2ReplicatedTimerComponent, TimerStartTimestamp);
	DOREPLIFETIME(UA2ReplicatedTimerComponent, TimeRemaining);
}

// native thunk 0x145335070
float UA2ReplicatedTimerComponent::GetTimeElapsed() const
{

	// impl 0x145479ff0 (GetTimeRemaining inlined)
	return TimerLength - GetTimeRemaining();
}

// native thunk 0x1453350a0
float UA2ReplicatedTimerComponent::GetTimeRemaining() const
{

	// impl 0x14547a0b0 (GetTimeSinceStart 0x14547a060 inlined)
	return TimeRemaining - GetTimeSinceStart();
}

// native thunk 0x1453350d0
float UA2ReplicatedTimerComponent::GetTimerLength() const
{
	return TimerLength; // +0xD8 (read inline by the thunk)
}

// native thunk 0x1453359f0
void UA2ReplicatedTimerComponent::OnRep_IsTimerRunning()
{

	// impl 0x14547f870
	if (!bIsTimerRunning)
	{
		UpdateTimerText(TimeRemaining); // 0x145493960
		if (bRegisteredWithSubsystem)
		{
			UnregisterFromSubsystem(); // 0x145492f00
		}
	}
	else if (!bRegisteredWithSubsystem)
	{
		RegisterWithSubsystem(); // 0x145482850
	}
}

// native thunk 0x145335a10
void UA2ReplicatedTimerComponent::OnRep_TimeRemaining()
{

	// impl 0x14547f980: a full-length TimeRemaining means the timer was reset, so the delegates may fire again.
	if (TimerLength == TimeRemaining)
	{
		for (FA2ReplicatedTimerDelegate& Delegate : Delegates)
		{
			Delegate.bFired = false;
		}
	}
}

// native thunk 0x145335cb0
void UA2ReplicatedTimerComponent::PauseTimer()
{

	// impl 0x1454801b0
	AActor* Owner = GetOwner(); // +0x98
	if (Owner == nullptr)
	{
		return;
	}
	if (Owner->GetLocalRole() != ROLE_Authority)
	{
		// %s = GetReadableName (vtable +0x430), (%s) = owner GetHumanReadableName (vtable +0x6A8)
		UE_LOG(LogTemp, Error, TEXT("Pause Timer called on replicated timer %s (%s) without authority!"), *GetReadableName(), *Owner->GetHumanReadableName()); // :62
		return;
	}
	if (!bIsTimerRunning)
	{
		// (the shipping text says "running" on the not-running path)
		UE_LOG(LogTemp, Warning, TEXT("Pause Timer called on replicated timer %s (%s), while it was already running - ignoring"), *GetReadableName(), *Owner->GetHumanReadableName()); // :68
		return;
	}
	TimeRemaining = TimeRemaining - GetTimeSinceStart(); // 0x14547a060
	bIsTimerRunning = false;
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2ReplicatedTimerComponent, bIsTimerRunning, this); // rep index 3
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2ReplicatedTimerComponent, TimeRemaining, this);   // rep index 5
	UnregisterFromSubsystem(); // 0x145492f00
}

// native thunk 0x145335cd0
void UA2ReplicatedTimerComponent::ResetTimer()
{

	// impl 0x145483350
	AActor* Owner = GetOwner();
	if (Owner == nullptr)
	{
		return;
	}
	if (Owner->GetLocalRole() != ROLE_Authority)
	{
		UE_LOG(LogTemp, Error, TEXT("Reset Timer called on replicated timer %s (%s) without authority!"), *GetReadableName(), *Owner->GetHumanReadableName()); // :91
		return;
	}
	StopTimerInternal(); // 0x145483430
}

// native thunk 0x145335cf0
void UA2ReplicatedTimerComponent::StartTimer()
{

	// impl 0x1454864a0
	AActor* Owner = GetOwner();
	if (Owner == nullptr)
	{
		return;
	}
	if (Owner->GetLocalRole() != ROLE_Authority)
	{
		UE_LOG(LogTemp, Error, TEXT("Start Timer called on replicated timer %s (%s) without authority!"), *GetReadableName(), *Owner->GetHumanReadableName()); // :33
		return;
	}
	if (bIsTimerRunning)
	{
		UE_LOG(LogTemp, Warning, TEXT("Start Timer called on replicated timer %s (%s), while it was already running - ignoring"), *GetReadableName(), *Owner->GetHumanReadableName()); // :39
		return;
	}
	bIsTimerRunning = true;
	TimerStartTimestamp = GetWorld()->GetGameState()->GetServerWorldTimeSeconds(); // World +0x160, vtable +0x720
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2ReplicatedTimerComponent, bIsTimerRunning, this);     // rep index 3
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2ReplicatedTimerComponent, TimerStartTimestamp, this); // rep index 4
	RegisterWithSubsystem(); // 0x145482850
}

// native thunk 0x14400b6b0
void UA2ReplicatedTimerComponent::TimerCompleted_Implementation()
{

	// slot 149, 0x145492300
	UE_LOG(LogA2ReplicatedTimers, Log, TEXT("Timer %s completed"), *GetReadableName()); // :215
	if (bRegisteredWithSubsystem) // +0x118
	{
		UnregisterFromSubsystem();
	}
	if (GetOwner()->GetLocalRole() == ROLE_Authority)
	{
		if (bResetWhenFinished) // +0xDC
		{
			StopTimerInternal();
		}
		else
		{
			bIsTimerRunning = false;
			TimeRemaining = 0.0f;
			MARK_PROPERTY_DIRTY_FROM_NAME(UA2ReplicatedTimerComponent, bIsTimerRunning, this);
			MARK_PROPERTY_DIRTY_FROM_NAME(UA2ReplicatedTimerComponent, TimeRemaining, this);
		}
	}
	else if (bResetWhenFinished)
	{
		for (FA2ReplicatedTimerDelegate& Delegate : Delegates)
		{
			Delegate.bFired = false;
		}
	}
	OnTimerFinished.Broadcast(); // +0xA8, 0x14322ca20
}

// 0x14547a060
float UA2ReplicatedTimerComponent::GetTimeSinceStart() const
{
	if (!bIsTimerRunning)
	{
		return 0.0f;
	}
	return (float)(GetWorld()->GetGameState()->GetServerWorldTimeSeconds() - TimerStartTimestamp);
}

// 0x145493930
void UA2ReplicatedTimerComponent::SetTimerLength(float NewLength)
{
	TimerLength = NewLength; // +0xD8
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2ReplicatedTimerComponent, TimerLength, this); // rep index 2
	StopTimerInternal();
}

// 0x145483430
void UA2ReplicatedTimerComponent::StopTimerInternal()
{
	if (bIsTimerRunning)
	{
		bIsTimerRunning = false;
		MARK_PROPERTY_DIRTY_FROM_NAME(UA2ReplicatedTimerComponent, bIsTimerRunning, this); // rep index 3
		if (bRegisteredWithSubsystem)
		{
			UnregisterFromSubsystem(); // 0x145492f00
		}
	}
	for (FA2ReplicatedTimerDelegate& Delegate : Delegates) // +0xE0, stride 16
	{
		Delegate.bFired = false; // +0xC
	}
	TimeRemaining = TimerLength;
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2ReplicatedTimerComponent, TimeRemaining, this); // rep index 5
}

// 0x145482850
void UA2ReplicatedTimerComponent::RegisterWithSubsystem()
{
	if (UA2ReplicatedTimerSubsystem* Subsystem = UWorld::GetSubsystem<UA2ReplicatedTimerSubsystem>(GetWorld())) // 0x145461420
	{
		Subsystem->RegisterTimer(this, TimerStartTimestamp, TimeRemaining, Granularity); // 0x145482690
		bRegisteredWithSubsystem = true;
	}
}

// 0x145492f00 (the subsystem's unregister, inlined)
void UA2ReplicatedTimerComponent::UnregisterFromSubsystem()
{
	if (UA2ReplicatedTimerSubsystem* Subsystem = UWorld::GetSubsystem<UA2ReplicatedTimerSubsystem>(GetWorld()))
	{
		Subsystem->UnregisterTimer(this);
		bRegisteredWithSubsystem = false;
	}
}


// 0x145493960 (callers OnRep_IsTimerRunning, the subsystem register / tick)
void UA2ReplicatedTimerComponent::UpdateTimerText(float InTimeRemaining)
{
	FString Text(TEXT("")); // 0x1473e7c90
	Text.Reserve(16);       // 0x140fdbb40
	const float Time = FMath::Max(InTimeRemaining, 0.0f);
	const int32 WholeSeconds = FMath::FloorToInt(Time);
	const int32 Minutes = WholeSeconds / 60;
	const int32 Seconds = WholeSeconds - Minutes * 60;
	const float Fraction = Time - (float)WholeSeconds;
	if (!(60.0f > TimerLength)) // minutes only when the timer is at least a minute long
	{
		Text.Appendf(TEXT("%i:"), Minutes); // 0x140fd15a0
		if (Seconds < 10)
		{
			Text.AppendChars(TEXT("0"), 1); // 0x140fd13b0
		}
	}
	Text.Appendf(TEXT("%i"), Seconds);
	if (Granularity != EReplicatedTimerGranularity::Seconds) // +0xDD
	{
		const float Scale = Granularity == EReplicatedTimerGranularity::TenthsOfSecond ? 10.0f : 100.0f;
		Text.Appendf(TEXT(".%i"), FMath::FloorToInt(Fraction * Scale));
	}
	TimerText = FText::FromString(Text); // 0x141054f00, +0x108
	OnTextUpdated.Broadcast(TimerText);  // 0x145334bb0, +0xC8
}

