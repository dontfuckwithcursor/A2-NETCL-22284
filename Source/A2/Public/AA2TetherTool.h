// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AA2ToolBase.h"
#include "Engine/HitResult.h"
#include "AA2TetherTool.generated.h"

class UA2SoundComponent;
class UAkAudioEvent;
class UArrowComponent;
class USceneComponent;
class USphereComponent;

// shipping size 0x480
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2TetherTool : public AA2ToolBase
{
	GENERATED_BODY()
public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTetherMaxDistanceChanged, float, NewMaxDistance);
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> TetherPullOutSound; // 0x0308
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StartTetherReelInSound; // 0x0310
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StartTetherReelOutSound; // 0x0318
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StopTetherReelInSound; // 0x0320
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StopTetherReelOutSound; // 0x0328
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> TetherShootSound; // 0x0330
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UArrowComponent> ArrowComponent; // 0x0340
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> SoundComponent; // 0x0348
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USphereComponent> TetherAttachPoint; // 0x0350
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> TetherTracePreviewComponent; // 0x0358
	UPROPERTY(ReplicatedUsing=OnRep_AdjustedMaxDistance)
	float AdjustedMaxDistance = 0.f; // 0x0360
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	ETetherDeployMethod DeployMethod; // 0x0365
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	float FiredTetherMaxDistance = 0.f; // 0x0368
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	float HeldTetherMaxDistance = 0.f; // 0x036C
	UPROPERTY(BlueprintAssignable)
	FOnTetherMaxDistanceChanged OnTetherMaxDistanceChanged; // 0x0370
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	float SpoolRate = 0.f; // 0x0380
	UPROPERTY(ReplicatedUsing=OnRep_WallHit)
	FHitResult WallHit; // 0x0388

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION()
	void OnRep_AdjustedMaxDistance(); // thunk 0x14534d5e0
	UFUNCTION()
	void OnRep_WallHit(); // thunk 0x14534d620

	// ---- native (vtable 0x148590e08) ----
	AA2TetherTool(const FObjectInitializer& ObjectInitializer); // 0x14555c3b0
	virtual void BeginPlay() override;                       // slot 114, 0x14302f0a0 (jmp AActor::BeginPlay)
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 115, 0x14556a7e0
	virtual void Tick(float DeltaSeconds) override;          // slot 158, 0x1455903a0
	virtual void AttachToPawn() override;                    // slot 229, 0x1455632f0
	virtual bool HasActiveGrabComponent(bool bSuperRelevant) const override; // slot 230, 0x145571bc0
	virtual bool Unknown231() const override;                // slot 231, 0x14534bdb0 (bTetherAttached)
	virtual void OnTriggerPressed() override;                // slot 232, 0x145578c60
	virtual void OnTriggerReleased() override;               // slot 233, 0x145578ce0
	virtual void OnGrabbed(UGrabComponent* GrabComponent) override;  // slot 234, 0x145573a60
	virtual void OnReleased(UGrabComponent* GrabComponent) override; // slot 235, 0x1455776a0

protected:
	/** 0x145585300 (OnRep_WallHit, ServerSetTetherAttached, the trigger handlers): non-authority forwards Hit to the server, then WallHit = Hit
	 *  and the tether attaches (blocking hit) or releases. */
	void ApplyWallHit(const FHitResult& Hit);
	/** 0x1454a6c10[22284] ("Deploying tether"). */
	void AttachTether();
	/** 0x1454c13c0[22284] ("Retracting tether"). */
	void ReleaseTether();
	/** 0x1454ce130[22284]: while attached, the holder is pulled toward the attach point by 10x the excess over AdjustedMaxDistance (pawn
	 *  ConstantAcceleration +0x1C38), and a pawn the attach point hangs on gets the opposite pull. */
	void ApplyTetherForce();
	/** 0x1454c7460[22284] (also the body of OnRep_AdjustedMaxDistance 0x145577c90): a locally held client forwards the value to the server. */
	void SetAdjustedMaxDistance(float NewMaxDistance);
	/** 0x145569c60: visibility trace of Distance along the arrow; a hit becomes WallHit and shows the preview point (arrow yellow), a miss
	 *  clears WallHit and hides it (arrow red). Returns whether it hit. */
	bool UpdateTracePreview(float Distance);

	bool bTetherAttached = false; // shipping +0x430
public:
	UFUNCTION(Server, Reliable)
	void Server_Destroy(); // thunk 0x14534db20
	UFUNCTION(Server, Unreliable)
	void Server_SetAdjustedMaxDistance(const float NewMaxDistance); // thunk 0x14534db60
	UFUNCTION(Server, Reliable)
	void Server_SetTetherAttached(const FHitResult& HitResult); // thunk 0x14534dbf0
};
