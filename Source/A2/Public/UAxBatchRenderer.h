// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UObject/NoExportTypes.h"
#include "UAxBatchRenderer.generated.h"

class AActor;
class UInstancedStaticMeshComponent;
class UObject;
class UStaticMeshComponent;

// shipping size 0x90
UCLASS(Blueprintable, BlueprintType)
class A2_API UAxBatchRenderer : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<AActor> Owner; // 0x0028
	UPROPERTY()
	TMap<TObjectPtr<UObject>, FAxBatchRenderMeshDesc> RegisteredMeshes; // 0x0030
	UPROPERTY(Instanced)
	TObjectPtr<UInstancedStaticMeshComponent> ISMComponent; // 0x0080

	// Non-reflected. Set by Register/Unregister/stale removal, consumed and cleared by UpdateRenderer (ctor 0x1454e6100 stores 1).
	bool bInstancesDirty = true; // shipping +0x88

	// Game virtuals introduced here (primary vtable slots 87..92, in slot order). Names are inferred from behaviour and
	// callers: UAxBatchRenderingManagerComponent::RegisterRenderable/UnregisterRenderable forward to 87/88 and
	// FindOrCreateRenderer queries 89. Every slot is overridden by UAxKeyPadButtonRenderer.
	virtual bool RegisterRenderable(AActor* Renderable);                         // slot 87 0x145509ba0
	virtual void UnregisterRenderable(AActor* Renderable);                       // slot 88 0x1455186d0
	virtual bool IsRenderableSupported(AActor* Renderable);                      // slot 89 0x1454fab90
	virtual bool IsMeshComponentCompatible(UStaticMeshComponent* MeshComponent); // slot 90 0x1454fa890
	virtual void UpdateRenderer();                                               // slot 91 0x145519040
	virtual void Initialize(AActor* InOwner, AActor* Renderable);                // slot 92 0x1454f9ad0

	// Non-virtual factory 0x1454e0410 (called by UAxBatchRenderingManagerComponent::FindOrCreateRenderer 0x1454f6c60
	// for AStaticMeshActor renderables). Name and ownership inferred.
	static UAxBatchRenderer* CreateStaticMeshRenderer(AActor* InOwner, AActor* Renderable);

	// Global uint32 0x149d7c5b8: post-incremented by the renderer factories (0x1454e0410, keypad 0x1454e05f0) and
	// printed into the ISM name by Initialize. Name inferred.
	static uint32 RendererCounter;
};
