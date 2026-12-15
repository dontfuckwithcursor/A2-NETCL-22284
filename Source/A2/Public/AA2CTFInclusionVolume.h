// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "AA2CTFInclusionVolume.generated.h"

class AA2CTFManager;
class AActor;
class UBoxComponent;
class UPrimitiveComponent;

// shipping size 0x2B0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2CTFInclusionVolume : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> Volume; // 0x02A0
	UPROPERTY(VisibleAnywhere, Category="A2")
	TObjectPtr<AA2CTFManager> Game; // 0x02A8

	AA2CTFInclusionVolume(); // 0x145429cf0

	UFUNCTION()
	void OnEnteredVolume(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x145314cd0
	UFUNCTION()
	void OnLeftVolume(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x1453150b0
};
