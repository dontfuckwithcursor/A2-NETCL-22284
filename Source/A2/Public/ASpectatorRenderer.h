// @wip ctor 0x14551f820 and BeginPlay 0x145525bf0 done; EndPlay 0x1450d22f0 not declared yet
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "ASpectatorRenderer.generated.h"

class ASpectatorCameraManagerPawn;
class UA2EntityRenderer;
class UAxTextRenderComponent;
class USceneComponent;

// shipping size 0x2E0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ASpectatorRenderer : public AActor
{
	GENERATED_BODY()

public:
	// shipping ctor 0x14551f820 (ictor 0x14539a4d0); default ctor (AActor::AActor() 0x1434e0cc0 called with `this` only)
	ASpectatorRenderer();

	UPROPERTY()
	TObjectPtr<ASpectatorCameraManagerPawn> SpectatorPawn; // 0x02A0
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<USceneComponent> HeadMesh; // 0x02A8
	UPROPERTY(Instanced)
	TObjectPtr<USceneComponent> RootSceneComponent; // 0x02B0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UAxTextRenderComponent> NametagComponent; // 0x02B8
	UPROPERTY(EditDefaultsOnly, Instanced, Category="A2")
	TObjectPtr<UA2EntityRenderer> EntityRenderer; // 0x02C0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bIsLocalPlayer = false; // 0x02C8
	UPROPERTY()
	FString CurrentName; // 0x02D0

	// 0x14549e4d0[22284]: K2_SetActorLocationAndRotation(Data.position, Data.rotation, no sweep, no teleport). Name INFERRED.
	void SetSpectatorTransform(const FReplicatedTransformData& Data);
	// 0x1454c7350[22284]: name tag text = Name unless local / unchanged (case-insensitive vs CurrentName). Name INFERRED.
	void SetSpectatorName(const FString& Name);
	// CL 31419 0x14554d430: root visibility (propagated) and the name tag's fork hidden bit 0x40. Name INFERRED.
	void SetSpectatorVisible(bool bVisible);

	virtual void BeginPlay() override; // slot 114, 0x145525bf0
};
