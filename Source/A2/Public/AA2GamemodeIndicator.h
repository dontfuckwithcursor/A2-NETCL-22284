// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AA2GamemodeIndicator.generated.h"

class AGamemodesTracker;
class UA2GamemodeOptimizerComponent;
class UAxTextRenderComponent;

// shipping size 0x2D8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2GamemodeIndicator : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TArray<FString> ArenasToDisplay; // 0x02A0
	UPROPERTY(Instanced)
	TObjectPtr<UA2GamemodeOptimizerComponent> OptimizerComponent; // 0x02B0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UAxTextRenderComponent> GamemodeDisplayText; // 0x02B8
	UPROPERTY()
	TObjectPtr<AGamemodesTracker> GamemodesTracker; // 0x02C0
	UPROPERTY(EditAnywhere, Category="A2")
	float BoardUpdateRate = 0.f; // 0x02C8

	UFUNCTION()
	void UpdateBoard(); // thunk 0x14531acb0

	AA2GamemodeIndicator(); // 0x1453df8f0
	virtual void BeginPlay() override; // 0x1453e9eb0
	virtual void Tick(float DeltaSeconds) override; // 0x14541ba40

private:
	// 0x1453f9050: GamemodesTracker = the last AGamemodesTracker in the world.
	void FindGamemodesTracker();

	FTimerHandle UpdateBoardTimerHandle; // +0x2D0 (non-reflected)
};
