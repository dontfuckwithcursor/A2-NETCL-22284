// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SandboxEngineTypes.h"
#include "ADistrictSandboxVolume.generated.h"

class UBoxComponent;

// shipping size 0x2A8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class SANDBOXENGINE_API ADistrictSandboxVolume : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> BoxComponent; // 0x02A0

	ADistrictSandboxVolume(); // 0x144746fd0
};
