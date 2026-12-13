// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "ALevelEditorGizmoParent.generated.h"

class UActorComponent;
class UMaterialInstance;
class UStaticMeshComponent;

// shipping size 0x2D0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ALevelEditorGizmoParent : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UMaterialInstance> XMat; // 0x02A0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UMaterialInstance> YMat; // 0x02A8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UMaterialInstance> ZMat; // 0x02B0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UMaterialInstance> WhiteMat; // 0x02B8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UMaterialInstance> HoveredMat; // 0x02C0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool IsEnabled = false; // 0x02C8

	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void LevelEditorComponentSpawned(UActorComponent* ActorComponent);
	UFUNCTION(BlueprintCallable, Category="A2")
	void RegisterMeshes(UActorComponent* ActorComponent, const TArray<UStaticMeshComponent*>& X); // thunk 0x1453851b0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetMembersInLESelectable(UActorComponent* ActorComponent, const TArray<UStaticMeshComponent*>& X, const TArray<UStaticMeshComponent*>& Y, const TArray<UStaticMeshComponent*>& Z); // thunk 0x1453855c0

	ALevelEditorGizmoParent();
};
