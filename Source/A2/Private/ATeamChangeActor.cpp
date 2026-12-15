// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14471b130); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1447236c0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14539af80): owned function CHANGED since CL 22284 (0x1453422c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145383720); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14542e260): owned function CHANGED since CL 22284 (0x145389c60); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145436bc0): owned function CHANGED since CL 22284 (0x145394d20); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453a2210); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145442e10): cited-game function CHANGED since CL 22284 (0x1453a34a0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145442ee0): cited-game function CHANGED since CL 22284 (0x1453a3540); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453aaa00); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145455840): cited-game function CHANGED since CL 22284 (0x1453c45a0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145455f20): cited-game function CHANGED since CL 22284 (0x1453c48b0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454e3b57); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454e4658); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: done: CreateDynamicMaterial (0x14543c940), HandleGamemodeBegun (0x145441a50), HandleGamemodeStopped (thunk), InteriorColliderEndOverlapped
// NOTE: (0x145442e10), InteriorColliderOverlapped (0x145442ee0), SetDynamicMaterialColor (0x145450290).
#include "ATeamChangeActor.h"
#include "UA2GameInstance.h"
#include "UAxTextRenderComponent.h"
#include "UPrefabComponent.h"
#include "AVRPawn.h"
#include "UA2PlayerTeamComponent.h"
#include "Net/Core/PushModel/PushModel.h"
#include "UTeamChangeComponent.h"
#include "UTeamChangeComponentInterface.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Components/BoxComponent.h"
#include "ATicketManager.h"
#include "AModuleSlot.h"
#include "UNetEventsManager.h"
#include "NetworkedObjectPrefab.h"
#include "Engine/World.h"

bool ATeamChangeActor::IsValidLocalPlayerBody(AActor* OtherActor, UPrimitiveComponent* OtherComp) const
{
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	return Pawn
		&& Pawn->IsLocallyControlled()
		&& OtherComp == Pawn->rootCollision
		&& (uint8)Pawn->GetPawnTeamIndex() != 0xFF;
}
// native thunk 0x14539b490
void ATeamChangeActor::CreateDynamicMaterial()
{
	TeamChangeDynamicMaterial = UMaterialInstanceDynamic::Create(ParentMaterial, this);
	TeamSwitcherMesh->SetMaterial(0, TeamChangeDynamicMaterial);
}

// native thunk 0x14539b530
void ATeamChangeActor::HandleGamemodeBegun()
{
	if (bUseTeamChangerEntranceDelay)
	{
		bGamemodeActive = true;
		SetActorTickEnabled(true);
	}
}

// native thunk 0x14539b550
void ATeamChangeActor::HandleGamemodeStopped()
{
	if (bUseTeamChangerEntranceDelay)
	{
		bGamemodeActive = false;
		SetActorTickEnabled(true); // shipping passes true here too
	}
}

// native thunk 0x14539b570
void ATeamChangeActor::InteriorColliderEndOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (bUseTeamChangerEntranceDelay && bInteriorCheckEnabled && bGamemodeActive && OtherActor)
	{
		if (IsValidLocalPlayerBody(OtherActor, OtherComp))
		{
			SetActorTickEnabled(true);
		}
	}
}

// native thunk 0x14539b6d0
void ATeamChangeActor::InteriorColliderOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (bUseTeamChangerEntranceDelay && bInteriorCheckEnabled && bGamemodeActive && OtherActor)
	{
		if (IsValidLocalPlayerBody(OtherActor, OtherComp))
		{
			SavedPawn = Cast<AVRPawn>(OtherActor);
			SetActorTickEnabled(true);
		}
	}
}

// native thunk 0x14539c940
void ATeamChangeActor::SetDynamicMaterialColor(const FLinearColor& NewColor) const
{
	if (TeamChangeDynamicMaterial)
	{
		TeamChangeDynamicMaterial->SetVectorParameterValue(FName("Color"), NewColor);
	}
}

