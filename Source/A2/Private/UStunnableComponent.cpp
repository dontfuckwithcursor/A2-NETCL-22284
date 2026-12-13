// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 13 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=same).
// NOTE: Done: ctor 0x14542fcb0, GetLifetimeReplicatedProps 0x145440390, BeginPlay 0x145437d80, TickComponent 0x14545a0a0,
// NOTE:   OnRep_IsBlocking (inline in thunk), OnRep_IsStunned 0x145449b80, Server_SetBlocking_Implementation (slot 149, 0x14544fd20).
// NOTE: Non-reflected StunTimer (+0xDC) declared; UStunnerComponent::Server_Stun writes it.
#include "UStunnableComponent.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"
#include "Components/SphereComponent.h"
#include "Net/UnrealNetwork.h"

UStunnableComponent::UStunnableComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	stunnerDistanceForBlocking = 30.f;
	timeStayStunned = 2.f;
	timeGracePeriod = 3.f;
	isStunned = false;
	isBlocking = false;
	StunTimer = -100.f;
	SetIsReplicatedByDefault(true);

	collider = CreateDefaultSubobject<USphereComponent>(TEXT("StunnableCollider"));
	collider->ComponentTags.Add(TEXT("Stunnable"));
}

// slot 62, 0x145440390
void UStunnableComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UStunnableComponent, isStunned);
	DOREPLIFETIME(UStunnableComponent, isBlocking);
}

// slot 118, 0x145437d80
void UStunnableComponent::BeginPlay()
{
	Super::BeginPlay();
	if (GetOwner() && collider)
	{
		// rules constant 0x149653b08 = {SnapToTarget x3, bWeldSimulatedBodies=false}
		collider->AttachToComponent(GetOwner()->GetRootComponent(), FAttachmentTransformRules(EAttachmentRule::SnapToTarget, false));
	}
}

// slot 121, 0x14545a0a0
void UStunnableComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (GetOwner()->GetLocalRole() == ROLE_Authority)
	{
		StunTimer -= DeltaTime;
		if (isStunned && StunTimer <= 0.f)
		{
			isStunned = false;
		}
	}
}

// native thunk 0x14539ba30 (impl inlined)
void UStunnableComponent::OnRep_IsBlocking()
{
	if (isBlocking)
	{
		onStartedBlocking.Broadcast();
	}
}

// native thunk 0x14539ba50, impl 0x145449b80
void UStunnableComponent::OnRep_IsStunned()
{
	if (isStunned)
	{
		onStunnedDelegate.Broadcast();
		AVRPawn* Pawn = Cast<AVRPawn>(GetOwner());
		if (Pawn && Pawn->IsLocallyControlled())
		{
			Pawn->vrController->PlayHapticEffect(hapticStunned, EControllerHand::Left, 1.f, false);
			Pawn->vrController->PlayHapticEffect(hapticStunned, EControllerHand::Right, 1.f, false);
		}
	}
}

// native thunk 0x14539c0a0, slot 149 0x14544fd20
void UStunnableComponent::Server_SetBlocking_Implementation(bool shouldBlock)
{
	isBlocking = shouldBlock;
}
