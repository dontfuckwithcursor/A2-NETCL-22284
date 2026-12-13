// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 13 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=offsets).
// NOTE: Done: ctor 0x14542fdf0, GetLifetimeReplicatedProps 0x145440460, TickComponent 0x14545a100, Server_Stun_Implementation
// NOTE:   (slot 190, 0x14544fd30), Server_Activate_Implementation (slot 191, 0x14544fd10). BeginPlay is the shared Super thunk.
// NOTE: OwnerStunnable (+0x258) / ActiveTimeRemaining (+0x260) have no other writer in shipping (see the header); complete.
#include "UStunnerComponent.h"
#include "UStunnableComponent.h"
#include "Net/UnrealNetwork.h"

UStunnerComponent::UStunnerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	isLeftHand = true;
	stunRadius = 25.f;
	stunnerActive = false;
	SetIsReplicatedByDefault(true);
	ActiveTimeRemaining = -1.f;
}

// slot 62, 0x145440460
void UStunnerComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UStunnerComponent, stunnerActive);
}

// slot 121, 0x14545a100
void UStunnerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (ActiveTimeRemaining > 0.f)
	{
		ActiveTimeRemaining -= DeltaTime;
		if (ActiveTimeRemaining <= 0.f)
		{
			stunnerActive = false;
			Server_Activate(false);
		}
	}
}

// native thunk 0x14539c010, slot 191 0x14544fd10
void UStunnerComponent::Server_Activate_Implementation(bool shouldActivate)
{
	stunnerActive = shouldActivate;
}

// native thunk 0x145310180, slot 190 0x14544fd30
void UStunnerComponent::Server_Stun_Implementation(AActor* actor)
{
	UStunnableComponent* Target = actor->FindComponentByClass<UStunnableComponent>();
	if (Target == nullptr)
	{
		return;
	}
	// A blocking target turns the stun back on this stunner's own stunnable.
	UStunnableComponent* Victim = Target->isBlocking ? OwnerStunnable : Target;
	if (-Victim->timeGracePeriod >= Victim->StunTimer)
	{
		Victim->isStunned = true;
		Victim->StunTimer = Victim->timeStayStunned;
	}
}