// 0x14542e260
ATeamChangeActor::ATeamChangeActor()
{
	bPadlockLocked = false;              // word +0x2B0 = 0
	bGamemodeActive = false;
	EntranceProgress = 1.f;              // +0x2B8 (+0x2B4 = 0.1f, unnamed)
	bSwitcherEnabled = true;             // dword +0x2BC = 0x100 -> +0x2BD = 1
	bBlockerActive = false;
	bInteriorCheckEnabled = false;
	bUseTeamChangerEntranceDelay = true; // +0x2C0 = 1
	SavedPawn = nullptr;                 // +0x2C8 (+0x2D0 = 3, unnamed)

	ObjectPrefabComp = CreateDefaultSubobject<UPrefabComponent>(TEXT("objectPrefabComponent")); // +0x2D8
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("SphereComp"))); // CL 31419 0x14542e260: new native root, 0x143510cc0
	TeamChangeComp = CreateDefaultSubobject<UTeamChangeComponent>(TEXT("TeamChangeComponent")); // +0x318
	TeamChangeComp->SetupAttachment(RootComponent);
	TeamSwitcherMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TeamSwitcherMesh")); // +0x310
	TeamSwitcherMesh->SetupAttachment(RootComponent);
	LoadingBar = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LoadingBar")); // +0x320
	LoadingBar->SetupAttachment(RootComponent);
	Padlock = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Padlock")); // +0x328
	Padlock->SetupAttachment(RootComponent);
	PropBlocker = CreateDefaultSubobject<UBoxComponent>(TEXT("PropBlocker")); // +0x2F8
	PropBlocker->SetupAttachment(TeamSwitcherMesh);
	TeamSizeText = CreateDefaultSubobject<UAxTextRenderComponent>(TEXT("AxTeamSizeText")); // +0x2E0
	TeamSizeText->SetupAttachment(RootComponent);
	WelcomeText = CreateDefaultSubobject<UAxTextRenderComponent>(TEXT("AxWelcomeText")); // +0x2E8
	WelcomeText->SetupAttachment(RootComponent);
	BlockerCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("BlockerCollider")); // +0x2F0
	BlockerCollider->SetupAttachment(RootComponent);
	TeamClearerCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("TeamClearerCollider")); // +0x300
	TeamClearerCollider->SetupAttachment(TeamSwitcherMesh);
	InteriorOverlapCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("InteriorOverlapCollider")); // +0x308
	InteriorOverlapCollider->SetupAttachment(RootComponent);
	TeamSwitcherMesh->SetGenerateOverlapEvents(true);

	PrimaryActorTick.bCanEverTick = true;           // +0x3A = (+0x3A & 0xF9) | 2
	PrimaryActorTick.bStartWithTickEnabled = false;
}
// slot 114, 0x145436bc0
void ATeamChangeActor::BeginPlay()
{
	Super::BeginPlay(); // 0x1434e8890
	GameInstance = GetWorld() != nullptr ? Cast<UA2GameInstance>(GetWorld()->GetGameInstance()) : nullptr; // +0x2B0
	if (TeamClearerCollider != nullptr) // +0x308 and every box below it
	{
		TeamClearerCollider->OnComponentBeginOverlap.AddUniqueDynamic(this, &ATeamChangeActor::TeamClearerOverlapped);
		TArray<USceneComponent*> Children;
		TeamClearerCollider->GetChildrenComponents(true, Children); // 0x1437c9c50
		for (USceneComponent* Child : Children)
		{
			if (UBoxComponent* Box = Cast<UBoxComponent>(Child))
			{
				Box->OnComponentBeginOverlap.AddUniqueDynamic(this, &ATeamChangeActor::TeamClearerOverlapped);
			}
		}
	}
	if (TeamSwitcherMesh != nullptr) // +0x318
	{
		TeamSwitcherMesh->OnComponentBeginOverlap.AddUniqueDynamic(this, &ATeamChangeActor::TeamSwitcherOverlapped);
		TeamSwitcherMesh->OnComponentEndOverlap.AddUniqueDynamic(this, &ATeamChangeActor::TeamSwitcherEndOverlap); // CL 31419
	}
	if (InteriorOverlapCollider != nullptr) // +0x310
	{
		InteriorOverlapCollider->OnComponentBeginOverlap.AddUniqueDynamic(this, &ATeamChangeActor::InteriorColliderOverlapped);
		InteriorOverlapCollider->OnComponentEndOverlap.AddUniqueDynamic(this, &ATeamChangeActor::InteriorColliderEndOverlapped);
	}
}
namespace
{
	// "<prefab idx><Suffix>" sent with the pawn's player index (TeamChangeComp +0x260/+0x268 -> 0x1447236c0[22284], SendEvent<int32> 0x145383720[22284])
	void SendTeamChangeEvent(UTeamChangeComponent* Component, const TCHAR* Suffix, int32 PlayerIndex)
	{
		UWorld* World = Component != nullptr ? Component->GetWorld() : nullptr;
		UNetEventsManager* NetEventsManager = World != nullptr ? World->GetSubsystem<UNetEventsManager>() : nullptr; // 0x146712e20[22284]
		if (NetEventsManager != nullptr && Component->RootRef.Id.Store != nullptr)
		{
			NetEventsManager->SendEvent(GetPrefabNode(Component->RootRef.Id)->GetData()->Idx.ToString(EGuidFormats::DigitsWithHyphens) + FString(Suffix), PlayerIndex);
		}
	}

