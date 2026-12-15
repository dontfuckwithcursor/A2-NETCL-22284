#include "UGenericPoolingManager.h"
#include "UA2PoolingInterface.h"
#include "AA2GameModeBase.h"
#include "A2Log.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"

// slot 91, 0x145578db0
void UGenericPoolingManager::OnWorldBeginPlay(UWorld& InWorld)
{
	AA2GameModeBase* GameMode = Cast<AA2GameModeBase>(InWorld.GetAuthGameMode()); // 0x14543fcd0 (World +0x158, IsA)
	if (GameMode == nullptr)
	{
		return;
	}
	if (GetWorld() != nullptr && GetWorld()->GetNetMode() == NM_Client) // 0x143f71200, 0x14402cf90
	{
		return;
	}
	for (const FObjectPoolSettings& Settings : GameMode->PoolClasses) // +0x378
	{
		FA2ObjectPool& Pool = ObjectPools.FindOrAdd(Settings.TargetClass); // 0x145557ae0
		FActorSpawnParameters SpawnParams; // 0x144016810
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		SpawnParams.ObjectFlags |= RF_Transient; // +0x34 |= 0x40
		for (int32 Index = 0; Index < Settings.InitialCount; ++Index)
		{
			const FVector SpawnLocation(0.0, 0.0, 0.0);
			AActor* Actor = GetWorld()->SpawnActor(Settings.TargetClass, &SpawnLocation, &FRotator::ZeroRotator, SpawnParams); // 0x143aabd40
			if (Actor == nullptr)
			{
				continue;
			}
			IA2PoolingInterface* Interface = static_cast<IA2PoolingInterface*>(Actor->GetInterfaceAddress(UA2PoolingInterface::StaticClass())); // 0x14138fc60
			if (Interface == nullptr)
			{
				continue;
			}
			Interface->OnPoolObjectCreated(); // slot 2
			TScriptInterface<IA2PoolingInterface>& Entry = Pool.PooledObjects.AddDefaulted_GetRef(); // +0x10
			Entry.SetObject(Actor);
			Entry.SetInterface(Interface);
		}
	}
}

// native thunk 0x145376440, impl 0x14557cf30
TScriptInterface<IA2PoolingInterface> UGenericPoolingManager::RequestObjectAtLocation(TSubclassOf<AActor> BlueprintClass, const FVector& Location, const FRotator& Rotation)
{
	if (!ObjectPools.Contains(BlueprintClass)) // 0x145559050
	{
		return TScriptInterface<IA2PoolingInterface>();
	}
	UE_LOG(LogGenericPooling, Error, TEXT("PoolingDebug: RequestObjectAtLocation Type: %s"), *(*BlueprintClass)->GetFName().ToString()); // GenericPoolingManager.cpp:81
	FA2ObjectPool* Pool = ObjectPools.Find(BlueprintClass);
	if (Pool->PooledObjects.Num() > 0) // +0x10 +0x8
	{
		const TScriptInterface<IA2PoolingInterface> Object = Pool->PooledObjects[0];
		Pool->PooledObjects.RemoveAtSwap(0); // 0x147269fd9 move of the last element, 0x140fc5b30 shrink
		Pool->ObjectsInUse.Add(Object); // +0x0
		Object.GetInterface()->OnPoolObjectRequested(Location, Rotation); // slot 3
		UE_LOG(LogGenericPooling, Error, TEXT("PoolingDebug: RequestObjectAtLocation Pulling out of Pool %s"), *Object.GetObject()->GetFName().ToString()); // GenericPoolingManager.cpp:91
		return Object;
	}

	FActorSpawnParameters SpawnParams; // 0x144016810
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	SpawnParams.ObjectFlags |= RF_Transient; // +0x34 |= 0x40
	const FVector SpawnLocation(0.0, 0.0, 0.0);
	AActor* Actor = GetWorld()->SpawnActor(BlueprintClass, &SpawnLocation, &FRotator::ZeroRotator, SpawnParams); // 0x143f71200, 0x143aabd40
	if (Actor == nullptr)
	{
		UE_LOG(LogGenericPooling, Error, TEXT("PoolingDebug: RequestObjectAtLocation Failed to Expand Pool")); // GenericPoolingManager.cpp:120
		return TScriptInterface<IA2PoolingInterface>();
	}
	IA2PoolingInterface* Interface = static_cast<IA2PoolingInterface*>(Actor->GetInterfaceAddress(UA2PoolingInterface::StaticClass())); // 0x14138fc60
	if (Interface == nullptr)
	{
		UE_LOG(LogGenericPooling, Error, TEXT("PoolingDebug: RequestObjectAtLocation Failed to Expand Pool, ActorInterface nullptr")); // GenericPoolingManager.cpp:115
		return TScriptInterface<IA2PoolingInterface>();
	}
	Interface->OnPoolObjectCreated(); // slot 2
	Interface->OnPoolObjectRequested(Location, Rotation); // slot 3
	TScriptInterface<IA2PoolingInterface> Object;
	Object.SetObject(Actor);
	Object.SetInterface(Interface);
	Pool->ObjectsInUse.Add(Object);
	UE_LOG(LogGenericPooling, Error, TEXT("PoolingDebug: RequestObjectAtLocation Pool empty, Expanding pool. New name: %s"), *Actor->GetFName().ToString()); // GenericPoolingManager.cpp:110
	return Object;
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
	if (GetWorld() != nullptr && GetWorld()->GetNetMode() == NM_Client) // 0x143f71200, 0x14402cf90
	{
		UE_LOG(LogGenericPooling, Error, TEXT("Can't call AObjectPoolingManager::PutTrainingBallBackInPool without World Authority!")); // GenericPoolingManager.cpp:48
		return;
	}
	if (Object.GetObject() == nullptr || Object.GetInterface() == nullptr || !Object.GetObject()->IsValidLowLevelFast(true)) // 0x141393620
	{
		UE_LOG(LogGenericPooling, Error, TEXT("Calling AObjectPoolingManager::PutTrainingBallBackInPool with a nullptr! returning...")); // GenericPoolingManager.cpp:54
		return;
	}
	UClass* ObjectClass = Object.GetObject()->GetClass(); // +0x10
	if (!ObjectPools.Contains(ObjectClass)) // 0x145559050
	{
		return;
	}
	FA2ObjectPool* Pool = ObjectPools.Find(ObjectClass);
	UE_LOG(LogGenericPooling, Error, TEXT("PoolingDebug: PutTrainingBallBackInPool %s"), *Object.GetObject()->GetFName().ToString()); // GenericPoolingManager.cpp:61
	if (Pool->ObjectsInUse.Num() <= 0) // +0x8
	{
		return;
	}
	Object->OnPoolObjectReturned(); // slot 4
	Pool->ObjectsInUse.RemoveSwap(Object); // RemoveAtSwap per match, shrink 0x140fc5b30 when any was removed
	Pool->PooledObjects.Add(Object); // 0x144787fb0
}
