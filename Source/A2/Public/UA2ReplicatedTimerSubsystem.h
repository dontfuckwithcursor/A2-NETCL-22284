// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/WorldSubsystem.h"
#include "UA2ReplicatedTimerSubsystem.generated.h"

class UA2ReplicatedTimerComponent;


// shipping size 0x50
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2ReplicatedTimerSubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	/** One running timer (shipping stride 0x38). */
	struct FRegisteredTimer
	{
		/** A delegate still to fire (stride 12). */
		struct FPendingDelegate
		{
			FName Name;             // +0x0
			float TimeToFire = 0.f; // +0x8
		};
		TObjectPtr<UA2ReplicatedTimerComponent> Timer; // +0x00
		double StartTimestamp = 0.0;                   // +0x08
		float StartTimeRemaining = 0.f;                // +0x10
		float TimeRemaining = 0.f;                     // +0x14
		EReplicatedTimerGranularity Granularity = EReplicatedTimerGranularity::Seconds; // +0x18
		TArray<FPendingDelegate> PendingDelegates;     // +0x20
		int32 NextDelegateIndex = -1;                  // +0x30: the pending delegate with the largest TimeToFire still ahead
	};

	/** 0x145482690 (caller UA2ReplicatedTimerComponent::RegisterWithSubsystem 0x145482850). */
	void RegisterTimer(UA2ReplicatedTimerComponent* Timer, double StartTimestamp, float TimeRemaining, EReplicatedTimerGranularity Granularity);
	/** inlined into UA2ReplicatedTimerComponent::UnregisterFromSubsystem 0x145492f00. */
	void UnregisterTimer(UA2ReplicatedTimerComponent* Timer);

	// FTickableGameObject (secondary vtable at +0x30)
	virtual void Tick(float DeltaTime) override; // 0x145486e30
	virtual TStatId GetStatId() const override;

	TArray<FRegisteredTimer> Timers; // shipping +0x40 (name INFERRED)
};
