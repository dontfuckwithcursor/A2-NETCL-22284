// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145303580); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145303620); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145304110); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145304580); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14555f150): owned function CHANGED since CL 22284 (0x145497e40); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x14549d1a0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145563370): cited-game function CHANGED since CL 22284 (0x1454a02e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454a2910); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454a3730); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454a41c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1454a6a90); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1454aa1e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1454aefa0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c0ea0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c1d80); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454ca690); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1454cde50); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1455b1db0): cited-game function CHANGED since CL 22284 (0x1454ea890); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1455b3570): cited-game function CHANGED since CL 22284 (0x1454ec050); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done: ctor (0x14555f150), GLRP (push-based, 0x1454aefa0[22284]), Activate/Deactivate/EndPlay/TickComponent, OnRep_SpawnedTool,
// NOTE:   ClientResetTool_Implementation (slot 322, 0x1454a41c0[22284]), ServerResetTool_Implementation/_Validate (slots 324/323),
// NOTE:   IsPointInside (slot 325), ResetTool (slot 326, 0x1454c0ea0[22284]), SpawnTool (0x1454ca690[22284]), tick helper (0x1454a3730[22284]).
// NOTE: Uncertain: exact FActorSpawnParameters fields in SpawnTool (Owner = GetOwner(), one flag byte = 1 -> AlwaysSpawn assumed),
// NOTE:   and that the post-spawn timer (0x143fb9430, lambda 0x1454a2910[22284]) is SetTimerForNextTick.
#include "UA2ToolSpawnerComponent.h"
#include "AA2ToolBase.h"
#include "UA2ToolSpawnerKioskComponent.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"
#include "UGrabComponent.h"
#include "UGrabComponent.h"
#include "UGrabbableComponent.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"
#include "Engine/World.h"
#include "TimerManager.h"

namespace
{
	const TCHAR* NetRoleString(const UActorComponent* Component)
	{
		const AActor* Owner = Component->GetOwner();
		return (Owner && Owner->GetLocalRole() == ROLE_Authority) ? TEXT("Server") : TEXT("Client");
	}
}
// shipping 0x14555f150
UA2ToolSpawnerComponent::UA2ToolSpawnerComponent()
{
	bUseAttachParentBound = true;
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
	SetIsReplicatedByDefault(true);
	SetCollisionProfileName(TEXT("NoCollision")); // 0x143d7db60
	SetGenerateOverlapEvents(false); // 0x143796f90
	bNeverNeedsRenderUpdate = true;  // +0x91 |= 0x80
	bPendingReset = false; // CL 31419 +0x558 = 0 (Tool +0x560 / ToolClass +0x568 zeroed)
}
// slot 62, shipping 0x14556e8f0 (push-based Tool only; the 22284 SpawnedTool entry is gone)
void UA2ToolSpawnerComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	FDoRepLifetimeParams Params;
	Params.bIsPushBased = true;
	DOREPLIFETIME_WITH_PARAMS_FAST(UA2ToolSpawnerComponent, Tool, Params);
}

