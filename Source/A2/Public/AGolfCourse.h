// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AGolfCourse.generated.h"

class AGolfCup;
class AGolfHole;
class AGolfTee;
class AVRPawn;

// shipping size 0x310
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AGolfCourse : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TEnumAsByte<EGolfClientMode> ClientMode; // 0x02A0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TArray<TObjectPtr<AGolfHole>> GolfHoles; // 0x02A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 CurrentHoleIndex = 0; // 0x02B8
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TMap<TObjectPtr<AGolfTee>, TObjectPtr<AGolfHole>> TeeToHole; // 0x02C0

	UFUNCTION(BlueprintCallable, Category="A2")
	void ActivateNextHole(int32 LastScore); // thunk 0x14537a050
	UFUNCTION()
	void ReceiveBallInCup(AGolfCup* Cup, int32 Score); // thunk 0x14537b3c0
	UFUNCTION()
	void ReceiveHeartBallDestroyed(AVRPawn* OwningPawn); // thunk 0x14537b490
	UFUNCTION()
	void ReceiveTeeActivated(AGolfTee* Tee); // thunk 0x14537b520
	UFUNCTION(BlueprintCallable, Category="A2")
	void ResetBallToTee(int32 HoleIndex); // thunk 0x14537b5b0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ShowAllCups(); // thunk 0x14531db40
	UFUNCTION(BlueprintCallable, Category="A2")
	void ShowAllTees(); // thunk 0x14537bc10

	AGolfCourse();

	virtual void BeginPlay() override;
};
