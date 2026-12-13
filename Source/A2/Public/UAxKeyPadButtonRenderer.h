// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UAxBatchRenderer.h"
#include "UAxKeyPadButtonRenderer.generated.h"

class UInstancedStaticMeshComponent;
class UObject;

// shipping size 0xF8
UCLASS(Blueprintable, BlueprintType)
class A2_API UAxKeyPadButtonRenderer : public UAxBatchRenderer
{
	GENERATED_BODY()

public:
	UPROPERTY(Instanced)
	TObjectPtr<UInstancedStaticMeshComponent> ButtonOffISMComponent; // 0x0090
	UPROPERTY(Instanced)
	TObjectPtr<UInstancedStaticMeshComponent> ButtonOnISMComponent; // 0x0098
	UPROPERTY()
	TMap<TWeakObjectPtr<UObject>, TEnumAsByte<EAxKeypadButtonState::Type>> ButtonStateMap; // 0x00A0

	// Non-reflected. Ctor 0x1454e61c0 stores 1. UpdateRenderer shows the two ISMs and hides the source button meshes while
	// it is set (and the reverse when clear). Name inferred; no writer other than the ctor found.
	bool bBatchRenderingEnabled = true; // shipping +0xF0

	// UAxBatchRenderer game virtuals (slots 87..92), all overridden.
	virtual bool RegisterRenderable(AActor* Renderable) override;                         // slot 87 0x145509dd0
	virtual void UnregisterRenderable(AActor* Renderable) override;                       // slot 88 0x145518860
	virtual bool IsRenderableSupported(AActor* Renderable) override;                      // slot 89 0x1454fac00
	virtual bool IsMeshComponentCompatible(UStaticMeshComponent* MeshComponent) override; // slot 90 0x140b9c1f0 (shared "return true")
	virtual void UpdateRenderer() override;                                               // slot 91 0x145519780
	virtual void Initialize(AActor* InOwner, AActor* Renderable) override;                // slot 92 0x1454f9df0

	// Non-virtual factory 0x1454e05f0 (called by UAxBatchRenderingManagerComponent::FindOrCreateRenderer 0x1454f6c60 for
	// AKeypadButton renderables). Name and ownership inferred.
	static UAxBatchRenderer* CreateKeyPadButtonRenderer(AActor* InOwner, AActor* Renderable);
};
