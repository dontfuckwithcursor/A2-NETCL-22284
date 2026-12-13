// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AA2RollbackManager.generated.h"

class UOfflineBallSimSubsystem;

// shipping size 0x310
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2RollbackManager : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(Transient)
	TObjectPtr<UOfflineBallSimSubsystem> OfflineBallSimSubsystem; // 0x02A8
};
