// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UA2LODComponent.generated.h"

class USceneComponent;
class IA2LODChild;

// shipping size 0x120
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2LODComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	bool bManualLOD = false; // 0x00A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float LODRadius = 0.f; // 0x00B4
	UPROPERTY()
	int32 CurrentLODLevel = 0; // 0x00B8
	UPROPERTY()
	TMap<TObjectPtr<USceneComponent>, FDetachedLODChildInfo> DetachedChildren; // 0x00D0

	UFUNCTION(BlueprintPure, Category="A2")
	int32 GetCurrentLODLevel() const; // thunk 0x143933ec0

	UA2LODComponent();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** shipping 0x14557ab50 (name from its log text "RegisterChild: ...", A2\Private\Utils\A2LODComponent.cpp:58/64). */
	void RegisterChild(IA2LODChild* Child);
	/** shipping 0x145594e70 (name inferred, counterpart of RegisterChild). */
	void UnregisterChild(IA2LODChild* Child);
	/** shipping 0x1454c3f00[22284] (name inferred; caller UA2PlayerEntity::UpdatePlayerRenderer 0x145416000[22284]): stores the LOD state and forwards it to every child. */
	void UpdateLOD(float Distance, bool bInView);
	/** shipping 0x1454a7840[22284] (mc helper #46; name INFERRED): parks Child (detached, hidden, moved to (1000, 0, -100000)) and records it in DetachedChildren. */
	void DetachLODChild(USceneComponent* Child, bool bHide);
	/** shipping 0x1454bd7a0[22284] (mc helper #46; name INFERRED): restores a child parked by DetachLODChild. */
	void ReattachLODChild(USceneComponent* Child);

public:
	/** +0xAC: distance last passed to OnLODUpdated (read directly by UPropMovementComponent::TickComponent 0x14548c660). */
	float GetLODDistance() const { return UnknownAC; }
	/** +0xB0: in-view flag last passed to OnLODUpdated (read by UA2PhysicsSync::OnRep_Data 0x14547ee60). */
	bool IsInView() const { return bUnknownB0; }

protected:
	// non-reflected (shipping offsets; defaults from ctor 0x14555ec00)
	float UnknownAC = -1.f;      // +0xAC
	bool bUnknownB0 = true;      // +0xB0
	TArray<IA2LODChild*> LODChildren; // +0xC0 (RegisterChild 0x14557ab50 / UnregisterChild 0x145594e70; label, class not laid out to shipping)
};
