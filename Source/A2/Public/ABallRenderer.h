// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "ABallRenderer.generated.h"

class UA2BatchableStaticMeshComponent;
class UA2EntityRenderer;
class USceneComponent;
class UStaticMeshComponent;

// shipping size 0x310
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ABallRenderer : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(Transient)
	FBallRendererData LatestData; // 0x02A0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> RootSceneComponent; // 0x02F0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2BatchableStaticMeshComponent> BallMeshComponent; // 0x02F8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> OutlineMeshComponent; // 0x0300
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2EntityRenderer> EntityRenderer; // 0x0308

	ABallRenderer(); // 0x14551f160

	virtual void BeginPlay() override; // slot 114, 0x145525790
	/** CL 31419 0x145523bd0 (name INFERRED; caller UA2BallEntity::UpdateBallRenderer): stores Data, moves the actor to it (bMove, not hidden),
	 *  shows or hides the meshes and applies the scale. */
	void ApplyRenderData(const FBallRendererData& Data, bool bMove);
};