	bool IsLocalBodyOverlap(AActor* OtherActor, UPrimitiveComponent* OtherComp, bool bRequireTeam)
	{
		AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
		return Pawn != nullptr && Pawn->IsLocallyControlled() // vtable +0x7D8
			&& (!bRequireTeam || (uint8)Pawn->GetPawnTeamIndex() != 0xFF)
			&& OtherComp == Pawn->rootCollision; // +0x5D8
	}
}
// 0x145458180
void ATeamChangeActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (bUseTeamChangerEntranceDelay && bInteriorCheckEnabled && (SavedPawn == nullptr || (uint8)SavedPawn->GetPawnTeamIndex() != 0xFF) && bGamemodeActive)
	{
		bool bInside = false;
		if (SavedPawn != nullptr)
		{
			bInside = InteriorOverlapCollider->IsOverlappingComponent(SavedPawn->rootCollision);
			const FVector Forward = RootComponent != nullptr ? RootComponent->GetForwardVector() : FVector::ForwardVector;
			const bool bLooking = SavedPawn->IsCameraAlignedWithVector(Forward, 0.75f) && SavedPawn->IsPointNearCenterOfCamera(LoadingBar->GetComponentLocation(), 0.9f); // DesiredDot 0.75 / 0.9 (xmm2)
			if (bInside && bLooking)
			{
				LoadingBar->SetHiddenInGame(false);
				const float Old = EntranceProgress;
				EntranceProgress = Old <= 0.0085f ? 0.f : Old - 0.0085f;
				if (Old != EntranceProgress)
				{
					LoadingBar->SetScalarParameterValueOnMaterials(FName("Percent"), EntranceProgress);
				}
				if (EntranceProgress == 0.f)
				{
					LoadingBar->SetHiddenInGame(true);
					TeamSwitcherMesh->SetCollisionProfileName(FName("OverlapAll"), true); // vtable +0x738
					Padlock->SetStaticMesh(PadlockUnlocked); // vtable +0xA68
					bSwitcherEnabled = true;
					bPadlockLocked = false;
					bSwitcherEnabled = true;
					SetActorTickEnabled(false); // vtable +0x480
				}
				return;
			}
		}
		LoadingBar->SetHiddenInGame(true);
		const float Old = EntranceProgress;
		EntranceProgress = Old >= 0.98f ? 1.f : Old + 0.02f;
		if (Old != EntranceProgress)
		{
			LoadingBar->SetScalarParameterValueOnMaterials(FName("Percent"), EntranceProgress);
		}
		if (!bInside && EntranceProgress == 1.f)
		{
			bPadlockLocked = true;
			TeamSwitcherMesh->SetCollisionProfileName(FName("BlockAll"), true);
			bSwitcherEnabled = false;
			Padlock->SetStaticMesh(PadlockLocked);
			SetActorTickEnabled(false);
		}
		return;
	}
	// no entrance delay (or the gamemode is not running): the switcher is open
	bPadlockLocked = false;
	TeamSwitcherMesh->SetCollisionProfileName(FName("OverlapAll"), true);
	Padlock->SetStaticMesh(PadlockUnlocked);
	EntranceProgress = 0.f;
	LoadingBar->SetScalarParameterValueOnMaterials(FName("Percent"), 0.f);
	LoadingBar->SetHiddenInGame(true);
	bSwitcherEnabled = true;
	SetActorTickEnabled(false);
}
// native thunk 0x14539d270, impl 0x145455840
void ATeamChangeActor::TeamClearerOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!IsLocalBodyOverlap(OtherActor, OtherComp, true))
	{
		return;
	}
	if (TeamChangeDynamicMaterial != nullptr)
	{
		TeamChangeDynamicMaterial->SetScalarParameterValue(FName("OpacityMul"), 0.f); // 0x145b87c70[22284]
	}
	TeamSwitcherMesh->SetCollisionProfileName(FName("OverlapAll"), true);
	SetActorTickEnabled(false);
	SendTeamChangeEvent(TeamChangeComp, TEXT("_TeamChangeActor_ClearerOverlap_OnServer"), Cast<AVRPawn>(OtherActor)->PlayerIndex); // pawn +0x1C22
}

// native thunk 0x14539d4d0, impl 0x145455a60
void ATeamChangeActor::TeamClearerOverlappedOnServer(int32 PlayerIndex)
{
	if (GetWorld() != nullptr && GetWorld()->GetNetMode() == NM_Client)
	{
		return;
	}
	AVRPawn* Pawn = AVRPawn::GetPlayerByID(GetWorld(), PlayerIndex); // 0x1455b26f0
	if (Pawn == nullptr || (uint8)Pawn->TeamComponent->GetPawnTeamIndex() == 0xFF) // pawn +0x1A28, 0x1453c74d0
	{
		return;
	}
	// CL 31419: the arena slot lives on the pawn's team component, which is also the ticket holder
	UA2PlayerTeamComponent* Team = Pawn->TeamComponent;
	if (Team->GameModeSlot == nullptr) // +0x138
	{
		return;
	}
	ATicketManager* Manager = Team->GameModeSlot->TicketManager; // slot +0x438
	if (Manager != nullptr && Manager->HandleClearTeam(TScriptInterface<ITicketHolder>(Team), true, false, false, true)) // 0x1447c5bb0
	{
		Team->SlotID = FString(); // +0x198
		MARK_PROPERTY_DIRTY_FROM_NAME(UA2PlayerTeamComponent, SlotID, Team); // rep index 4
		Team->GameModeSlot = nullptr;
		MARK_PROPERTY_DIRTY_FROM_NAME(UA2PlayerTeamComponent, GameModeSlot, Team); // rep index 2
	}
}

