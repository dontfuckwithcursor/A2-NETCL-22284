// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145303010); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14534d140): owned function CHANGED since CL 22284 (0x145303b20); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14534df90): owned function CHANGED since CL 22284 (0x145304970); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14534c930); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14534cb50); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14555c6b0): owned function CHANGED since CL 22284 (0x145495740); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145563370): cited-game function CHANGED since CL 22284 (0x1454a02e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1454a0540); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14556e6f0): owned function CHANGED since CL 22284 (0x1454aed80); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145572170): cited-game function CHANGED since CL 22284 (0x1454b5bc0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145573bb0): cited-game function CHANGED since CL 22284 (0x1454b7fc0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145577750): cited-game function CHANGED since CL 22284 (0x1454b9ad0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145577bf0): cited-game function CHANGED since CL 22284 (0x1454ba010); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c9130); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done: all 12 native UFUNCTIONs, ctor 0x14555c6b0, GetLifetimeReplicatedProps 0x14556e6f0, BeginPlay 0x1454a0540[22284],
// NOTE:   EndPlay 0x14556a900, Tick 0x143039f30, IsNetRelevantFor 0x1455713c0, game virtuals 227-236 (see header).
// NOTE: Sources: decomp\A2__AA2ToolBase.c + uncached bin2c\j4.c. Original file: A2\Source\A2\Private\VR\A2ToolBase.cpp.
// NOTE: Inlined callee bodies were matched to their UFUNCTIONs: CheckReturnToKiosk inlines UA2ToolSpawnerKioskComponent::ReturnTool
// NOTE:   (its log is A2ToolSpawnerKioskComponent.cpp:110), BeginPlay/OnGrabbed/OnReleased inline SetHoldingPawn, EndPlay inlines
// NOTE:   UA2ToolSpawnerKioskComponent::ToolDestroyed. UHT callers: 0x14534c570 = Kiosk Server_ToolTaken, 0x14534c4f0 = Kiosk
// NOTE:   Server_SpawnTool, 0x14534cb50[22284] = AVRPawn::Server_ToolTaken, 0x14534c930[22284] = AVRPawn::Server_SocketGrabbable,
// NOTE:   0x145303010[22284] = Multicast_TriggerAction (FNames resolved from their static initializers).
// NOTE: Slot 231 (Unknown231, shared "return false") has no identified caller.
#include "AA2ToolBase.h"
#include "AVRPawn.h"
#include "UA2ToolSpawnerKioskComponent.h"
#include "UGrabbableComponent.h"
#include "UGrabbableSocketComponent.h"
#include "UGrabComponent.h"
#include "UPropMovementComponent.h"
#include "Components/SphereComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"

AA2ToolBase::AA2ToolBase(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	USphereComponent* Sphere = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
	SphereComponent = Sphere;
	SphereComponent->SetMobility(EComponentMobility::Movable);
	SphereComponent->SetCollisionProfileName(TEXT("Prop"), true);
	SphereComponent->SetSimulatePhysics(false);
	SetRootComponent(SphereComponent);

	GrabbableComponent = CreateDefaultSubobject<UGrabbableComponent>(TEXT("GrabbableComponent"));
	GrabbableComponent->SetupAttachment(RootComponent);
	GrabbableComponent->OnGrabbed.AddDynamic(this, &ThisClass::OnGrabbed);
	GrabbableComponent->OnReleased.AddDynamic(this, &ThisClass::OnReleased);
	GrabbableComponent->OnThrown.AddDynamic(this, &ThisClass::OnThrown);
	GrabbableComponent->bIsClimbable = false;

	PropMovement = CreateDefaultSubobject<UPropMovementComponent>(TEXT("PropMovement"));
	PropMovement->bTickWithSubsystem = true;
	PropMovement->SetUpdatedComponent(SphereComponent);
	PropMovement->SetComponentTickEnabled(false);

	bReplicates = true;
	bAlwaysRelevant = true;
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	ToolKiosk = nullptr;
	ReturnToKioskDelay = 10.f;
	ReturnToKioskPawnDistance = 1000.f;
	ReturnToKioskDelayLimit = 30.f;
	ReturnToKioskDelayTotal = 0.f;
}
// slot 62, 0x14556e6f0 (DOREPLIFETIME_WITH_PARAMS with default params)
void AA2ToolBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AA2ToolBase, ActiveGrabComponent);
}

