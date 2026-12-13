// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AReplicatedSoundPlayer.generated.h"

class UAudioComponent;
class USoundWave;
class UStaticMeshComponent;

// shipping size 0x2D0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AReplicatedSoundPlayer : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Replicated, Instanced, Category="A2")
	TObjectPtr<UAudioComponent> sound; // 0x02A0
	UPROPERTY(BlueprintReadWrite, Replicated, Category="A2")
	TObjectPtr<USoundWave> soundWave; // 0x02A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Replicated, Category="A2")
	TArray<TObjectPtr<UAudioComponent>> sounds; // 0x02B0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> mesh; // 0x02C0
	UPROPERTY(BlueprintReadOnly, Replicated, Category="A2")
	float soundStartTime = 0.f; // 0x02C8
	UPROPERTY(BlueprintReadWrite, ReplicatedUsing=OnRep_SoundPlaying, Category="A2")
	bool isSoundPlaying = false; // 0x02CC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool playOnStart = false; // 0x02CD
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool shouldLoop = false; // 0x02CE
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool muted = false; // 0x02CF

	// ctor 0x1454659a0 (ictor 0x14538cb20 forwards the FObjectInitializer)
	AReplicatedSoundPlayer(const FObjectInitializer& ObjectInitializer);

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	// vslot 114, 0x14546d340
	virtual void BeginPlay() override;

	UFUNCTION(Client, Reliable, BlueprintCallable, Category="A2")
	void Client_StartSound(USoundWave* soundWaveArg); // thunk 0x145353390
	UFUNCTION(Client, Reliable, BlueprintCallable, Category="A2")
	void Client_StopSound(); // thunk 0x1434525e0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void DelayOnGameStartBeforeStartingSound();
	UFUNCTION(BlueprintCallable, Category="A2")
	void MuteSound(); // thunk 0x14538e400
	UFUNCTION()
	void OnRep_SoundPlaying(); // thunk 0x14538e460
	UFUNCTION(BlueprintCallable, Category="A2")
	void RestartSound(); // thunk 0x14538e580
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void StartSound();
	UFUNCTION(BlueprintCallable, Category="A2")
	void UnmuteSound(); // thunk 0x14538ed60
};
