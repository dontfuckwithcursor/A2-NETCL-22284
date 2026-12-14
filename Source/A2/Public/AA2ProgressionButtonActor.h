// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AAProgressionTypes.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "UObject/NoExportTypes.h"
#include "AA2ProgressionButtonActor.generated.h"

class AActor;
class AVRPawn;
class UA2TouchInteractableVolumeComponent;
class UAkAudioEvent;
class UBoxComponent;
class UPrimitiveComponent;

// shipping size 0x2E8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2ProgressionButtonActor : public AActor
{
	GENERATED_BODY()
public:
	// shipping ctor 0x1454e3e20 (ictor 0x1453330a0); default ctor (AActor::AActor() 0x1434e0cc0 called with `this` only)
	AA2ProgressionButtonActor();

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FA2OnProgressionButtonPressedLocally, AA2ProgressionButtonActor*, Button, AVRPawn*, VRPawn);
	UPROPERTY(BlueprintAssignable)
	FA2OnProgressionButtonPressedLocally OnButtonPressedLocally; // 0x02A0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> ButtonPushAkAudioEvent; // 0x02B0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float Cooldown = 0.f; // 0x02B8
	UPROPERTY(EditAnywhere, Category="A2")
	bool bLocked = false; // 0x02BC
	float NextAllowedPressTime = 0.0f; // shipping +0x2C0, non-reflected (World TimeSeconds + Cooldown)
	UPROPERTY(EditAnywhere, Category="A2")
	FGuid RequiredActiveQuestID; // 0x02C4
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> ButtonBoxComponent; // 0x02D8
	UPROPERTY(EditAnywhere, Instanced, Category="A2")
	TObjectPtr<UA2TouchInteractableVolumeComponent> TouchInteractableVolume; // 0x02E0

	UFUNCTION()
	void OnLocalButtonBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x145335440
	UFUNCTION()
	void OnLocalQuestUpdated(const FAARuntimeQuestState& Quest); // thunk 0x1453356a0
	UFUNCTION()
	void OnQuestProgressionUpdated(const FAAPlayerQuestInstance& QuestProgression); // thunk 0x145335740

	UFUNCTION()
	void OnServerDataChanged(); // thunk 0x145335a30
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void SetLocked(const bool bLockedNotUnlocked); // thunk 0x142f40b10

	virtual void BeginPlay() override; // slot 114, 0x1454eca10
};
