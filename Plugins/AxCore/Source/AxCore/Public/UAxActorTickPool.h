// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AxCoreTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "UAxActorTickPool.generated.h"

class AActor;
class UObject;

// shipping size 0x48
UCLASS(Blueprintable, BlueprintType)
class AXCORE_API UAxActorTickPool : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY(Transient)
	TArray<TObjectPtr<AActor>> Entries; // 0x0030
	UPROPERTY(Transient)
	TObjectPtr<UClass> ActorClass; // 0x0040

	// vtable 0x1480d5248
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override; // 0x14469ddb0
	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // 0x14469dc90
	/** 0x14469db60: pure virtual (AxActorTickPool.h line 22), slot 95. */
	virtual UClass* GetActorClass() const PURE_VIRTUAL(UAxActorTickPool::GetActorClass, return nullptr;);

	/** 0x14469dd60 (name INFERRED): append an actor to the pool. */
	void AddActor(AActor* Actor);
	/** 0x14469de60 (name INFERRED): Entries.Remove(Actor) (every match). */
	void RemoveActor(AActor* Actor);
	/** 0x14469de00 (name INFERRED): tick every live entry (AActor::Tick, vtable slot 158) with DeltaSeconds. */
	void TickActors(float DeltaSeconds);
};
