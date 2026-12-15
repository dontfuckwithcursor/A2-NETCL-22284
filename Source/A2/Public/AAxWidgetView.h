// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AAxWidgetView.generated.h"

class UAxWidgetCoreComponent;
class UMaterialInstance;
class UMaterialInstanceDynamic;
class USceneComponent;
class UStaticMeshComponent;

// shipping size 0x2C8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AAxWidgetView : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(Instanced)
	TObjectPtr<UAxWidgetCoreComponent> MainWidget; // 0x02A0
	UPROPERTY(Instanced)
	TObjectPtr<USceneComponent> Root; // 0x02A8
	UPROPERTY(EditAnywhere, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> PlaneMesh; // 0x02B0
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UMaterialInstance> ParentMaterial; // 0x02B8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UMaterialInstanceDynamic> DynMat; // 0x02C0

	AAxWidgetView(); // 0x14555d500
	virtual void Tick(float DeltaSeconds) override; // 0x1455906e0

	UFUNCTION()
	void CopyWidgetRT(); // thunk 0x14535d4e0
	UFUNCTION()
	void Disable(); // thunk 0x14535d5c0
	UFUNCTION()
	void Enable(); // thunk 0x14535d600
	UFUNCTION()
	void SetParentMaterial(UMaterialInstance* Material); // thunk 0x14535e130
};
