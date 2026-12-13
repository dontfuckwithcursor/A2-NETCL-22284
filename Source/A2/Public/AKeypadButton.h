// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "AKeypadButton.generated.h"

class AActor;
class UAxTextRenderComponent;
class UMaterial;
class UMaterialInterface;
class UPrimitiveComponent;
class USceneComponent;
class UStaticMeshComponent;

// shipping size 0x358
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AKeypadButton : public AActor
{
	GENERATED_BODY()

public:
	AKeypadButton(); // shipping 0x145465060 (ictor 0x14537db40)

	virtual void BeginPlay() override; // slot 114, 0x14546d0a0
	virtual void Tick(float DeltaSeconds) override; // slot 158, 0x145486d70

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBlueprintOnButtonPressDelegate, const FString&, ButtonName);
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> buttonMesh; // 0x02A0
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<USceneComponent> buttonRoot; // 0x02A8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UAxTextRenderComponent> buttonText; // 0x02B0
	UPROPERTY(BlueprintAssignable)
	FBlueprintOnButtonPressDelegate OnButtonBlueprintPressEvent; // 0x02E8
	UPROPERTY(BlueprintAssignable)
	FBlueprintOnButtonPressDelegate OnLocalBlueprintButtonPressEvent; // 0x02F8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TEnumAsByte<EAxKeypadButtonState::Type> ButtonState; // 0x0308
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UMaterial> OnMaterial; // 0x0310
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UMaterialInterface> OffMaterial; // 0x0318
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bShouldRegisterWithBatchRenderer = false; // 0x0320

	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void EndCooldown();
	UFUNCTION(BlueprintPure, Category="A2")
	TEnumAsByte<EAxKeypadButtonState::Type> GetButtonState() const; // thunk 0x14537f050
	UFUNCTION(BlueprintPure, Category="A2")
	FString GetButtonText() const; // thunk 0x14537f090
	UFUNCTION(BlueprintPure, Category="A2")
	FString GetCallbackText() const; // thunk 0x14537f0d0
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x14537f6a0
	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x14537faa0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetButtonColor(UMaterial* onMat); // thunk 0x145380100
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetButtonText(const FString& text); // thunk 0x145380190
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetCallbackText(const FString& text); // thunk 0x145380230
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void StartOnCooldown(float cdLength);
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void StartOnCooldownServer(float cdLength);

	// Non-reflected members (shipping offsets). Delegate names are guesses.
	DECLARE_DELEGATE_OneParam(FOnKeypadButtonPressedNative, const FString&);
	FOnKeypadButtonPressedNative OnButtonPressedNative; // shipping +0x2B0
	FOnKeypadButtonPressedNative OnLocalButtonPressedNative; // shipping +0x2C0 (AKeypadParent binds HandleButtonPressed)
	float LastPressTime = 0.f; // shipping +0x310
	FString ButtonTextString; // shipping +0x320
	FString CallbackText; // shipping +0x330
	bool bRegisteredWithBatchRenderer = false; // shipping +0x30C (name is a guess)
	int32 UnknownInt318 = 250; // shipping +0x318 (ctor default only; use unknown)
	float ButtonCullDistance = 3000.f; // shipping +0x31C (applied in BeginPlay; name is a guess)

	// 0x14547bbb0[22284]: registers with the game state's batch renderer (true when a renderer accepted the button)
	bool RegisterWithBatchRenderer();
};
