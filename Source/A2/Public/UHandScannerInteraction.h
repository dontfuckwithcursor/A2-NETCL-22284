// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/SceneComponent.h"
#include "Engine/HitResult.h"
#include "UHandScannerInteraction.generated.h"

class AActor;
class AVRPawn;
class UBoxComponent;
class UPrimitiveComponent;
class USceneComponent;
class UStaticMeshComponent;

// shipping size 0x290
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UHandScannerInteraction : public USceneComponent
{
	GENERATED_BODY()

public:
	float Unknown240 = 0.1f; // shipping +0x240 (non-reflected; ctor 0x145466890 stores 0.1f, no reader found)
	float LoadingProgress = 0.f; // shipping +0x244 (non-reflected; reset by ResetLoadingBarStatus 0x1454832f0). Name INFERRED.
	bool bScanning = false;      // shipping +0x248 (non-reflected; set by HandScannerOverlapped 0x14547a350, cleared on end overlap). Name INFERRED.
	UPROPERTY(EditAnywhere, Category="A2")
	float TimeToUnlock = 1.f; // 0x024C
	UPROPERTY(BlueprintAssignable)
	FOnUnlocked OnUnlocked; // 0x0250
	UPROPERTY()
	TObjectPtr<AVRPawn> SavedPawn; // 0x0260
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> LoadingBar; // 0x0268
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> HandPrintIconMesh; // 0x0270
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> HandScannerCollider; // 0x0278
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<USceneComponent> Root; // 0x0280

	UHandScannerInteraction(); // 0x145466890
	virtual void BeginPlay() override; // slot 118, 0x14546e230
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121, 0x14548c150

	UFUNCTION()
	void HandScannerEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x14537f140
	UFUNCTION(BlueprintCallable, Category="A2")
	void HandScannerOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x14537f2a0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ResetLoadingBarStatus(); // thunk 0x1453800e0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ShowHandScanner(); // thunk 0x1453803a0
};