// native thunk 0x14539d560
void ATeamChangeActor::TeamSwitcherEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{

	// impl 0x145455ed0 (CL 31419): what is left is a discarded IsLocallyControlled (vtable +0x7D8) on an overlapping pawn
	if (OtherActor != nullptr)
	{
		if (AVRPawn* Pawn = Cast<AVRPawn>(OtherActor))
		{
			Pawn->IsLocallyControlled();
		}
	}
}

// native thunk 0x14539d6c0, impl 0x145455f20
void ATeamChangeActor::TeamSwitcherOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!bSwitcherEnabled || !IsLocalBodyOverlap(OtherActor, OtherComp, false))
	{
		return;
	}
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	SavedPawn = Pawn; // +0x2C8
	SendTeamChangeEvent(TeamChangeComp, TEXT("_TeamChangeActor_SwitcherOverlap_OnServer"), Pawn->PlayerIndex);
}

// native thunk 0x14539d920, impl 0x145456110
void ATeamChangeActor::TeamSwitcherOverlappedOnServer(int32 PlayerIndex)
{
	if (GetWorld() != nullptr && GetWorld()->GetNetMode() == NM_Client)
	{
		return;
	}
	AVRPawn* Pawn = AVRPawn::GetPlayerByID(GetWorld(), PlayerIndex); // 0x1455b26f0
	if (Pawn == nullptr)
	{
		return;
	}
	// CL 31419: ticket holder, arena sign-up flag, slot and slot ID all live on the pawn's team component (+0x1A28);
	// TeamChangeComp is no longer null-checked
	const int8 PawnTeam = Pawn->TeamComponent->GetPawnTeamIndex(); // 0x1453c74d0
	const int32 Team = TeamChangeComp->TeamIndex; // +0x524
	if (PawnTeam == Team)
	{
		return;
	}
	ATicketManager* Manager = TeamChangeComp->TicketManager; // +0x508
	if (Manager == nullptr)
	{
		return;
	}
	const bool bGiven = (Manager->bUsingArenaSignUp || Pawn->TeamComponent->bArenaSignUpAlertReceived) // TM +0x300, team +0x148
		? Manager->CheckTicket(TScriptInterface<ITicketHolder>(Pawn->TeamComponent), Team, false, false) // 0x1447b1f80
		: Manager->GiveAndCheckTicket(TScriptInterface<ITicketHolder>(Pawn->TeamComponent), Team, false, false);
	AModuleSlot* Slot = Cast<AModuleSlot>(GetOwner()); // +0x148
	if (Slot == nullptr)
	{
		return;
	}
	UA2PlayerTeamComponent* TeamComp = Pawn->TeamComponent;
	if (bGiven)
	{
		TeamComp->SlotID = Slot->SlotID; // +0x198 = slot +0x390
		MARK_PROPERTY_DIRTY_FROM_NAME(UA2PlayerTeamComponent, SlotID, TeamComp); // rep index 4
		TeamComp->GameModeSlot = Slot; // +0x138
		MARK_PROPERTY_DIRTY_FROM_NAME(UA2PlayerTeamComponent, GameModeSlot, TeamComp); // rep index 2
	}
	else
	{
		TeamComp->Client_TicketCheckFailure((int8)TeamChangeComp->TeamIndex, Slot->SlotID, Slot); // RPC caller 0x14532c730
	}
}


// ITeamChangeActorInterface slot 2: 0x14126a410 (COMDAT-folded `mov rax,[rcx+0x70]`; the I-side sits at +0x2A0, so +0x310)
UPrimitiveComponent* ATeamChangeActor::GetTeamChangeOverlapComponent()
{
	return TeamSwitcherMesh;
}
// ITeamChangeActorInterface slot 3: 0x14539ae70 (TeamChangeComp +0x318; null -> null, else GetInterfaceAddress 0x14138fc60 with
// UTeamChangeComponentInterface::StaticClass 0x14472cee0). Cast<> UObject->interface is exactly that runtime GetInterfaceAddress call.
ITeamChangeComponentInterface* ATeamChangeActor::GetTeamChangeComponentInterface()
{
	return Cast<ITeamChangeComponentInterface>(TeamChangeComp);
}