// slot 114: the CL 31419 vtable holds AActor::BeginPlay 0x1434e8890 itself; the CL 22284 owner-pawn SetHoldingPawn (0x1454a0540[22284]) is gone.
void AA2ToolBase::BeginPlay()
{
	Super::BeginPlay();
}
// slot 115, 0x14556a900
void AA2ToolBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (GetLocalRole() == ROLE_Authority && ToolKiosk)
	{
		ToolKiosk->ToolDestroyed(this);
	}
	GetWorldTimerManager().ClearAllTimersForObject(this);
	Super::EndPlay(EndPlayReason);
}
// slot 158, 0x143039f30
void AA2ToolBase::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}
// slot 160, 0x1455713c0
bool AA2ToolBase::IsNetRelevantFor(const AActor* RealViewer, const AActor* ViewTarget, const FVector& SrcLocation) const
{
	const AActor* ToolOwner = GetOwner();
	if (ToolOwner == nullptr || RealViewer == ToolOwner->GetInstigatorController())
	{
		return Super::IsNetRelevantFor(RealViewer, ViewTarget, SrcLocation);
	}
	const bool bRelevant = Super::IsNetRelevantFor(RealViewer, ViewTarget, SrcLocation);
	return HasActiveGrabComponent(bRelevant) ? bRelevant : false; // vtable +0x730 with the Super result
}
// native thunk 0x14534cd40, impl 0x145566d70
void AA2ToolBase::CheckReturnToKiosk()
{
	if (ToolKiosk == nullptr || GetLocalRole() != ROLE_Authority)
	{
		GetWorldTimerManager().ClearTimer(ReturnToKioskTimer);
		return;
	}
	if (ActiveGrabComponent != nullptr)
	{
		return;
	}

	ReturnToKioskDelayTotal += ReturnToKioskDelay;
	if (ReturnToKioskDelayTotal < ReturnToKioskDelayLimit && HoldingPawn != nullptr)
	{
		const double DistSquared = FVector::DistSquared(GetActorLocation(), HoldingPawn->GetActorLocation());
		if (DistSquared < ReturnToKioskPawnDistance * ReturnToKioskPawnDistance)
		{
			return;
		}
	}

	ReturnToKioskDelayTotal = 0.f;
	GetWorldTimerManager().ClearTimer(ReturnToKioskTimer);
	ToolKiosk->ReturnTool(this);
}

// native thunk 0x14534cd80 (inline)
UGrabComponent* AA2ToolBase::GetActiveGrabComponent() const
{
	return ActiveGrabComponent;
}

// native thunk 0x14534d140, impl 0x1433197e0[22284]
AVRPawn* AA2ToolBase::GetVRPawn() const
{
	return HoldingPawn;
}

// native thunk 0x14534d260, impl 0x145571350
bool AA2ToolBase::IsGrabbed() const
{
	return GrabbableComponent->bIsGrabbed;
}

// native thunk 0x14534d290, slot 227 0x145572170
void AA2ToolBase::Multicast_TriggerAction_Implementation(AVRPawn* OwnerPawn, UGrabComponent* Grabber, bool ActionState, EControllerHand Hand)
{
	OnTriggerAction.Broadcast(OwnerPawn, Grabber, ActionState, Hand);
	bTriggerInputPressed = ActionState;
	if (ActionState)
	{
		OnTriggerPressed();
	}
	else
	{
		OnTriggerReleased();
	}
}

// native thunk 0x14534d3f0, slot 234 0x145573bb0
void AA2ToolBase::OnGrabbed(UGrabComponent* GrabComponent)
{
	if (GetWorld() == nullptr || GetWorld()->GetNetMode() != NM_Client)
	{
		ActiveGrabComponent = GrabComponent;
	}
	SetActorHiddenInGame(false);
	SetHoldingPawn(GrabComponent->Pawn);
	if (GrabComponent->Pawn)
	{
		GrabComponent->Pawn->Server_ToolTaken(this);
	}
	if (IsValid(ToolKiosk))
	{
		GetWorldTimerManager().ClearTimer(ReturnToKioskTimer);
	}
}

