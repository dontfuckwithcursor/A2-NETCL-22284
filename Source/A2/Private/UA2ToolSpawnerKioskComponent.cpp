// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145303620); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14557f190): cited-game function CHANGED since CL 22284 (0x1454c1de0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14557f5d0): cited-game function CHANGED since CL 22284 (0x1454c2220); re-reconstruct from the 31419 binary
// NOTE: Done: ctor (0x14555f220), Activate/Deactivate/BeginPlay/EndPlay, all 5 UFUNCTIONs: ReturnTool (0x14557de30),
// NOTE:   Server_SpawnTool_Implementation (slot 322, 0x14557f190), Server_ToolTaken_Implementation (slot 323, 0x14557f5d0),
// NOTE:   SpawnTool, ToolDestroyed. Logs are LogTemp Warning, as in shipping (A2ToolSpawnerKioskComponent.cpp:90/110/170/192).
// NOTE: ReturnTool reads AA2ToolBase::bHasHoldingPawn (+0x2FA).
// NOTE: Findings: Server_SpawnTool builds an FActorSpawnParameters (Owner = GetOwner()) but never uses it: the actual spawn is
// NOTE:   delegated to Blueprint via SpawnToolViaBlueprint (0x14534bf80 = its Broadcast). 0x14350ce60 = SetActorLocationAndRotation,
// NOTE:   0x14350c900 = SetActorEnableCollision.
#include "UA2ToolSpawnerKioskComponent.h"
#include "AA2ToolBase.h"
#include "Components/PrimitiveComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"

namespace
{
	const TCHAR* NetRoleString(const UActorComponent* Component)
	{
		return Component->GetOwner()->GetLocalRole() == ROLE_Authority ? TEXT("Server") : TEXT("Client");
	}
}
// shipping 0x14555f220
UA2ToolSpawnerKioskComponent::UA2ToolSpawnerKioskComponent()
{
	bUseAttachParentBound = true;
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
	SetIsReplicatedByDefault(true);
	SetCollisionProfileName(TEXT("NoCollision"), true);
	SpawnReplacementDelay = 4.0f;
	StoredToolsMax = 2;
}
// slot 88, shipping 0x145561580
void UA2ToolSpawnerKioskComponent::Activate(bool bReset)
{
	Super::Activate(bReset);
	if (GetOwner()->GetLocalRole() == ROLE_Authority)
	{
		SpawnToolTimerHandle.Invalidate();
		Server_SpawnTool();
	}
}
// slot 89, shipping 0x145568e30
void UA2ToolSpawnerKioskComponent::Deactivate()
{
	Super::Deactivate();
	for (AA2ToolBase* Tool : StoredTools)
	{
		if (IsValid(Tool))
		{
			Tool->Destroy();
		}
	}
}
// slot 118, shipping 0x145564930
void UA2ToolSpawnerKioskComponent::BeginPlay()
{
	Super::BeginPlay();
	Activate(false);
}
// slot 119, shipping 0x14556ae00
void UA2ToolSpawnerKioskComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	for (AA2ToolBase* Tool : StoredTools)
	{
		if (IsValid(Tool))
		{
			Tool->Destroy();
		}
	}
	GetOwner()->GetWorldTimerManager().ClearAllTimersForObject(this);
}
// native thunk 0x14534da90, impl 0x14557de30
void UA2ToolSpawnerKioskComponent::ReturnTool(AA2ToolBase* Tool)
{
	if (Tool == nullptr || Tool == CurrentTool)
	{
		return;
	}

	Tool->SetActorHiddenInGame(true);
	Tool->SetActorEnableCollision(false);

	if (GetOwner()->GetLocalRole() != ROLE_Authority)
	{
		return;
	}

	if (StoredTools.Num() >= StoredToolsMax)
	{
		Tool->Destroy();
		return;
	}

	if (!Tool->bHasHoldingPawn) // +0x2FA
	{
		if (Tool->ToolKiosk)
		{
			Tool->ToolKiosk->Server_ToolTaken(Tool);
		}
		Tool->bHasHoldingPawn = false;
	}
	else if (Tool->HoldingPawn != nullptr)
	{
		Tool->bHasHoldingPawn = false;
	}

	StoredTools.Add(Tool);
	UE_LOG(LogTemp, Warning, TEXT("%s: Stored tool actor"), NetRoleString(this));
}

// native thunk 0x14534db40
// slot 322, shipping 0x14557f190
void UA2ToolSpawnerKioskComponent::Server_SpawnTool_Implementation()
{
	if (CurrentTool != nullptr)
	{
		return;
	}

	const FVector Location = GetComponentLocation();
	const FRotator Rotation = GetComponentRotation();

	if (StoredTools.Num() > 0)
	{
		AA2ToolBase* Tool = StoredTools.Pop();
		Tool->SetActorLocationAndRotation(Location, Rotation, false, nullptr, ETeleportType::None);
		UPrimitiveComponent* RootPrimitive = Cast<UPrimitiveComponent>(Tool->GetRootComponent());
		RootPrimitive->SetAllPhysicsLinearVelocity(FVector::ZeroVector, false);
		Tool->SetActorHiddenInGame(false);
		Tool->SetActorEnableCollision(true);
		Tool->ForceNetUpdate();
		CurrentTool = Tool;
		UE_LOG(LogTemp, Warning, TEXT("%s: Reusing tool actor"), NetRoleString(this));
		return;
	}

	UClass* ToolClass = ToolToSpawn.Get();
	if (ToolClass != nullptr && ToolClass->IsChildOf(AA2ToolBase::StaticClass()))
	{
		FActorSpawnParameters SpawnParams; // built but unused in shipping
		SpawnParams.Owner = GetOwner();
		(void)SpawnParams;

		SpawnToolViaBlueprint.Broadcast(ToolToSpawn, Location, Rotation);
		UE_LOG(LogTemp, Warning, TEXT("%s: Spawning actor"), NetRoleString(this));
	}
}

// slot 323, shipping 0x14557f5d0
void UA2ToolSpawnerKioskComponent::Server_ToolTaken_Implementation(AA2ToolBase* Tool)
{
	if (Tool != CurrentTool)
	{
		return;
	}
	CurrentTool = nullptr;

	FTimerManager& TimerManager = GetOwner()->GetWorldTimerManager();
	if (!TimerManager.IsTimerActive(SpawnToolTimerHandle))
	{
		TimerManager.SetTimer(SpawnToolTimerHandle, this, &UA2ToolSpawnerKioskComponent::SpawnTool, SpawnReplacementDelay, false);
	}
	UE_LOG(LogTemp, Warning, TEXT("%s: Tool taken"), NetRoleString(this));
}

// native thunk 0x14534e020
void UA2ToolSpawnerKioskComponent::SpawnTool()
{
	SpawnToolTimerHandle.Invalidate();
	Server_SpawnTool();
}

// native thunk 0x14534e510
void UA2ToolSpawnerKioskComponent::ToolDestroyed(AA2ToolBase* Tool)
{
	StoredTools.RemoveSingle(Tool);
	if (Tool == CurrentTool)
	{
		CurrentTool = nullptr;
		SpawnToolTimerHandle.Invalidate();
		Server_SpawnTool();
	}
}

