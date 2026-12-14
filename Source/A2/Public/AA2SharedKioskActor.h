// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "UObject/NoExportTypes.h"
#include "AA2SharedKioskActor.generated.h"

class AActor;
class UAxWidgetCoreComponent;
class UBoxComponent;
class UMaterialInterface;
class UPrimitiveComponent;
class USceneComponent;
class UUserWidget;

// shipping size 0x308
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2SharedKioskActor : public AActor
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FA2SharedKioskDelegate);
	UPROPERTY(BlueprintAssignable, BlueprintCallable)
	FA2SharedKioskDelegate OnApproach; // 0x02A0
	UPROPERTY(BlueprintAssignable, BlueprintCallable)
	FA2SharedKioskDelegate OnLeave; // 0x02B0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bAffectsPawnWidgetInteraction = false; // 0x02C0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<UUserWidget> WidgetClass; // 0x02C8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float WidgetCullDistance = 0.f; // 0x02D0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FVector2D WidgetDrawSize; // 0x02D8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UMaterialInterface> WidgetMaterial; // 0x02E8
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> PlayerCanInteractBoxComponent; // 0x02F0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Instanced, Category="A2")
	TObjectPtr<UAxWidgetCoreComponent> WidgetCoreComponent; // 0x02F8
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<USceneComponent> WidgetTargetComponent; // 0x0300

	UFUNCTION()
	void OnPlayerCanInteractBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x14533c570
	UFUNCTION()
	void OnPlayerCanInteractEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x14533c7d0

	AA2SharedKioskActor(); // 0x14542b1d0
	virtual void BeginPlay() override; // 0x145434900

	// vtable slot 227 (new in this class), 0x145452b90: shows the widget at WidgetTargetComponent or returns it. Name INFERRED.
	virtual void SetWidgetShown(bool bShown);
};
