// @wip (CL 31419 delta; was @reconstructed in CL 22284)
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/HitResult.h"
#include "Engine/TimerHandle.h"
#include "UObject/NoExportTypes.h"
#include "UGrabbableSocketComponent.generated.h"

class AActor;
class UGrabComponent;
class UGrabbableComponent;
class UMaterialInstanceDynamic;
class UPrimitiveComponent;

// shipping size 0x650
UCLASS(Blueprintable, BlueprintType, Config=Engine, EditInlineNew)
class A2_API UGrabbableSocketComponent : public UStaticMeshComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FName SocketName; // 0x05F0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TEnumAsByte<EGrabbableSocketFullBehavior> FullSocketBehavior; // 0x05F8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor EmptyHighlightColor; // 0x05FC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor FullHighlightColor; // 0x060C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor GrabbableHighlightColor; // 0x061C
	UPROPERTY(BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UGrabbableComponent> SocketedGrabbable; // 0x0630
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<UMaterialInstanceDynamic> ZoneMaterial; // 0x0638
	UPROPERTY()
	FTimerHandle HighlightTimer; // 0x0640

	UFUNCTION()
	void DoThingLater(); // thunk 0x14537a2a0
	UFUNCTION(BlueprintCallable, Category="A2")
	bool DropOnSocket(UGrabbableComponent* Grabbable); // thunk 0x14537a2c0
	UFUNCTION(BlueprintCallable, Category="A2")
	void HighlightZone(); // thunk 0x14537a4d0
	UFUNCTION(BlueprintCallable, Category="A2")
	bool IsInRange(const FVector& Location); // thunk 0x14537a510
	UFUNCTION(NetMulticast, Reliable, BlueprintCallable, Category="A2")
	void Multicast_DropOnSocket(UGrabbableComponent* Grabbable); // thunk 0x14537a6e0
	UFUNCTION()
	void OnSocketedGrabbableGrabbed(UGrabComponent* Grabbable); // thunk 0x14537af70
	UFUNCTION(BlueprintCallable, Category="A2")
	void OnZoneBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x14537b000
	UFUNCTION(BlueprintCallable, Category="A2")
	void OnZoneEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x14537b260
	UFUNCTION(BlueprintCallable, Category="A2")
	void UnhighlightZone(); // thunk 0x14537bd50

	UGrabbableSocketComponent(); // ctor 0x145560330 (FObjectInitializer::Get() form)
	virtual void BeginPlay() override; // vslot 118, 0x145564ed0
};
