// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AAProgressionTypes.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "UObject/NoExportTypes.h"
#include "AA2KioskActor.generated.h"

class AActor;
class UBoxComponent;
class UPrimitiveComponent;
class USceneComponent;
class UWidgetComponent;

// shipping size 0x2F0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2KioskActor : public AActor
{
	GENERATED_BODY()
public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FDelegateApproachKiosk);
	UPROPERTY(BlueprintAssignable, BlueprintCallable)
	FDelegateApproachKiosk OnApproachKiosk; // 0x02A0
	UPROPERTY(BlueprintAssignable, BlueprintCallable)
	FDelegateApproachKiosk OnLeaveKiosk; // 0x02B0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bAffectsPawnWidgetInteraction = false; // 0x02C0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	FGuid KioskGuid; // 0x02C4
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<USceneComponent> RootSceneComponent; // 0x02D8
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> PlayerCanInteractBoxComponent; // 0x02E0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UWidgetComponent> WidgetComponent; // 0x02E8

	UFUNCTION()
	void OnPlayerCanInteractBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x145323730
	UFUNCTION()
	void OnPlayerCanInteractEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x145323990
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void SetGlyphColors(const FA2GlyphColors& GlyphColors);
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void SetQuestLines(const TArray<FGuid>& Guids, const FString& Header, const FString& PreviousHeader, const FString& RewardHeader);

	AA2KioskActor();

	virtual void BeginPlay() override;

	// Game-introduced virtuals (shipping vtable slots 227 / 228). Names are guesses.
	virtual void OnPlayerStoppedInteracting();
	virtual void OnPlayerStartedInteracting();
	UFUNCTION(BlueprintCallable, Category="A2")
	void ShowWidget(); // thunk 0x14349d700
};
