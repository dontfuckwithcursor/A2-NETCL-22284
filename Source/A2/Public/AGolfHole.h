// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/EngineTypes.h"
#include "GameFramework/Actor.h"
#include "AGolfHole.generated.h"

class AActor;
class AGolfCourse;
class AGolfCup;
class AGolfTee;
class AVRPawn;
class USceneComponent;
class UStaticMeshComponent;

// shipping size 0x300
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AGolfHole : public AActor
{
	GENERATED_BODY()

public:
	AGolfHole(const FObjectInitializer& ObjectInitializer);
	virtual void PostInitializeComponents() override;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGolfHoleTeeActivatedDelegate, AGolfHole*, Hole, AGolfTee*, Tee);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FGolfHoleDelegate, AGolfHole*, Hole);
	UPROPERTY(BlueprintAssignable)
	FGolfHoleTeeActivatedDelegate OnTeeActivated; // 0x02A0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> RootScene; // 0x02B0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> StartPlayingTrigger; // 0x02B8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FText HoleTitle; // 0x02C0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<AGolfCourse> ParentCourse; // 0x02D0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<AGolfTee> StartingTee; // 0x02D8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<TObjectPtr<AGolfCup>> EndingCups; // 0x02E0
	UPROPERTY(BlueprintReadWrite, Category="A2")
	int32 CompletedScore = 0; // 0x02F0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 ParScore = 0; // 0x02F4
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 PlayerCount = 0; // 0x02F8

	UFUNCTION(BlueprintCallable, Category="A2")
	void CompletedHole(int32 NewScore); // thunk 0x14537a1b0
	UFUNCTION(BlueprintCallable, Category="A2")
	void DeactivateHole(); // thunk 0x14537a260
	UFUNCTION(BlueprintCallable, Category="A2")
	void DecrementPlayerCount(); // thunk 0x14537a280
	UFUNCTION(BlueprintCallable, Category="A2")
	void IncrementPlayerCount(); // thunk 0x14537a4f0
	UFUNCTION()
	void OnPawnEndPlay(AActor* Actor, EEndPlayReason::Type EndPlayReason); // thunk 0x14537ab00
	UFUNCTION()
	void OnPlayerCountChanged(); // thunk 0x14531db40
	UFUNCTION(BlueprintCallable, Category="A2")
	void ResetBallToTee(); // thunk 0x14537b640
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetCupOutlineVisibility(bool Show); // thunk 0x145357e20
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetEnableCupHUDIndicator(bool Enable); // thunk 0x145357e20
	UFUNCTION(BlueprintCallable, Category="A2")
	void StartListenToEndPlay(AVRPawn* Pawn); // thunk 0x14537bc30
	UFUNCTION(BlueprintCallable, Category="A2")
	void StopListenToEndPlay(AVRPawn* Pawn); // thunk 0x14537bcc0
};
