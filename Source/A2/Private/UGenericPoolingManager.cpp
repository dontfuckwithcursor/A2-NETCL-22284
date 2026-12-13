#include "UGenericPoolingManager.h"

// native thunk 0x145376440
TScriptInterface<IA2PoolingInterface> UGenericPoolingManager::RequestObjectAtLocation(TSubclassOf<AActor> BlueprintClass, const FVector& Location, const FRotator& Rotation)
{
	// TODO: reconstruct from IDA
	return TScriptInterface<IA2PoolingInterface>();
}

// 0x1455714e0
bool UGenericPoolingManager::HasPoolFor(const TScriptInterface<IA2PoolingInterface>& Object) const
{
	if (Object.GetObject() == nullptr || Object.GetInterface() == nullptr)
	{
		return false;
	}
	return ObjectPools.Contains(Object.GetObject()->GetClass()); // ClassPrivate +0x10
}

// 0x145579c00
void UGenericPoolingManager::PutTrainingBallBackInPool(const TScriptInterface<IA2PoolingInterface>& Object)
{
	// TODO(ida31419 0x145579c00): 0x228-line body not reconstructed: authority check ("Can't call AObjectPoolingManager::PutTrainingBallBackInPool
	// without World Authority!"), null check ("...with a nullptr! returning..."), "PoolingDebug: PutTrainingBallBackInPool %s", then the object
	// goes back into its class's FA2ObjectPool (whose native members are not reconstructed yet).
}
