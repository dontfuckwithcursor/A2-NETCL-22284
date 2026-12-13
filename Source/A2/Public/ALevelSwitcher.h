// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UImGuiDebuggable.h"
#include "ALevelSwitcher.generated.h"

class AKeypadButton;
class UMaterial;
class UStaticMesh;

// shipping size 0x2F0
UCLASS(Blueprintable, BlueprintType, Config=Game)
class A2_API ALevelSwitcher : public AActor, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	ALevelSwitcher(); // ctor 0x1454a5b10
	UPROPERTY(Config)
	TArray<FString> Levels; // 0x02C0
	UPROPERTY(VisibleAnywhere, Category="A2")
	TArray<TObjectPtr<AKeypadButton>> Keys; // 0x02D0
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UMaterial> OnMaterial; // 0x02E0
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UStaticMesh> buttonBaseMesh; // 0x02E8

	UFUNCTION()
	void HandleButtonPressed(const FString& buttonVal); // thunk 0x145384a60

	// shipping global 0x1496fa100 (TMulticastDelegate<void(const FString&)>): the pressed level value. UServerSwitcherComponent binds it in
	// BeginPlay (slot 118, 0x1453ed5b0) and unbinds in slot 0x1453f7fe0.
	static TMulticastDelegate<void(const FString&)> OnLevelSwitchRequested;

	virtual void BeginPlay() override; // slot 114, 0x1454afc40
	// 0x1454b8240 (name inferred): one AKeypadButton per Levels entry, stacked below the switcher.
	void EnableLevelSwitcher();
	// 0x1454ab470 (the a2.DisableLevelSwitcher lambda body): destroys every key and empties Keys.
	void DisableLevelSwitcher();
};
