// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/SceneComponent.h"
#include "ULuauPlugin.h"
#include "UGameSoundManager.generated.h"

class UGameStateManagerComponent;
class UGameTimeComponent;

// shipping size 0x260
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UGameSoundManager : public USceneComponent, public ILuauPlugin
{
	GENERATED_BODY()

public:
	// ctor 0x1453e3130 (default ctor: InternalConstructor 0x145374310 does not forward the initializer)
	UGameSoundManager();

	UPROPERTY()
	bool startSoundPlayed = false; // 0x0248
	UPROPERTY()
	bool endSoundPlayed = false; // 0x0249
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UGameTimeComponent> GameTimeComponent; // 0x0250
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UGameStateManagerComponent> GameStateManager; // 0x0258
};
