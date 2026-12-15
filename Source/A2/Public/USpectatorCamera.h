// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UObject/NoExportTypes.h"
#include "Misc/Optional.h"
#include "USpectatorCamera.generated.h"

class AModuleSlot;
class ASpectatorCameraManagerPawn;
class UCameraLoader;

// shipping size 0x2A0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API USpectatorCamera : public UActorComponent
{
	GENERATED_BODY()

public:
	USpectatorCamera(); // ctor 0x145520c30
	UPROPERTY()
	FVector cameraPosition; // 0x00A8
	UPROPERTY()
	FQuat cameraRotation; // 0x00C0
	UPROPERTY()
	float fieldOfView = 0.f; // 0x00E0

	// Struct-relative offsets (verified: FollowCamera 0x14552c570 writes it through rdi = this+0x1C0). size 0x70, align 16.
	struct FFollowTransition
	{
		float PositionBlendTime = 0.5f;            // +0x00
		float RotationBlendTime = 0.5f;            // +0x04
		float FieldOfViewBlendTime = 0.5f;         // +0x08
		double StartTime = 0.0;                    // +0x10 (UWorld::TimeSeconds)
		FVector StartPosition = FVector::ZeroVector; // +0x18
		FQuat StartRotation = FQuat::Identity;     // +0x30
		float StartFieldOfView = 0.f;              // +0x50
		FString Name;                              // +0x58
		USpectatorCamera* FromCamera = nullptr;    // +0x68
	};

	// Non-reflected state (layout: nfix #1, asserted in Generated\A2LayoutAsserts.cpp). Ctor 0x145520c30 constructs SEVEN
	// multicast delegates at +0xE8..+0x178 (stride 0x18; CompactionThreshold = 2 stored at +0x10 of each). +0x100 / +0x118 have no
	// identified user (NOTE: signature not recoverable; any TMulticastDelegate has this layout).
	// +0xE8: BeginPlay 0x145526260 binds a lambda taking the transition by value (functor 0x14856E168[22284] frees its FString +0x58). Name INFERRED.
	TMulticastDelegate<void(FFollowTransition)> UnknownDelegate_0E8;  // shipping +0x0E8 (transition begin; ULuauCameraPlugin forwards it to the script's onTransitionBegin)
	TMulticastDelegate<void(FFollowTransition)> UnknownDelegate_100;  // shipping +0x100 (transition end, broadcast by ASpectatorCameraManagerPawn::Tick 0x145526550; -> onTransitionEnd)
	FSimpleMulticastDelegate UnknownDelegate_118;  // shipping +0x118
	FSimpleMulticastDelegate OnFollowerAdded;      // shipping +0x130 (broadcast on the target when a camera starts following it)
	FSimpleMulticastDelegate OnFollowerRemoved;    // shipping +0x148 (broadcast on the target when a follower leaves)
	FSimpleMulticastDelegate OnStartedFollowing;   // shipping +0x160
	FSimpleMulticastDelegate OnStoppedFollowing;   // shipping +0x178
	TObjectPtr<ASpectatorCameraManagerPawn> ManagerPawn = nullptr; // shipping +0x190 (non-reflected raw pointer; receives SetHideNearestHead)

	UPROPERTY()
	float positionSmoothing = 0.f; // 0x0198
	UPROPERTY()
	float rotationSmoothing = 0.f; // 0x019C
	UPROPERTY()
	float fieldOfViewSmoothing = 0.f; // 0x01A0
	UPROPERTY()
	float rotationDeadzone = 0.f; // 0x01A4
	UPROPERTY()
	bool isCameraActive = false; // 0x01A8
	int32 FollowerCount = 0;     // shipping +0x1AC (0x14546414d[22284] `inc dword [rsi+0x1ac]`)
	UPROPERTY()
	bool _LuauIsFollowed = false; // 0x01B0

	TOptional<FFollowTransition> Transition;       // shipping +0x1C0 (IsSet byte +0x230; 0x14546432c[22284] `lea rdi,[rbx+0x1c0]`)

	UPROPERTY()
	bool _LuauIsTransitioning = false; // 0x0240
	UPROPERTY(Instanced)
	TObjectPtr<USpectatorCamera> followedCamera; // 0x0248
	UPROPERTY(Instanced)
	TObjectPtr<UCameraLoader> CameraLoader; // 0x0250
	UPROPERTY()
	float LuauNearClipppingPlane = 0.f; // 0x0258
	UPROPERTY()
	bool _LuauShowNameTags = false; // 0x025C
	UPROPERTY()
	bool HideNearestHead = false; // 0x025D
	uint8 Pad_025E[0x2] = {};     // shipping +0x25E..+0x25F (no access identified)
	FVector SmoothedPositionVelocity = FVector::ZeroVector; // shipping +0x260 (TickComponent 0x145553700 spring state)
	FVector SmoothedRotationVelocity = FVector::ZeroVector; // shipping +0x278 (rotator-space spring velocity, degrees)
	float CurrentFieldOfView = 0.f; // shipping +0x290 (0x14533db05[22284] `mov eax,[rcx+0x290]`)
	float FieldOfViewVelocity = 0.f; // shipping +0x294

	UFUNCTION()
	bool _LuauGetShowNameTags(); // thunk 0x145398c20
	UFUNCTION()
	void _LuauSetShowNameTags(bool Visible); // thunk 0x145398c50
	UFUNCTION()
	FRayHit CastRay(const FVector& Start, const FVector& End) const; // thunk 0x145397060
	UFUNCTION()
	FRayHit CastRayFromMouse() const; // thunk 0x145397190
	UFUNCTION()
	void FollowCamera(const USpectatorCamera* camera); // thunk 0x1453972c0
	UFUNCTION()
	AModuleSlot* GetClosestGamemodeSlot(); // thunk 0x145397350
	UFUNCTION()
	float GetCurrentFieldOfView() const; // thunk 0x145397380
	UFUNCTION()
	float GetNearClippingPlane(); // thunk 0x1453973a0
	UFUNCTION()
	FVector GetSmoothedPosition(); // thunk 0x145397440
	UFUNCTION()
	FQuat GetSmoothedRotation(); // thunk 0x145397480
	UFUNCTION()
	bool IsFollowed() const; // thunk 0x1453979f0
	UFUNCTION()
	bool IsTransitioning() const; // thunk 0x145397a20
	UFUNCTION()
	void LookAt(const FVector& Target, const FVector& UpVector); // thunk 0x145397a50
	UFUNCTION()
	void LookAtBasic(const FVector& Target); // thunk 0x145397b40
	UFUNCTION()
	void SetHideNearestHead(bool Value); // thunk 0x1453984f0
	UFUNCTION()
	void SetNearClippingPlane(float Value); // thunk 0x145398990

	virtual void BeginPlay() override;                                       // 0x145526260
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // 0x14552ba30
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // 0x145553700
};
