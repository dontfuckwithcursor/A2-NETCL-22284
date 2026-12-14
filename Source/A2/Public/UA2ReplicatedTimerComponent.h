// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UA2ReplicatedTimerComponent.generated.h"

// static init 0x140f178d0: default Warning (3), compile-time All (7)
A2_API DECLARE_LOG_CATEGORY_EXTERN(LogA2ReplicatedTimers, Warning, All);


// shipping size 0x120
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2ReplicatedTimerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable)
	FOnReplicatedTimerFinished OnTimerFinished; // 0x00A8
	UPROPERTY(BlueprintAssignable)
	FReplicatedTimerDelegate OnDelegateFired; // 0x00B8
	UPROPERTY(BlueprintAssignable)
	FTimerTextUpdated OnTextUpdated; // 0x00C8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Replicated, Category="A2")
	float TimerLength = 5.f; // 0x00D8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bResetWhenFinished = false; // 0x00DC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EReplicatedTimerGranularity Granularity; // 0x00DD
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<FA2ReplicatedTimerDelegate> Delegates; // 0x00E0
	UPROPERTY(VisibleInstanceOnly, ReplicatedUsing=OnRep_IsTimerRunning, Category="A2")
	bool bIsTimerRunning = false; // 0x00F0
	UPROPERTY(VisibleInstanceOnly, Replicated, Category="A2")
	double TimerStartTimestamp = 0.0; // 0x00F8
	UPROPERTY(VisibleInstanceOnly, ReplicatedUsing=OnRep_TimeRemaining, Category="A2")
	float TimeRemaining = 0.f; // 0x0100

	UA2ReplicatedTimerComponent(); // 0x1454663e0
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void BeginPlay() override; // slot 118, 0x14546df10

	UFUNCTION(BlueprintPure, Category="A2")
	float GetTimeElapsed() const; // thunk 0x145335070
	UFUNCTION(BlueprintPure, Category="A2")
	float GetTimeRemaining() const; // thunk 0x1453350a0
	UFUNCTION(BlueprintPure, Category="A2")
	float GetTimerLength() const; // thunk 0x1453350d0
	UFUNCTION()
	void OnRep_IsTimerRunning(); // thunk 0x1453359f0
	UFUNCTION()
	void OnRep_TimeRemaining(); // thunk 0x145335a10
	UFUNCTION(BlueprintCallable, Category="A2")
	void PauseTimer(); // thunk 0x145335cb0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ResetTimer(); // thunk 0x145335cd0
	UFUNCTION(BlueprintCallable, Category="A2")
	void StartTimer(); // thunk 0x145335cf0
	UFUNCTION(NetMulticast, Reliable)
	void TimerCompleted(); // thunk 0x14400b6b0

	// ---- non-reflected (CL 31419; names INFERRED) ----
	/** 0x145493930 (caller AA2CTFManager::ApplyModuleConfig "GameLength"): TimerLength (rep index 2 dirty), then StopTimerInternal. */
	void SetTimerLength(float NewLength);
	/** 0x145483430: stops a running timer (rep index 3), clears the delegates' fired flags, TimeRemaining = TimerLength (rep index 5). */
	void StopTimerInternal();
	/** 0x14547a060: server time since TimerStartTimestamp while running, else 0. */
	float GetTimeSinceStart() const;
	/** 0x145482850: adds this timer to UA2ReplicatedTimerSubsystem and sets bRegisteredWithSubsystem. */
	void RegisterWithSubsystem();
	/** 0x145492f00: removes this timer from UA2ReplicatedTimerSubsystem and clears bRegisteredWithSubsystem. */
	void UnregisterFromSubsystem();

	/** 0x145493960: formats [m:]ss[.f] into TimerText and broadcasts OnTextUpdated. */
	void UpdateTimerText(float InTimeRemaining);

	FText TimerText;                       // shipping +0x108 (name INFERRED)
	bool bRegisteredWithSubsystem = false; // shipping +0x118 (name INFERRED)
};
