#include "UA2MassAttractorComponent.h"
#include "UGrabbableComponent.h"
#include "UGrabComponent.h"
#include "GameFramework/Actor.h"

// ctor 0x145462500
UA2MassAttractorComponent::UA2MassAttractorComponent()
{
	bInstant = true;                         // +0xA9
	PrimaryComponentTick.bCanEverTick = true; // +0x42 |= 2
	BaseVelocity = 100.f;                    // +0x1C0
	Duration = 1.f;                          // +0x1C4
	EffectDistance = 1000.f;                 // +0x1C8 (qword 0x447A0000 also clears Timer +0x1CC)
	Timer = 0.f;
	bTriggered = false;                      // +0x1D0
	SetIsReplicatedByDefault(true);          // 0x1437183b0
}

// 0x14548a950 (no Super call): the owner follows whoever grabs it; a non-instant attractor applies its effect every tick.
void UA2MassAttractorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	if (AActor* MyOwner = GetOwner()) // +0x98
	{
		UGrabbableComponent* Grabbable = MyOwner->FindComponentByClass<UGrabbableComponent>(); // vtable +0x6F0
		if (Grabbable != nullptr && Grabbable->Grabber != nullptr) // +0x278
		{
			if (MyOwner->GetOwner() != Grabbable->Grabber->GetOwner()) // vtable +0x530
			{
				MyOwner->SetOwner(Grabbable->Grabber->GetOwner()); // vtable +0x4D8
			}
		}
	}
	if (!bInstant) // +0xA9
	{
		ApplyEffect(); // 0x14546b180
	}
}

// native thunk 0x145493d20
// TODO(ida31419 stub): impl 0x14546b180. Owner's UA2MassEnergyStorageComponent (FindComponentByClass, vslot +0x6F0) gate (AVRPawn: a
// pawn-side energy reading 0x14556ca00 at +0x1948 compared with 0x1473e991c; otherwise storage +0xA8/+0xAC), then the A2 Mass
// subsystem (0x1454613a0) gets an effect built by 0x145476c60 (0x14546b340), and on a listen server (net mode 3) with bInstant a
// multicast on the subsystem's +0x50 actor (ProcessEvent 0x149d7bd78). The Mass effect structs are not reconstructed.
void UA2MassAttractorComponent::ApplyEffect()
{
}

// native thunk 0x145494230
bool UA2MassAttractorComponent::IsTriggered() const
{
	return bTriggered; // +0x1D0 (read inline by the thunk)
}

// native thunk 0x1454943d0
// TODO(ida31419 stub): impl 0x1454828b0. Takes Amount from the owner's UA2MassEnergyStorageComponent (+0xAC, push-model dirty rep
// index 2) when it holds enough, then spawns Mass entities around the owner through the A2 Mass subsystem (0x1454613a0); the spawn
// part is not reconstructed.
void UA2MassAttractorComponent::ReleaseEnergy(uint8 Amount)
{
}

// native thunk 0x14480d3d0
// inline in the thunk
void UA2MassAttractorComponent::SetMode(EEffectMode NewMode)
{
	EffectMode = NewMode; // +0xA8
}

// native thunk 0x1454946b0
// inline in the thunk (bool read as an int)
void UA2MassAttractorComponent::Trigger(bool bEnabled)
{
	bTriggered = bEnabled; // +0x1D0
	if (bEnabled && (uint8)EffectMode != 0)
	{
		ApplyEffect(); // 0x14546b180
	}
}

