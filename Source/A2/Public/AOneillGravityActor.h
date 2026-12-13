// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// (mc helper #30) Added: ctor, BeginPlay/Tick overrides, non-reflected members +0x378..+0x398, private gravity helpers.
// (mc helper #35) Added: ApplyGravityToSpectator (0x1454b3050), SetPawnGravityModifiers (0x1454dcb60).
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UObject/NoExportTypes.h"
#include "AOneillGravityActor.generated.h"

class AActor;
class AVRPawn;
class ASpectatorCameraManagerPawn;
class UA2GravityComponent;

// shipping size 0x3A8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AOneillGravityActor : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EOneillVolumeType VolumeType; // 0x02A0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EOneillType OneillType; // 0x02A1
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EGravityAxis GravityAxis; // 0x02A2
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float MaxGravityDistance = 0.f; // 0x02A4
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float OneillWidth = 0.f; // 0x02A8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float PadOverlap = 0.f; // 0x02AC
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 NumberOfSides = 0; // 0x02B0
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="A2")
	float DegreesPerSide = 0.f; // 0x02B4
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float DegreesOffset = 0.f; // 0x02B8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float TransitionDegrees = 0.f; // 0x02BC
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bUseTransitionZoneAsEntranceThreshold = false; // 0x02C0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bLockGravityToOrientation = false; // 0x02C1
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bEnableSoccerChin = false; // 0x02C2
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bGravityIsAdditive = false; // 0x02C3
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TEnumAsByte<ERotationMode> RotationMode; // 0x02C4
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float ManualReorientationScale = 0.f; // 0x02C8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float ReorientationSpeed = 0.f; // 0x02CC
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FHandReorientationParams HandReorientationParams; // 0x02D0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float ArenaZone = 0.f; // 0x02EC
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	float ArenaGravityStrength = 0.f; // 0x02F0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float TransitionZone = 0.f; // 0x02F4
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float TransitionGravityStrength = 0.f; // 0x02F8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float ThrusterZone = 0.f; // 0x02FC
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float ThrusterGravityStrength = 0.f; // 0x0300
	UPROPERTY(EditAnywhere, Category="A2")
	float BaseGravityStrength = 0.f; // 0x0304
	UPROPERTY(EditAnywhere, Category="A2")
	bool DisableReorientation = false; // 0x0308
	UPROPERTY(EditAnywhere, Category="A2")
	bool EnableLerpReorient = false; // 0x0309
	UPROPERTY(EditAnywhere, Category="A2")
	bool InvertGravity = false; // 0x030A
	UPROPERTY(EditAnywhere, Category="A2")
	bool DisableSlidingOutsideArenaZones = false; // 0x030B
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float StaticMeshRadius = 0.f; // 0x030C
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector RotationAxis; // 0x0310
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector RotationUp; // 0x0328
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector RotationLeft; // 0x0340
	UPROPERTY()
	TArray<TObjectPtr<AVRPawn>> ImpactedPawns; // 0x0358
	UPROPERTY()
	TArray<TObjectPtr<UA2GravityComponent>> ImpactedPropGravComps; // 0x0370

	UFUNCTION(BlueprintCallable, Category="A2")
	void OnEnterGravityVolume(AActor* otherActor); // thunk 0x145388a90
	UFUNCTION(BlueprintCallable, Category="A2")
	void OnExitGravityVolume(AActor* otherActor); // thunk 0x145388b20
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void SetVisualizersVisibility(bool bVisible);
	UFUNCTION(BlueprintCallable, Category="A2")
	void UpdateRotationVectors(); // thunk 0x14538aaa0

	AOneillGravityActor(const FObjectInitializer& ObjectInitializer);

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// Non-reflected members (shipping offsets; ctor 0x1454a5be0)
	FString GravityModifierName;     // shipping +0x378 = GetName() + "_Gravity" (UA2GravityComponent modifier owner name)
	FString OrientationModifierName; // shipping +0x388 = GetName() + "_Orientation"
	bool bLocalPawnInside = false;   // shipping +0x398 last in-volume result of the hard-coded-cylinder test (0x1454ae500)

private:
	// 0x1454ae500 (Tick): hard-coded-cylinder test for every player controller's pawn / spectator pawn, then re-applies gravity.
	void UpdateHardCodedVolume();
	// 0x1454b2340: applies this volume's gravity / orientation modifiers to a pawn.
	void ApplyGravityToPawn(AVRPawn* Pawn);
	// 0x1454b2b70: applies this volume's gravity modifier to a prop gravity component.
	void ApplyGravityToComponent(UA2GravityComponent* GravityComp);
	// 0x1454b3050: hard-coded-cylinder gravity for a spectator pawn (called from 0x1454ae500 only).
	void ApplyGravityToSpectator(ASpectatorCameraManagerPawn* Spectator);
	// 0x1454dcb60: sets the _Gravity / _Orientation modifiers and copies this volume's reorientation settings to the pawn.
	void SetPawnGravityModifiers(AVRPawn* Pawn, const FA2Gravity& Gravity, const FA2Gravity& Orientation);
};

