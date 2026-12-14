#include "UA2GamemodeOptimizerManagerComponent.h"
#include "UA2GamemodeOptimizerComponent.h"
#include "UA2PlayerTeamComponent.h"
#include "AVRPawn.h"
#include "A2ForkHidden.h"
#include "Engine/World.h"

// shipping 0x14542f410
UA2GamemodeOptimizerManagerComponent::UA2GamemodeOptimizerManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = true; // +0x42 & 0xF1 | 2
	PrimaryComponentTick.bStartWithTickEnabled = false;
	PrimaryComponentTick.bAllowTickOnDedicatedServer = false;
	SetTickGroup(TG_PostUpdateWork); // 0x143719a40(this, 5)
}

// slot 118, shipping 0x145437380: follows the local player's gamemode entry / exit.
void UA2GamemodeOptimizerManagerComponent::BeginPlay()
{
	Super::BeginPlay(); // 0x1436f9ba0
	ObjectsPerTick = 15; // +0xAC
	AVRPawn* LocalPlayer = AVRPawn::GetLocalPlayer(GetWorld()); // 0x1455b2170
	if (LocalPlayer != nullptr && LocalPlayer->TeamComponent != nullptr) // +0x1A28
	{
		LocalPlayer->TeamComponent->LocalPlayerEnteredGamemode.AddDynamic(this, &UA2GamemodeOptimizerManagerComponent::HideObjectsOutsideOfSlot); // +0xB8
		LocalPlayer->TeamComponent->LocalPlayerExitedGamemode.AddDynamic(this, &UA2GamemodeOptimizerManagerComponent::ShowAllObjects);           // +0xC8
	}
}

// slot 119, shipping 0x14543dd70
void UA2GamemodeOptimizerManagerComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason); // 0x143705b30
	AVRPawn* LocalPlayer = AVRPawn::GetLocalPlayer(GetWorld());
	if (LocalPlayer != nullptr && LocalPlayer->TeamComponent != nullptr)
	{
		LocalPlayer->TeamComponent->LocalPlayerEnteredGamemode.RemoveAll(this); // 0x1433e6440
		LocalPlayer->TeamComponent->LocalPlayerExitedGamemode.RemoveAll(this);
	}
}

// slot 121, shipping 0x145458b20: walks ObjectsToOptimize ObjectsPerTick at a time, hiding (engine-fork hidden bit 32) every object
// outside ActiveSlot, or showing everything after ShowAllObjects; the component stops ticking after the last object.
void UA2GamemodeOptimizerManagerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction); // 0x14371c670
	if (bPendingHide) // +0xD1
	{
		bShowAll = false;
		bPendingHide = false;
		NextIndex = 0;
	}
	else if (bPendingShow) // +0xD2
	{
		bShowAll = true;
		bPendingShow = false;
		NextIndex = 0;
	}
	const bool bShow = bShowAll;
	ProcessedThisTick = 0;
	if (ObjectsPerTick < 0)
	{
		return;
	}
	int32 Offset = 0;
	while (true)
	{
		const int32 Index = Offset + NextIndex;
		if (Index >= ObjectsToOptimize.Num())
		{
			NextIndex = 0;
			SetComponentTickEnabled(false); // vtable +0x3D8
			return;
		}
		if (UA2GamemodeOptimizerComponent* Object = ObjectsToOptimize[Index])
		{
			if (AActor* Actor = Object->OwningActor) // +0xA8
			{
				if (ActiveSlot == nullptr || Object->OwningSlot == nullptr || Object->OwningSlot != ActiveSlot)
				{
					A2Fork::SetActorHiddenBit(Actor, 32, !bShow, false); // 0x14350e1f0
				}
			}
		}
		++ProcessedThisTick;
		if (ProcessedThisTick >= ObjectsPerTick)
		{
			break;
		}
		if (++Offset > ObjectsPerTick)
		{
			return;
		}
	}
	NextIndex += FMath::Max(Offset, 1);
}

// native thunk 0x145319ad0
void UA2GamemodeOptimizerManagerComponent::HideObjectsOutsideOfSlot(AModuleSlot* Slot)
{

	// impl 0x145441cf0: the work happens over the following ticks
	ActiveSlot = Slot; // +0xC8
	bPendingHide = true;  // +0xD1 (one 16-bit store with +0xD2)
	bPendingShow = false; // +0xD2
	SetComponentTickEnabled(true); // vtable +0x3D8
}

// native thunk 0x14531ab80
void UA2GamemodeOptimizerManagerComponent::ShowAllObjects()
{
	// impl 0x145453000
	bPendingHide = false; // +0xD1 (one 16-bit store with +0xD2)
	bPendingShow = true;  // +0xD2
	ActiveSlot = nullptr; // +0xC8
	SetComponentTickEnabled(true); // vtable +0x3D8
}

