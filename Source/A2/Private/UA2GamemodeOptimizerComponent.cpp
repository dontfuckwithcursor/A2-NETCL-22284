#include "UA2GamemodeOptimizerComponent.h"
#include "UA2GamemodeOptimizerManagerComponent.h"
#include "AAxGameState.h"
#include "AModuleSlot.h"
#include "Engine/World.h"

// shipping 0x145465f40
UA2GamemodeOptimizerComponent::UA2GamemodeOptimizerComponent()
{
	PrimaryComponentTick.bCanEverTick = false; // +0x42 &= 0xF9
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

// slot 118, shipping 0x14546d4d0: registers with the game state's optimizer manager; the slot is the actor's attach parent, else its owner.
void UA2GamemodeOptimizerComponent::BeginPlay()
{
	Super::BeginPlay(); // 0x1436f9ba0
	AAxGameState* GameState = GetWorld()->GetGameState<AAxGameState>(); // 0x14543fd80
	if (GameState == nullptr)
	{
		return;
	}
	Manager = GameState->GamemodeOptimizerManagerComponent; // 0x1439734c0, +0x370
	if (Manager == nullptr)
	{
		return;
	}
	AActor* Owner = GetOwner();
	if (Owner == nullptr)
	{
		OwningActor = nullptr;
		return;
	}
	OwningActor = Owner;
	AModuleSlot* Slot = Cast<AModuleSlot>(Owner->GetAttachParentActor()); // 0x1434f69a0
	if (Slot == nullptr)
	{
		Slot = Cast<AModuleSlot>(OwningActor->GetOwner()); // +0x150
	}
	OwningSlot = Slot;
	Manager->ObjectsToOptimize.AddUnique(this);
}

// slot 119, shipping 0x145477150
void UA2GamemodeOptimizerComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason); // 0x143705b30
	if (Manager != nullptr)
	{
		Manager->ObjectsToOptimize.Remove(this);
	}
}