// slot 88, shipping 0x145561520
void UA2ToolSpawnerComponent::Activate(bool bReset)
{
	Super::Activate(bReset);
	if (GetOwner()->GetLocalRole() == ROLE_Authority) // +0x98 -> +0x160
	{
		if (IsValid(Tool))
		{
			ResetTool(); // vtable +0xA28
		}
		else
		{
			SpawnTool(); // 0x14558ed10
		}
	}
}
// slot 89, shipping 0x145568dd0
void UA2ToolSpawnerComponent::Deactivate()
{
	Super::Deactivate();
	if (IsValid(Tool))
	{
		Tool->Destroy(); // 0x1434eda20 (false, true)
		Tool = nullptr;
		MARK_PROPERTY_DIRTY_FROM_NAME(UA2ToolSpawnerComponent, Tool, this);
	}
}
// slot 119, shipping 0x14556ada0
void UA2ToolSpawnerComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	if (IsValid(Tool))
	{
		Tool->Destroy();
		Tool = nullptr;
		MARK_PROPERTY_DIRTY_FROM_NAME(UA2ToolSpawnerComponent, Tool, this);
	}
}
// slot 121, shipping 0x1454cde50[22284]
void UA2ToolSpawnerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	CheckToolLeftSpawner();
}
// shipping 0x145590e80 (tail-called from TickComponent 0x145591570)
void UA2ToolSpawnerComponent::CheckToolLeftSpawner()
{
	AVRPawn* Pawn = Cast<AVRPawn>(GetOwner());
	if (Pawn == nullptr || !IsValid(Tool) || !Pawn->IsLocallyControlled()) // vtable +0x7D8
	{
		return;
	}
	if (Tool->GrabbableComponent->bIsGrabbed || bPendingReset) // tool +0x2B0 -> +0x272; +0x558
	{
		return;
	}
	if (IsPointInside(Tool->GetActorLocation())) // vtable +0xA20
	{
		return;
	}
	// The tool has left the spawner volume while not held: a free hand gripping inside the spawner resets it (left first; the right
	// hand is only tested when the left one does not reset).
	if (const AVRPlayerController* Controller = Cast<AVRPlayerController>(Pawn->GetController())) // +0x2D8
	{
		if ((!Pawn->LeftGrabber->IsHolding() && Controller->ControllerState.bLeftGrip
				&& IsPointInside(Pawn->GetFragmentLeftHandTransWorld().GetLocation())) // 0x1455b5fb0, 0x1455b1db0
			|| (!Pawn->RightGrabber->IsHolding() && Controller->ControllerState.bRightGrip
				&& IsPointInside(Pawn->GetFragmentRightHandTransWorld().GetLocation()))) // 0x1455b3570
		{
			ResetTool(); // vtable +0xA28
		}
	}
}
// slot 325, shipping 0x145571c10
bool UA2ToolSpawnerComponent::IsPointInside(const FVector& Point) const
{
	const float Radius = GetScaledSphereRadius();
	return FVector::DistSquared(GetComponentLocation(), Point) < static_cast<double>(Radius * Radius);
}
// slot 325, shipping 0x14557d7d0
void UA2ToolSpawnerComponent::ResetTool()
{
	if (GetOwner()->GetLocalRole() != ROLE_Authority)
	{
		bPendingReset = true; // +0x558
		Server_ResetTool(); // 0x14534c370
		return;
	}
	if (IsValid(Tool))
	{
		Tool->AttachToPawn(); // vtable +0x728
		Client_ResetTool(); // 0x14534bdc0
	}
}
// shipping 0x14558ed10. CL 31419 no longer destroys a previous tool, logs or defers the attach: the spawn result goes straight into Tool.
void UA2ToolSpawnerComponent::SpawnTool()
{
	if (ToolClass == nullptr || !ToolClass->IsChildOf(AA2ToolBase::StaticClass()))
	{
		return;
	}

	FActorSpawnParameters SpawnParams; // 0x144016810
	SpawnParams.Owner = GetOwner();
	SpawnParams.Instigator = Cast<APawn>(GetOwner());
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn; // +0x30 = 1
	SpawnParams.ObjectFlags |= RF_Transient; // +0x34 |= 0x40
	const FVector Location = GetComponentLocation();
	const FRotator Rotation = GetComponentRotation();

	Tool = Cast<AA2ToolBase>(GetWorld()->SpawnActor(ToolClass.Get(), &Location, &Rotation, SpawnParams)); // 0x143aabd40 (unchecked)
	Tool->SetActorHiddenInGame(true); // vtable +0x360
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2ToolSpawnerComponent, Tool, this);
	if (Tool != nullptr)
	{
		// Same holding-pawn handoff as OnRep_Tool (0x145577e50), inlined here without its IsValid check.
		OnRep_Tool();
	}
}
// native thunk 0x14534cd60
void UA2ToolSpawnerComponent::Client_ResetTool_Implementation()
{

	// impl 0x145567050
	bPendingReset = false; // shipping +0x558
	if (Tool != nullptr && IsValid(Tool)) // +0x560
	{
		Tool->AttachToPawn(); // vtable +0x728 (slot 229)
	}
}

// native thunk 0x14534d600
void UA2ToolSpawnerComponent::OnRep_Tool() const
{

	// impl 0x145577e50
	if (!IsValid(Tool))
	{
		return;
	}
	AVRPawn* OwnerPawn = Cast<AVRPawn>(GetOwner()); // +0x98
	if (!Tool->bHasHoldingPawn || OwnerPawn != Tool->HoldingPawn) // 31419 +0x302
	{
		if (OwnerPawn != nullptr && OwnerPawn->IsLocallyControlled())
		{
			Tool->HoldingPawn = OwnerPawn;
		}
		if (!Tool->bHasHoldingPawn && Tool->ToolKiosk != nullptr)
		{
			Tool->ToolKiosk->Server_ToolTaken(Tool); // 0x14534c570
		}
		Tool->bHasHoldingPawn = OwnerPawn != nullptr;
	}
	Tool->AttachToPawn(); // vtable +0x728
}

// native thunk 0x14534db40
void UA2ToolSpawnerComponent::Server_ResetTool_Implementation()
{

	// impl 0x14557edf0: virtual slot 325 (0x14557d7d0)
	ResetTool();
}



#if 0 // CL 31419: the CL 22284 reconstruction below has no 31419 counterpart under the same name
       // (UFUNCTION/type renamed or removed). Kept as reference for the 31419 equivalent; not compiled.
