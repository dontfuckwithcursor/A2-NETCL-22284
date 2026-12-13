// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AForcefield.generated.h"

class UGameStateManagerComponent;

// shipping size 0x2B0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AForcefield : public AActor
{
	GENERATED_BODY()

public:
	// ctor 0x14555d700 (default ctor: InternalConstructor 0x14536fba0 does not forward the initializer)
	AForcefield();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UGameStateManagerComponent> GameStateManager; // 0x02A0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool testEnable = false; // 0x02A8

	virtual void Tick(float DeltaTime) override; // slot 158, 0x143039f30

protected:
	virtual void BeginPlay() override; // slot 114, 0x14302f0a0
};
