#include "UAxActorTickPool.h"
#include "GameFramework/Actor.h"

// 0x14469ddb0: only concrete pools are created (no Super call).
bool UAxActorTickPool::ShouldCreateSubsystem(UObject* Outer) const
{
	return GetClass() != UAxActorTickPool::StaticClass();
}

// 0x14469dc90 (no Super call; USubsystem::Initialize is empty)
void UAxActorTickPool::Initialize(FSubsystemCollectionBase& Collection)
{
	ActorClass = GetActorClass();
}

// 0x14469dd60
void UAxActorTickPool::AddActor(AActor* Actor)
{
	Entries.Add(Actor);
}

// 0x14469de60
void UAxActorTickPool::RemoveActor(AActor* Actor)
{
	Entries.Remove(Actor);
}

// 0x14469de00: skips null entries and entries flagged garbage (ObjectFlags +0x8 bit 0x40000000 = RF_MirroredGarbage).
void UAxActorTickPool::TickActors(float DeltaSeconds)
{
	for (AActor* Actor : Entries)
	{
		if (IsValid(Actor))
		{
			Actor->Tick(DeltaSeconds);
		}
	}
}
