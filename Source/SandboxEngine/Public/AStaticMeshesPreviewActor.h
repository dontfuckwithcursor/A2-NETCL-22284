// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SandboxEngineTypes.h"
#include "AStaticMeshesPreviewActor.generated.h"

class UStaticMeshComponent;

// shipping size 0x2B0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class SANDBOXENGINE_API AStaticMeshesPreviewActor : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> PreviewComponents; // 0x02A0

	AStaticMeshesPreviewActor(); // 0x1447a26e0
};
