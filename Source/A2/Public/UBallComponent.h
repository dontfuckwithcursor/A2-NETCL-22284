// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/SceneComponent.h"
#include "UBallComponent.generated.h"

class USphereComponent;

// shipping size 0x250
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UBallComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool inGoal = false; // 0x0240
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<USphereComponent> collider; // 0x0248

	UBallComponent(); // 0x1453e2590

	virtual void OnRegister() override; // slot 102, 0x145407e10
	virtual void BeginPlay() override;  // slot 118, 0x1453ec6f0
};
