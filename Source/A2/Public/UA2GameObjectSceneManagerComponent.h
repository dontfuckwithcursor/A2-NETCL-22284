// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UObject/NoExportTypes.h"
#include "UA2GameObjectSceneManagerComponent.generated.h"

class AActor;
class UA2SceneGameObject;
class UA2SceneGameObjectRenderer;
class UStaticMeshComponent;

// shipping size 0xF0
UCLASS(Blueprintable, BlueprintType, Config=Engine, EditInlineNew)
class A2_API UA2GameObjectSceneManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TArray<TObjectPtr<UA2SceneGameObject>> GameObjectScene; // 0x00A8
	UPROPERTY()
	TArray<TObjectPtr<UA2SceneGameObjectRenderer>> SceneGameObjectRenderers; // 0x00B8
	UPROPERTY()
	TObjectPtr<AActor> ActorForRendering; // 0x00C8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector ActorForRenderingLocation; // 0x00D0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bEnableGameObjectScene = false; // 0x00E8

	UFUNCTION(BlueprintCallable, Category="A2")
	void RegisterGameObject(UStaticMeshComponent* A2StaticMeshComponent, bool bNeedsCosmetics); // thunk 0x14531a770
	UFUNCTION(BlueprintCallable, Category="A2")
	static void RegisterGameObjectNoManager(UStaticMeshComponent* A2StaticMeshComponent, bool bNeedsCosmetics); // thunk 0x14531a840
	UFUNCTION(BlueprintCallable, Category="A2")
	void UnregisterGameObject(UStaticMeshComponent* A2StaticMeshComponent); // thunk 0x14531aba0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void UnregisterGameObjectNoManager(UStaticMeshComponent* A2StaticMeshComponent); // thunk 0x14531ac30

	UA2GameObjectSceneManagerComponent(); // 0x145465ec0 (ictor 0x145317cc0)

	// vtable 0x14853af88 (149 slots, same length as UActorComponent): only these three slots and the destructor (0x145318610, members only) differ.
	virtual void BeginPlay() override;                                                                                        // slot 118: 0x144752a70 (ICF'd Super-only thunk)
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;                                                  // slot 119: 0x145477040
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121: 0x14548a1f0

protected:
	// Non-virtual helpers (names inferred).
	/** 0x14547c280: finds the 'CharacterLightingLocation' tagged actor or spawns one at ActorForRenderingLocation. */
	void EnsureActorForRendering();
	/** 0x1453e7470[22284]: new ISM component on ActorForRendering + its renderer object; nullptr if the mesh has no LODs. */
	UA2SceneGameObjectRenderer* CreateRenderer(UStaticMeshComponent* A2StaticMeshComponent, bool bHasCosmetic, bool bIsBatchable);
	/** 0x1453e15e0[22284]: pushes each renderer's visible counts per LOD to its ISM component and resets the write cursors. */
	void UpdateRendererInstanceCounts();
};