// native thunk 0x14534d530, slot 235 0x145577750
void AA2ToolBase::OnReleased(UGrabComponent* GrabComponent)
{
	if (GetWorld() == nullptr || GetWorld()->GetNetMode() != NM_Client)
	{
		ActiveGrabComponent = nullptr;
	}
	Multicast_TriggerAction(HoldingPawn, nullptr, false, EControllerHand::Left);

	if (GetWorld()->GetNetMode() >= NM_Client)
	{
		APlayerController* PC = GetWorld()->GetFirstPlayerController();
		if (PC && PC->GetPawn())
		{
			if (AVRPawn* LocalPawn = Cast<AVRPawn>(PC->GetPawn()))
			{
				TArray<UGrabbableSocketComponent*> Sockets;
				LocalPawn->GetComponents<UGrabbableSocketComponent>(Sockets);
				for (UGrabbableSocketComponent* Socket : Sockets)
				{
					if (FVector::DistSquared(GetActorLocation(), Socket->GetComponentLocation()) < 900.0)
					{
						LocalPawn->Server_SocketGrabbable(Socket, GrabbableComponent);
						break;
					}
				}
			}
		}
	}

	if (!IsValid(ToolKiosk))
	{
		return;
	}
	GetWorldTimerManager().SetTimer(ReturnToKioskTimer, this, &AA2ToolBase::CheckReturnToKiosk, ReturnToKioskDelay, true, ReturnToKioskDelay);
	SetHoldingPawn(nullptr);
}

// native thunk 0x14534d5c0, impl 0x145577bf0
void AA2ToolBase::OnRep_ActiveGrabComponent()
{
	if (ActiveGrabComponent != nullptr)
	{
		AVRPawn* GrabPawn = ActiveGrabComponent->Pawn;
		if (GrabPawn != nullptr && !GrabPawn->IsLocallyControlled())
		{
			if (GrabbableComponent != nullptr)
			{
				GrabbableComponent->OnGrabbed.Broadcast(ActiveGrabComponent);
			}
			LastRepGrabComponent = ActiveGrabComponent;
		}
	}
	else if (LastRepGrabComponent != nullptr)
	{
		AVRPawn* GrabPawn = LastRepGrabComponent->Pawn;
		if (GrabPawn != nullptr && !GrabPawn->IsLocallyControlled())
		{
			if (GrabbableComponent != nullptr)
			{
				GrabbableComponent->OnReleased.Broadcast(LastRepGrabComponent);
			}
			LastRepGrabComponent = nullptr;
		}
	}
}

// native thunk 0x14534d640, slot 236 0x143917630 (shared body: forwards to vtable slot 235 with the same first argument)
void AA2ToolBase::OnThrown(UGrabComponent* GrabComponent, const FVector& ThrowVelocity, const FVector& ThrowAngularVelocity)
{
	OnReleased(GrabComponent);
}

// native thunk 0x14349d700, slot 228 0x14557f5b0
void AA2ToolBase::Server_ToolTaken_Implementation()
{
	if (ToolKiosk)
	{
		ToolKiosk->Server_ToolTaken(this);
	}
}

// native thunk 0x14534dd70, impl 0x145581e40
void AA2ToolBase::SetHoldingPawn(AVRPawn* NewPawn)
{
	if (bHasHoldingPawn && NewPawn == HoldingPawn)
	{
		return;
	}
	if (NewPawn != nullptr && NewPawn->IsLocallyControlled())
	{
		HoldingPawn = NewPawn;
	}
	if (!bHasHoldingPawn && ToolKiosk)
	{
		ToolKiosk->Server_ToolTaken(this);
	}
	bHasHoldingPawn = NewPawn != nullptr;
}

// native thunk 0x14534df90, impl 0x1454c9130[22284]
void AA2ToolBase::SetToolKiosk(UA2ToolSpawnerKioskComponent* NewToolKiosk)
{
	ToolKiosk = NewToolKiosk;
}


// slot 229, 0x145563370
void AA2ToolBase::AttachToPawn()
{
	if (ToolKiosk == nullptr && HoldingPawn != nullptr)
	{
		SphereComponent->SetSimulatePhysics(false);
		const FString NetRole = GetLocalRole() == ROLE_Authority ? TEXT("Server") : TEXT("Client");
		const FString Message = FString::Printf(TEXT("Attaching to pawn (%s)"), *NetRole);
		UE_LOG(LogTemp, Warning, TEXT("%s"), *Message);
		SetActorHiddenInGame(true);
	}
}
// slot 230, 0x145571bf0
bool AA2ToolBase::HasActiveGrabComponent(bool bSuperRelevant) const
{
	return IsValid(ActiveGrabComponent);
}
// slot 231, 0x140faaeb0
bool AA2ToolBase::Unknown231() const
{
	return false;
}
// slot 232, 0x140faad80 (empty)
void AA2ToolBase::OnTriggerPressed()
{
}
// slot 233, 0x140faad80 (empty)
void AA2ToolBase::OnTriggerReleased()
{
}