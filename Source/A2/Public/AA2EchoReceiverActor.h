// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Engine/TimerHandle.h"
#include "A2Types.h"
#include "AAProgressionTypes.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "UObject/NoExportTypes.h"
#include "AA2EchoReceiverActor.generated.h"

class AActor;
class UA2SoundComponent;
class UAkAudioEvent;
class UAkRtpc;
class UBoxComponent;
class UMaterialInstanceDynamic;
class UPrimitiveComponent;
class UStaticMeshComponent;

// shipping size 0x310
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2EchoReceiverActor : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UAkAudioEvent> DialogueClip; // 0x02A0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkRtpc> DialClipLengthRTPC; // 0x02A8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FVector2D DialogClipLengthRange; // 0x02B0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float DistanceSquaredToNotPlayAudio = 0.f; // 0x02C0
	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> DynamicMaterial; // 0x02C8
	float GlowTimeRemaining = 0.f; // +0x2D0 (non-reflected): seconds of emissive pulsing left after the dialogue starts
	UPROPERTY(EditAnywhere, Category="A2")
	float RepetitionDuration = 0.f; // 0x02D4
	FTimerHandle DialogueTimerHandle; // +0x2D8 (non-reflected)
	UPROPERTY(EditAnywhere, Category="A2")
	FGuid SeriesID; // 0x02E0
	UPROPERTY(EditAnywhere, Category="A2")
	int32 SeriesValue = 0; // 0x02F0
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> InteractionBoxComponent; // 0x02F8
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> SoundComponent; // 0x0300
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent; // 0x0308

	UFUNCTION()
	void OnInteractionBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x145319cf0
	UFUNCTION()
	void OnQuestProgressionUpdated(const FAAPlayerQuestInstance& QuestProgression); // thunk 0x14531a310

	AA2EchoReceiverActor(); // 0x14542a240
	virtual void BeginPlay() override; // 0x145433ef0
	virtual void Tick(float DeltaSeconds) override; // 0x145456950

private:
	// 0x145447f40: repetition timer; replays the dialogue when the local player is within DistanceSquaredToNotPlayAudio.
	void PlayDialogueIfLocalPlayerNear();
};
