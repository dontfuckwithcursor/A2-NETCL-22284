// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AA2GameplayStatReceptacleActor.generated.h"

class UStaticMeshComponent;

// shipping size 0x2A8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2GameplayStatReceptacleActor : public AActor
{
	GENERATED_BODY()

public:
	// ctor 0x1454e38f0 (InternalConstructor 0x14531c460 forwards the initializer)
	AA2GameplayStatReceptacleActor(const FObjectInitializer& ObjectInitializer);

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent; // 0x02A0

	virtual void Tick(float DeltaTime) override; // slot 158, 0x143039f30

protected:
	virtual void BeginPlay() override; // slot 114, 0x14302f0a0
};
