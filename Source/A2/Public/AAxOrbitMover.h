// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AAxMover.h"
#include "UObject/NoExportTypes.h"
#include "AAxOrbitMover.generated.h"


// shipping size 0x378
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AAxOrbitMover : public AAxMover
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	float OrbitSpeed = 0.f; // 0x0350
	UPROPERTY(EditAnywhere, Category="A2")
	float OrbitRadius = 0.f; // 0x0354
	UPROPERTY()
	float StartTime = 0.f; // 0x0358
	UPROPERTY(EditAnywhere, Category="A2")
	FRotator SpinSpeed; // 0x0360

	AAxOrbitMover(); // shipping 0x14535b430 (ictor body)
	virtual void BeginPlay() override; // slot 114, 0x14546cbb0
	virtual void Update(float ServerTime) override; // slot 227, 0x145493090
};
