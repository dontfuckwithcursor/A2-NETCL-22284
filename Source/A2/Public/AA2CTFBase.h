// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "UObject/NoExportTypes.h"
#include "AA2CTFBase.generated.h"

class AA2CTFManager;
class AActor;
class ACTFBall;
class UPrimitiveComponent;
class USphereComponent;

// shipping size 0x2D0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2CTFBase : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USphereComponent> TeamBoundary; // 0x02A0
	UPROPERTY(BlueprintReadOnly, Replicated, Category="A2")
	TObjectPtr<ACTFBall> Flag; // 0x02A8
	UPROPERTY(BlueprintReadOnly, Replicated, Category="A2")
	TObjectPtr<AA2CTFManager> Manager; // 0x02B0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<TObjectPtr<ACTFBall>> ContainedFlags; // 0x02B8
	UPROPERTY(BlueprintReadOnly, Replicated, Category="A2")
	FColor TeamColor; // 0x02C8
	UPROPERTY(BlueprintReadOnly, Replicated, Category="A2")
	int32 TeamIndex = 0; // 0x02CC

	AA2CTFBase(); // 0x145429a30
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	FVector GetFlagHomeLocation();
	UFUNCTION()
	void OnEnteredTeamBoundary(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x145314a70
	UFUNCTION()
	void OnLeftTeamBoundary(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x145314f50
};
