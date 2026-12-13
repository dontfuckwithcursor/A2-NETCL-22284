#include "UA2ReplicatedTimerComponent.h"
#include "Net/UnrealNetwork.h"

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
	// TODO: reconstruct from IDA
	return float();
}

// native thunk 0x1453350a0
float UA2ReplicatedTimerComponent::GetTimeRemaining() const
{
	// TODO: reconstruct from IDA
	return float();
}

// native thunk 0x1453350d0
float UA2ReplicatedTimerComponent::GetTimerLength() const
{
	return TimerLength; // +0xD8 (read inline by the thunk)
}

// native thunk 0x1453359f0
void UA2ReplicatedTimerComponent::OnRep_IsTimerRunning()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145335a10
void UA2ReplicatedTimerComponent::OnRep_TimeRemaining()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145335cb0
void UA2ReplicatedTimerComponent::PauseTimer()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145335cd0
void UA2ReplicatedTimerComponent::ResetTimer()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145335cf0
void UA2ReplicatedTimerComponent::StartTimer()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14400b6b0
void UA2ReplicatedTimerComponent::TimerCompleted_Implementation()
{
	// TODO: reconstruct from IDA
}

