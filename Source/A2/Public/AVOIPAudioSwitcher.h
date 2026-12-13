// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// NOTE: bin1b: added the private RefreshDeviceButtons helper (0x1455bfea0).
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AVOIPAudioSwitcher.generated.h"

class UMaterial;
class UStaticMesh;

// shipping size 0x2C0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AVOIPAudioSwitcher : public AActor
{
	GENERATED_BODY()

public:
	AVOIPAudioSwitcher(); // ctor 0x14559e610
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UMaterial> OnMaterial; // 0x02B0
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UStaticMesh> buttonBaseMesh; // 0x02B8

	UFUNCTION()
	void BeginPlay(); // thunk 0x1453a7380
	UFUNCTION()
	void HandleButtonPressed(const FString& buttonVal); // thunk 0x1453aa1e0

private:
	void RefreshDeviceButtons(); // shipping 0x1455bfea0 (name is a guess)
};
