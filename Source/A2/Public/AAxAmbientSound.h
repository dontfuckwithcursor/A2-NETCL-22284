// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AAxAmbientSound.generated.h"

class UAxSoundComponent;

// shipping size 0x2D8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AAxAmbientSound : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UAxSoundComponent> SoundComponent; // 0x02A0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool StopWhenOwnerIsDestroyed = false; // 0x02A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool AutoPost = false; // 0x02A9

	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	void StartAmbientSound(); // thunk 0x145358a90
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	void StopAmbientSound(); // thunk 0x145358ad0

	virtual void BeginPlay() override; // CL 31419 shipping override
};
