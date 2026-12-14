// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/SceneComponent.h"
#include "UVoipComponentManager.generated.h"

class AVRPawn;
class UAkAudioEvent;
class UAkRtpc;
class UAkSwitchValue;
class UVoipInputComponent;

// shipping size 0x370
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UVoipComponentManager : public USceneComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkRtpc> VoipMasterVolumeRTPC; // 0x0240
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UVoipInputComponent> MainVoipMixComponent; // 0x0248
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UVoipInputComponent> RemoteGodVoiceSoundComponent; // 0x0250
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UVoipInputComponent> LocalGodVoiceSoundComponent; // 0x0258
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> VoipIndividualPlayerPlayEvent; // 0x0260
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> VoipIndividualPlayerStopEvent; // 0x0268
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkSwitchValue> VoipSwitchDriftball; // 0x0270
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkSwitchValue> VoipSwitchCTB; // 0x0278

	UFUNCTION(BlueprintCallable, Category="A2")
	void ClearVoipPawnAssociation_Blueprints(AVRPawn* Pawn); // thunk 0x1453a7670
	UFUNCTION(BlueprintCallable, Category="A2")
	void CreateVoipPawnAssociation_Blueprints(AVRPawn* Pawn); // thunk 0x1453a8930
	UFUNCTION(BlueprintPure, Category="A2")
	bool GetShouldMuteStationVoip() const; // thunk 0x1453a9d90
	UFUNCTION(BlueprintCallable, Category="A2")
	void LocalPlayerEnteredGameMode(const FString& SlotID); // thunk 0x1453aa8e0
	UFUNCTION(BlueprintCallable, Category="A2")
	void LocalPlayerLeftGameMode(const FString& SlotID); // thunk 0x1453aa980
	UFUNCTION()
	void OnWorldReady(); // thunk 0x1453abff0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetRTPCForAllVoipComponents(const UAkRtpc* RTPC, float Value); // thunk 0x1453af1f0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetShouldMuteStationVoip(bool bInShouldMuteStationVoip); // thunk 0x1453af4f0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetSwitchForAllVoipComponents(const UAkSwitchValue* SwitchValue); // thunk 0x1453af580

	// 0x145420dc0 (name INFERRED; caller AVRPawn::UpdatePersonalBubbleFade): queues the volume of the participant (the part of the id after
	// the last '/') into the next slot of the +0x2E8 ring of 16 per-participant volume maps and flags +0x2FC.
	void SetParticipantBubbleVolume(const FString& ParticipantId, float Volume);
	TArray<TObjectPtr<UVoipInputComponent>> VoipComponents; // shipping +0x318 (non-reflected; per-pawn voice components, walked by Set*ForAllVoipComponents). Name INFERRED.
	uint8 Pad_0328[0x4] = {};
	volatile int32 ShouldMuteStationVoip = 0; // shipping +0x32C (non-reflected, accessed with interlocked ops)
};
