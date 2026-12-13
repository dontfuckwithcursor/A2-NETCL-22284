// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AKeypadParent.generated.h"

class AKeypadButton;
class UMaterial;
class USceneComponent;
class UStaticMesh;
class UTextRenderComponent;

// shipping size 0x2E0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AKeypadParent : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UTextRenderComponent> ipTextRender; // 0x02A0
	UPROPERTY(Instanced)
	TObjectPtr<USceneComponent> ParentActor; // 0x02A8
	UPROPERTY(VisibleAnywhere, Category="A2")
	TArray<TObjectPtr<AKeypadButton>> Keys; // 0x02B0
	/** Non-reflected: the IP:port string typed on the keypad. */
	FString EnteredIP; // shipping +0x2B8
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UMaterial> OnMaterial; // 0x02D0
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UStaticMesh> buttonBaseMesh; // 0x02D8

	UFUNCTION()
	void CreateKeypad(); // thunk 0x145384810
	UFUNCTION()
	void CreateTemplateIP(); // thunk 0x145384830
	UFUNCTION()
	void HandleButtonPressed(const FString& buttonValue); // thunk 0x145384970

	AKeypadParent(); // 0x145465460
	virtual void BeginPlay() override; // slot 114, 0x14546d0f0
};
