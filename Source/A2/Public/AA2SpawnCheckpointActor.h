// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UA2OwningConnectionInterface.h"
#include "AA2SpawnCheckpointActor.generated.h"

class AVRPawn;
class UAkAudioEvent;
class UCapsuleComponent;
class UStaticMeshComponent;

// shipping size 0x2D8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2SpawnCheckpointActor : public AActor, public IA2OwningConnectionInterface
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> LockSound; // 0x02A8
	UPROPERTY(BlueprintReadWrite, ReplicatedUsing=OnRep_Unlocked, Category="A2")
	bool bUnlocked = false; // 0x02B0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> UnlockSound; // 0x02B8
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> DoorMeshComponent; // 0x02C0
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> PodMeshComponent; // 0x02C8
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UCapsuleComponent> SpawnTransformCapsuleComponent; // 0x02D0

	AA2SpawnCheckpointActor(); // 0x14542bbb0

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable, Category="A2")
	void LockFromServer(); // thunk 0x14533c3c0
	UFUNCTION()
	void OnRep_Unlocked(); // thunk 0x14533c930
	UFUNCTION(BlueprintCallable, Category="A2")
	void UnlockFromClient(AVRPawn* Pawn); // thunk 0x14533cd20
	UFUNCTION()
	void UnlockFromClientTest(); // thunk 0x14533cdb0
	UFUNCTION(BlueprintCallable, Category="A2")
	void UnlockFromServer(); // thunk 0x14533cdd0
};
