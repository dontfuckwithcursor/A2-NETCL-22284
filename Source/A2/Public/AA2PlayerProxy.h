// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "AA2PlayerProxy.generated.h"

class AActor;
class APlayerRenderer;
class UBoxComponent;
class UPrimitiveComponent;
class USceneComponent;

// shipping size 0x2D8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2PlayerProxy : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="A2")
	bool bFacePlayer = false; // 0x02A0
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="A2")
	bool bCopyPlayerFacing = false; // 0x02A1
	UPROPERTY(EditAnywhere, Category="A2")
	TSubclassOf<APlayerRenderer> PlayerRendererClass; // 0x02A8
	UPROPERTY(EditAnywhere, Category="A2")
	float RenderDistanceSquared = 0.f; // 0x02B0
	UPROPERTY(EditDefaultsOnly, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> StartTickingBox; // 0x02B8
	UPROPERTY(EditDefaultsOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> PlayerRendererParent; // 0x02C0
	UPROPERTY()
	TObjectPtr<APlayerRenderer> PlayerRenderer; // 0x02C8
	UPROPERTY()
	bool bProxyHidden = false; // 0x02D0

	UFUNCTION(BlueprintPure, Category="A2")
	virtual bool GetProxyActorActuallyHiddenInGame() const; // thunk 0x145329920 (calls vslot 228, 0x1453c7590)
	UFUNCTION(BlueprintCallable, Category="A2")
	virtual void SetProxyActorActuallyHiddenInGame(bool bNewHidden); // thunk 0x142f40b10 (calls vslot 227, 0x1453cdd20)
	UFUNCTION()
	void TickingBoxEndOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x14532a900
	UFUNCTION()
	void TickingBoxOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x14532aa60


	AA2PlayerProxy(const FObjectInitializer& ObjectInitializer);
	virtual void BeginPlay() override;           // 0x1453b9fb0
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 115, 0x1453c5e00
	virtual void Tick(float DeltaSeconds) override; // 0x1453ceb00
	virtual void SetActorHiddenInGame(bool bNewHidden) override; // 0x1453cd810 (jumps to AActor::SetActorHiddenInGame)

protected:
	bool IsValidLocalPlayerBody(AActor* OtherActor, UPrimitiveComponent* OtherComp) const;
};
