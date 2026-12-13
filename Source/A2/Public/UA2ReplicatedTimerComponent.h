// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UA2ReplicatedTimerComponent.generated.h"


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
	float TimerLength = 0.f; // 0x00D8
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

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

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
};
