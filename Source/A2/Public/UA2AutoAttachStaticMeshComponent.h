// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/EngineTypes.h"
#include "UA2AutoAttachStaticMeshComponent.generated.h"

class USceneComponent;

// shipping size 0x610
UCLASS(Blueprintable, BlueprintType, Config=Engine, EditInlineNew)
class A2_API UA2AutoAttachStaticMeshComponent : public UStaticMeshComponent
{
	GENERATED_BODY()

public:
	UA2AutoAttachStaticMeshComponent(const FObjectInitializer& ObjectInitializer); // 0x14530e230
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	uint8 bAutoManageAttachment : 1; // 0x05F0
	UPROPERTY(VisibleInstanceOnly, BlueprintReadWrite, Category="A2")
	TWeakObjectPtr<USceneComponent> AutoAttachParent; // 0x05F4
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FName AutoAttachSocketName; // 0x05FC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EAttachmentRule AutoAttachLocationRule; // 0x0604
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EAttachmentRule AutoAttachRotationRule; // 0x0605
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EAttachmentRule AutoAttachScaleRule; // 0x0606
};
