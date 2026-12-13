// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UAxBatchRenderingManagerComponent.generated.h"

class AActor;
class AStaticMeshActor;
class UAxBatchRenderer;

// shipping size 0xC0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UAxBatchRenderingManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UAxBatchRenderingManagerComponent(); // shipping 0x1454e6160 (default ctor: FObjectInitializer::Get())

	virtual void BeginPlay() override; // slot 118, 0x1454ed780
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 119, 0x144758140 (folded one-jmp Super)
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121, 0x145515db0

	UPROPERTY()
	TObjectPtr<AActor> RenderingManagerActor; // 0x00A8
	UPROPERTY()
	TArray<TObjectPtr<UAxBatchRenderer>> Renderers; // 0x00B0

	UFUNCTION(BlueprintCallable, Category="A2")
	bool RegisterRenderable(AActor* Renderable); // thunk 0x145364820
	UFUNCTION(BlueprintCallable, Category="A2")
	bool RegisterStaticMeshActor(AStaticMeshActor* NewStaticMeshActor); // thunk 0x145364820
	UFUNCTION(BlueprintCallable, Category="A2")
	void UnregisterRenderable(AActor* ExistingRenderable); // thunk 0x145365820
	UFUNCTION(BlueprintCallable, Category="A2")
	void UnregisterStaticMeshActor(AStaticMeshActor* ExistingStaticMeshActor); // thunk 0x145365820


public:
	// shipping 0x1454f6c60: finds the renderer that accepts Renderable (UAxBatchRenderer virtual slot 89) or creates one
	UAxBatchRenderer* FindOrCreateRenderer(AActor* Renderable);


protected:
	// shipping 0x1455117c0 (called by BeginPlay and FindOrCreateRenderer): spawns RenderingManagerActor with a
	// "Batch Renderer Root Component" root if it doesn't exist yet. Name inferred.
	void EnsureRenderingManagerActor();
};
