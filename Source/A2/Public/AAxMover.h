// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UObject/NoExportTypes.h"
#include "AAxMover.generated.h"

class UMaterialInstance;
class UMaterialInstanceDynamic;
class USceneComponent;
class UStaticMeshComponent;

// shipping size 0x350
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AAxMover : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(Instanced)
	TObjectPtr<USceneComponent> Root; // 0x02A0
	UPROPERTY()
	FVector StartPosition; // 0x02A8
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UMaterialInstance> ParentMaterial; // 0x02C0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UMaterialInstanceDynamic> WPOMaterial; // 0x02C8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> MeshComponent; // 0x02D0
	UPROPERTY()
	TEnumAsByte<EMoveMode> CurrentMode; // 0x02D8
	UPROPERTY(EditAnywhere, Category="A2")
	FVector CurrentLocation; // 0x02E0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FRotator CurrentRotation; // 0x02F8
	UPROPERTY()
	FRotator DefaultRotation; // 0x0310
	UPROPERTY(EditAnywhere, Category="A2")
	bool bIsGlobal = false; // 0x0328
	UPROPERTY()
	float ServerWorldTime = 0.f; // 0x032C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bDisableComponentMove = false; // 0x0330
	UPROPERTY(EditAnywhere, Category="A2")
	float COMPONENT_MOVE_DISTANCE = 0.f; // 0x0334
	UPROPERTY(EditAnywhere, Category="A2")
	float WPO_MOVE_DISTANCE = 0.f; // 0x0338
	UPROPERTY()
	float PausedTime = 0.f; // 0x033C
	UPROPERTY(EditAnywhere, Category="A2")
	float OffsetDuration = 0.f; // 0x0340
	UPROPERTY(EditAnywhere, Category="A2")
	bool bIsPaused = false; // 0x0344
	UPROPERTY()
	float CurrentTime = 0.f; // 0x0348

	AAxMover(); // shipping 0x145464d40
	virtual void BeginPlay() override; // slot 114, 0x14546c700
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 115, 0x145476de0

	UFUNCTION()
	void DebugColorChangesByDistance(); // thunk 0x1453574d0
	UFUNCTION()
	void FullMoveUpdate(float ServerTime); // thunk 0x145357530
	UFUNCTION(BlueprintCallable, Category="A2")
	void PauseMovement(); // thunk 0x145358970
	UFUNCTION(BlueprintCallable, Category="A2")
	void PlayMovement(); // thunk 0x1453589d0
	UFUNCTION()
	void ResetComponentTransform(); // thunk 0x1453589f0
	UFUNCTION()
	void ResetWPO(); // thunk 0x145358a30
	UFUNCTION()
	void TimeUpdate(float ServerTime, float DeltaTime); // thunk 0x145358b70
	/** Native thunk 0x142dfabd0 calls vtable slot 227 (base body 0x140faad80 is empty; AAxCurveMover / AAxOrbitMover override it). */
	UFUNCTION()
	virtual void Update(float ServerTime);
	UFUNCTION(BlueprintCallable, Category="A2")
	void UpdateByMode(float ServerTime); // thunk 0x145358c40
	UFUNCTION()
	void WPOMoveUpdate(float ServerTime); // thunk 0x145358d90
};