// native thunk 0x145304580[22284], slot 324 impl 0x1454c1d80[22284]
void UA2ToolSpawnerComponent::ServerResetTool_Implementation()
{
	ResetTool();
}
// slot 323
bool UA2ToolSpawnerComponent::ServerResetTool_Validate()
{
	return true;
}
// native thunk 0x145304110[22284]
void UA2ToolSpawnerComponent::OnRep_SpawnedTool()
{
	if (IsValid(SpawnedTool))
	{
		SpawnedTool->AttachToPawn(); // slot 229 (0x145563370)
	}
}
// native thunk 0x145303620[22284], slot 322 impl 0x1454a41c0[22284]
void UA2ToolSpawnerComponent::ClientResetTool_Implementation()
{
	bPendingReset = false;
	if (IsValid(SpawnedTool))
	{
		SpawnedTool->AttachToPawn(); // slot 229 (0x145563370)
	}
}
#endif // CL 22284 reference


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// slot 62, shipping 0x1454aefa0[22284]
void UA2ToolSpawnerComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UA2ToolSpawnerComponent, Tool);
	FDoRepLifetimeParams Params;
	Params.bIsPushBased = true;
	DOREPLIFETIME_WITH_PARAMS_FAST(UA2ToolSpawnerComponent, SpawnedTool, Params);
}
// slot 88, shipping 0x14549d1a0[22284]
void UA2ToolSpawnerComponent::Activate(bool bReset)
{
	Super::Activate(bReset);
	if (GetOwner()->GetLocalRole() == ROLE_Authority)
	{
		if (!IsValid(SpawnedTool))
		{
			SpawnTool();
		}
		else
		{
			ResetTool();
		}
	}
}
// slot 89, shipping 0x1454a6a90[22284]
void UA2ToolSpawnerComponent::Deactivate()
{
	Super::Deactivate();
	if (IsValid(SpawnedTool))
	{
		SpawnedTool->Destroy();
		SpawnedTool = nullptr;
		MARK_PROPERTY_DIRTY_FROM_NAME(UA2ToolSpawnerComponent, SpawnedTool, this);
	}
}
// slot 119, shipping 0x1454aa1e0[22284]
void UA2ToolSpawnerComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	if (IsValid(SpawnedTool))
	{
		SpawnedTool->Destroy();
		SpawnedTool = nullptr;
		MARK_PROPERTY_DIRTY_FROM_NAME(UA2ToolSpawnerComponent, SpawnedTool, this);
	}
}
// shipping 0x1454a3730[22284]
void UA2ToolSpawnerComponent::CheckToolLeftSpawner()
{
	AVRPawn* Pawn = Cast<AVRPawn>(GetOwner());
	if (Pawn == nullptr || !IsValid(SpawnedTool) || !Pawn->IsLocallyControlled())
	{
		return;
	}
	if (SpawnedTool->GrabbableComponent->bIsGrabbed || bPendingReset)
	{
		return;
	}
	if (IsPointInside(SpawnedTool->GetRootComponent()->GetComponentLocation()))
	{
		return;
	}
	// The tool has left the spawner volume while not held: a free hand gripping inside the spawner resets it (controller state +0xBC8 /
	// +0xBD8 bit 0 = grip; hand locations from the entity fragment 0x1455b1db0 / 0x1455b3570).
	if (const AVRPlayerController* Controller = Cast<AVRPlayerController>(Pawn->GetController()))
	{
		if (Pawn->LeftGrabber->currentGrabbable == nullptr && Controller->ControllerState.bLeftGrip
			&& IsPointInside(Pawn->GetFragmentLeftHandTransWorld().GetLocation()))
		{
			ResetTool();
		}
		if (Pawn->RightGrabber->currentGrabbable == nullptr && Controller->ControllerState.bRightGrip
			&& IsPointInside(Pawn->GetFragmentRightHandTransWorld().GetLocation()))
		{
			ResetTool();
		}
	}
}
// slot 326, shipping 0x1454c0ea0[22284]
void UA2ToolSpawnerComponent::ResetTool()
{
	if (GetOwner()->GetLocalRole() == ROLE_Authority)
	{
		if (IsValid(SpawnedTool))
		{
			SpawnedTool->AttachToPawn(); // slot 229
		}
		ClientResetTool();
	}
	else
	{
		bPendingReset = true;
		ServerResetTool();
	}
}
// shipping 0x1454ca690[22284]
void UA2ToolSpawnerComponent::SpawnTool()
{
	UClass* ToolClass = ToolToSpawn.Get();
	if (ToolClass == nullptr || !ToolClass->IsChildOf(AA2ToolBase::StaticClass()))
	{
		return;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = GetOwner();
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	const FVector Location = GetComponentLocation();
	const FRotator Rotation = GetComponentRotation();

	AA2ToolBase* NewTool = Cast<AA2ToolBase>(GetWorld()->SpawnActor(ToolClass, &Location, &Rotation, SpawnParams));
	if (NewTool != nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: Spawning actor"), NetRoleString(this));
		GetWorld()->GetTimerManager().SetTimerForNextTick([NewTool]()
		{
			if (IsValid(NewTool))
			{
				NewTool->AttachToPawn(); // lambda 0x1454a2910[22284], vtable +0x728
			}
		});
	}

	if (IsValid(SpawnedTool))
	{
		SpawnedTool->Destroy();
		SpawnedTool = nullptr;
		MARK_PROPERTY_DIRTY_FROM_NAME(UA2ToolSpawnerComponent, SpawnedTool, this);
		UE_LOG(LogTemp, Warning, TEXT("%s: Destroying old spawned actor"), NetRoleString(this));
	}

	SpawnedTool = NewTool;
	SpawnedTool->ForceNetUpdate();
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2ToolSpawnerComponent, SpawnedTool, this);
}
#endif // CL 22284 reference (stubbed)
