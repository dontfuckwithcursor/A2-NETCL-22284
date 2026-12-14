// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "HAL/CriticalSection.h"
#include "Subsystems/WorldSubsystem.h"
#include "UA2VisualEffectsSubsystem.generated.h"

class AVRPawn;
class UInstancedStaticMeshComponent;
class USceneComponent;

// shipping size 0x248
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2VisualEffectsSubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()
public:
	// Non-reflected (mc helper #13): guards every map below (ctor 0x145351260 InitializeCriticalSection(+0x48), spin 4000).
	FCriticalSection CriticalSection; // +0x48 (0x28 bytes)
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bDestroyUnusedInstancedStaticMeshComponents = false; // 0x0068
	UPROPERTY(Transient)
	TMap<FA2VisualEffectsMeshKey, TObjectPtr<UInstancedStaticMeshComponent>> InstancedStaticMeshComponents; // 0x0070
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bLogIsm = false; // 0x00C0
	UPROPERTY(Transient)
	TObjectPtr<AVRPawn> LocalVRPawn; // 0x00C8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bShouldCreateSubsystem = false; // 0x00D0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	int32 EffectsQualityLevelRequiredForMeshEffects = 0; // 0x00D4
	UPROPERTY(EditDefaultsOnly, Category="A2")
	int32 MaximumNumberOfMeshEffectsPerType = 0; // 0x00D8
	UPROPERTY(Transient)
	TMap<TObjectPtr<UInstancedStaticMeshComponent>, FA2VisualEffectsMeshPropertiesArray> MeshEffects; // 0x00E0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bLogMeshEffects = false; // 0x0130
	UPROPERTY(EditDefaultsOnly, Category="A2")
	int32 EffectsQualityLevelRequiredForSlideBraking = 0; // 0x0134
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bLogSlideBraking = false; // 0x0138
	UPROPERTY(Transient)
	TMap<TObjectPtr<USceneComponent>, FA2VisualEffectsSlideBrakeProperties> SlideBrakingHands; // 0x0140
	UPROPERTY(EditDefaultsOnly, Category="A2")
	int32 EffectsQualityLevelRequiredForSpeedLines = 0; // 0x0190
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bLogSpeedLines = false; // 0x0194
	UPROPERTY(Transient)
	TMap<TObjectPtr<AVRPawn>, FA2VisualEffectsSpeedLinesProperties> SpeedLines; // 0x0198
	UPROPERTY(EditDefaultsOnly, Category="A2")
	int32 EffectsQualityLevelRequiredForTrails = 0; // 0x01E8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bLogTrails = false; // 0x01EC
	UPROPERTY(EditDefaultsOnly, Category="A2")
	int32 MaximumNumberOfTrails = 0; // 0x01F0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float MaximumRenderDistanceSquaredForTrails = 0.f; // 0x01F4
	UPROPERTY(Transient)
	TMap<TObjectPtr<USceneComponent>, FA2VisualEffectsTrailProperties> Trails; // 0x01F8

	UFUNCTION(BlueprintCallable, Category="A2")
	void AddMeshEffect(const FA2VisualEffectsMeshProperties& VisualEffectsMeshProperties); // thunk 0x145352da0
	UFUNCTION(BlueprintCallable, Category="A2")
	void AddMeshEffectWithCustomData(const FA2VisualEffectsMeshProperties& VisualEffectsMeshProperties, const TArray<float>& CustomData); // thunk 0x145352ef0
	UFUNCTION(BlueprintCallable, Category="A2")
	void AddTrailingComponent(USceneComponent* Component, const FA2VisualEffectsTrailProperties& VisualEffectsTrailProperties); // thunk 0x145353090
	UFUNCTION(BlueprintCallable, Category="A2")
	bool GetComponentIsTrailing(USceneComponent* Component); // thunk 0x145353200
	UFUNCTION(BlueprintCallable, Category="A2")
	void RemoveTrailingComponent(USceneComponent* Component); // thunk 0x145353ec0

	// ctor 0x145351260 (inlined into InternalConstructor; parent default ctor 0x143f5ca70)
	UA2VisualEffectsSubsystem();

	// USubsystem / UWorldSubsystem
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override; // slot 87, 0x145585f70
	virtual void Deinitialize() override;                             // slot 89, 0x1454a6b80[22284]
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;           // slot 91, 0x1454ba930[22284]

	// FTickableGameObject (secondary vtable 0x14859c130)
	virtual void Tick(float DeltaTime) override;          // slot 0, 0x145590de0
	virtual bool IsTickable() const override;              // slot 2, 0x1453528d0
	virtual TStatId GetStatId() const override;            // slot 4, 0x140fc6070

	// Non-UFUNCTION API (called by AVRPawn::BeginPlay 0x1454dee17[22284] / AVRPawn::EndPlay 0x1454e8006[22284])
	void AddSpeedLiningComponent(AVRPawn* Pawn, const FA2VisualEffectsSpeedLinesProperties& SpeedLinesProperties); // 0x14549da10[22284]
	void RemoveSpeedLiningComponent(AVRPawn* Pawn); // 0x1454c0110[22284]
	bool GetPawnIsSpeedLining(AVRPawn* Pawn);       // 0x1454b07e0[22284]
	// CL 31419 (callers APlayerRenderer::SetSlideBrakeHandVFX 0x1454d6340 and 6 more for the remove); names INFERRED.
	void AddSlideBrakingHand(AVRPawn* Pawn, USceneComponent* Hand, bool bRightHand, const FA2VisualEffectsSlideBrakeProperties& Properties); // 0x145561e30
	void RemoveSlideBrakingHand(USceneComponent* Hand); // 0x14557c310

private:
	UInstancedStaticMeshComponent* CreateInstancedStaticMeshComponentIfNotExisting(const FA2VisualEffectsMeshKey& StaticMeshKey); // 0x1454af420[22284]
	void DestroyUnusedInstancedStaticMeshComponents(); // 0x145568f60
	void TickMeshEffects(float DeltaTime);  // 0x145591b80
	void TickSlideBraking();                // 0x145592150
	void TickSpeedLines(float DeltaTime);   // 0x145592b80
	void TickTrails(float DeltaTime);       // 0x145593960
};
