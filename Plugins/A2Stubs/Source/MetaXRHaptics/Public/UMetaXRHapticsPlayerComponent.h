// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MetaXRHapticsTypes.h"
#include "UMetaXRHapticsPlayerComponent.generated.h"

class UMetaXRHapticClip;

// shipping size 0xD8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class METAXRHAPTICS_API UMetaXRHapticsPlayerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UMetaXRHapticClip> HapticClip; // 0x00A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EMetaXRHapticController Controller; // 0x00B0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 Priority = 0; // 0x00B4
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float Amplitude = 0.f; // 0x00B8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float FrequencyShift = 0.f; // 0x00BC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bIsLooping = false; // 0x00C0

	UFUNCTION(BlueprintPure, Category="A2")
	float GetAmplitude() const; // thunk 0x144ae8f40
	UFUNCTION(BlueprintPure, Category="A2")
	float GetClipDuration() const; // thunk 0x144ae8ff0
	UFUNCTION(BlueprintPure, Category="A2")
	EMetaXRHapticController GetController() const; // thunk 0x144ae9060
	UFUNCTION(BlueprintPure, Category="A2")
	float GetFrequencyShift() const; // thunk 0x144ae9080
	UFUNCTION(BlueprintPure, Category="A2")
	UMetaXRHapticClip* GetHapticClip() const; // thunk 0x1433d5e70
	UFUNCTION(BlueprintPure, Category="A2")
	bool GetLooping() const; // thunk 0x144ae9130
	UFUNCTION(BlueprintPure, Category="A2")
	int32 GetPriority() const; // thunk 0x144ae91d0
	UFUNCTION(BlueprintCallable, Category="A2")
	void Play(); // thunk 0x144ae9270
	UFUNCTION(BlueprintCallable, Category="A2")
	void PlayOnController(const EMetaXRHapticController InController); // thunk 0x144ae92c0
	UFUNCTION(BlueprintCallable, Category="A2")
	void PlayWithInputs(const EMetaXRHapticController InController, const int32 InPriority, const float InAmplitude, const float InFrequencyShift, const bool bInIsLooping); // thunk 0x144ae9360
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetAmplitude(const float InAmplitude); // thunk 0x144ae9610
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetController(const EMetaXRHapticController& InController); // thunk 0x144ae96d0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetFrequencyShift(const float InFrequencyShift); // thunk 0x144ae9770
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetHapticClip(UMetaXRHapticClip* InHapticClip); // thunk 0x144ae9830
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetLooping(const bool bInIsLooping); // thunk 0x144ae99c0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetPriority(const int32 InPriority); // thunk 0x144ae9a80
	UFUNCTION(BlueprintCallable, Category="A2")
	void Stop(); // thunk 0x144ae9e00

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
