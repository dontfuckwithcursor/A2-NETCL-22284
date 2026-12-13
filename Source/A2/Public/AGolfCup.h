// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AGolfCup.generated.h"

class UCapsuleComponent;
class USceneComponent;
class UStaticMeshComponent;

// shipping size 0x2C0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AGolfCup : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UCapsuleComponent> CupTriggerVolume; // 0x02A0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> HiddenVisual; // 0x02A8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> NormalVisual; // 0x02B0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> OutlineMesh; // 0x02B8

	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void SetEnableHUDIndicator(bool Enable);

	// ctor 0x14542d850 (ictor 0x145378e80 tail-jumps with only GetObj(): default ctor)
	AGolfCup();

	// vslot 114, 0x14302f0a0 (jmp AActor::BeginPlay: Super only)
	virtual void BeginPlay() override;
	// vslot 158, 0x143039f30 (jmp AActor::Tick: Super only)
	virtual void Tick(float DeltaSeconds) override;
	// vslot 164, 0x144ad4910 (jmp AActor::PostInitializeComponents: Super only)
	virtual void PostInitializeComponents() override;
};
