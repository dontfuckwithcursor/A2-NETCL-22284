// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UObject/Interface.h"
#include "UA2PoolingInterface.generated.h"


// shipping size 0x28
UINTERFACE(BlueprintType)
class A2_API UA2PoolingInterface : public UInterface
{
	GENERATED_BODY()
};

class A2_API IA2PoolingInterface
{
	GENERATED_BODY()

public:
	// Native-only virtuals (no reflection): vtable slots 2..4, after the generated destructor and _getUObject. CL 31419 ADiscEntity
	// implements them at 0x145401ec0 / 0x145407a00 / 0x145407b10 (sub-vtable 0x1485c7108, subobject +0x2D0). Names INFERRED.
	/** slot 2: a new pool member was spawned (UGenericPoolingManager::OnWorldBeginPlay and RequestObjectAtLocation's expand path). */
	virtual void OnPoolObjectCreated() {}
	/** slot 3: taken out of the pool at Location / Rotation (UGenericPoolingManager::RequestObjectAtLocation). */
	virtual void OnPoolObjectRequested(const FVector& Location, const FRotator& Rotation) {}
	/** slot 4: put back into the pool (UGenericPoolingManager::PutTrainingBallBackInPool). */
	virtual void OnPoolObjectReturned() {}
};
