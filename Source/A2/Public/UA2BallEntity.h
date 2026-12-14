// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UA2Entity.h"
#include "UA2BallEntity.generated.h"

class ABallRenderer;
class ADiscEntity;
class UA2BatchableStaticMeshComponent;
class UPropMovementComponent;
class UPropMovementComponent;

// shipping size 0x128
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2BallEntity : public UA2Entity
{
	GENERATED_BODY()
public:
	UPROPERTY(Transient)
	TObjectPtr<ABallRenderer> BallRenderer; // 0x00D8
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UPropMovementComponent> PropMovement; // 0x00E0
	UPROPERTY(Transient)
	TObjectPtr<ADiscEntity> DiscEntity; // 0x00E8
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UA2BatchableStaticMeshComponent> BallMeshComponent; // 0x00F0

	UA2BallEntity();
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// Non-reflected members (shipping offsets)
	UPropMovementComponent* PropMovementComponent = nullptr; // shipping +0xD0
	uint8 NonReflected_E0[2] = { 0, 0 }; // shipping +0xE0 ([0] = in the ball sim, see SetInBallSim; [1] = renderer easing back onto the ball, AddRenderOffset)
	FVector InitialOwnerLocation = FVector::ZeroVector; // shipping +0xE8 (owner location at BeginPlay; AddRenderOffset keeps it at the latest location)
	bool bNonReflected_100 = false; // shipping +0x100 (cleared in BeginPlay; skips the mesh lookup when set)

	/** shipping 0x1453792f0[22284]: hand the ball to (or take it back from) the ball rollback simulation. */
	void SetInBallSim(bool bInSim);
	/** shipping 0x145379aa0[22284]: after a ball sim frame moved the ball by Offset, shift the spawned renderer with it and ease it back onto the
	 *  ball (VInterpTo at 10/s over one 0.011112 s step); bSnapStart starts the easing (NonReflected_E0[1]). */
	void AddRenderOffset(bool bStartInterpolation, const FVector& Offset);
	/** CL 31419 0x1453cc430 (name INFERRED): the renderer is missing, or its hidden state differs from the disc's. */
	bool NeedsRendererUpdate() const;
	/** CL 31419 0x1453b9220 (name INFERRED; called by the ball sim, ABallSimManager::SimulateFrame): pushes the disc's transform (Alpha of the
	 *  way from the rollback prop's last simulated transform, eased when a render offset is active), outline, hidden state and scale to
	 *  BallRenderer; with bMove false only the flags and scale are applied. */
	void UpdateBallRenderer(float Alpha, bool bMove);
	UPROPERTY()
	float RendererScale = 0.f; // 0x0118
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float MaxDrawDistance = 0.f; // 0x011C
};
