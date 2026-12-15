// @wip ctor done; BeginPlay 0x145525bf0, EndPlay 0x1450d22f0, Tick 0x1454cd300[22284] not reconstructed yet
// TODO(ida31419 0x14551f820): owned function CHANGED since CL 22284 (0x145496b70); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14549e4d0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145525bf0): owned function CHANGED since CL 22284 (0x1454a14a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c7350); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454cc8a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1454cd300); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: ctor 0x14551f820 done 1:1 (mc #47): ticks, not replicated; "EntityRenderer" (UA2EntityRenderer) and "RootComponent"
// NOTE:   (USceneComponent) are created (ANSI names), RootComponent assigned directly (no SetRootComponent call), no mobility set.
// NOTE: Left: BeginPlay 0x145525bf0, EndPlay 0x1450d22f0, Tick 0x1454cd300[22284] (overrides.json).
#include "ASpectatorRenderer.h"
#include "UA2EntityRenderer.h"
#include "Components/SceneComponent.h"
#include "Components/TextRenderComponent.h"
#include "UAxTextRenderComponent.h"
#include "A2ForkHidden.h"
#include "ASpectatorCameraManagerPawn.h"
#include "UA2Entity.h"
#include "USpectatorManager.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"

// shipping 0x14551f820 (ictor 0x14539a4d0). Default ctor: AActor::AActor() 0x1434e0cc0 is called with `this` only.
ASpectatorRenderer::ASpectatorRenderer()
{
	PrimaryActorTick.bCanEverTick = true; // +0x3A |= 0x02
	bReplicates = false;                  // +0x63 &= ~0x08
	// bIsLocalPlayer (+0x2C0 = 0) and CurrentName (+0x2C8/+0x2D0 = 0) are the member defaults.

	EntityRenderer = CreateDefaultSubobject<UA2EntityRenderer>("EntityRenderer"); // FName(ANSI) 0x141149d20, CDSO 0x1412e33d0
	RootSceneComponent = CreateDefaultSubobject<USceneComponent>("RootComponent");
	RootComponent = RootSceneComponent; // direct store to +0x1A8
}

// CL 31419 0x145523d40 (0x14549e4d0[22284]): the compressed rotation is decoded (0x145370bd0) and turned into a rotator (0x1410896e0).
void ASpectatorRenderer::SetSpectatorTransform(const FReplicatedTransformData& Data)
{
	SetActorLocationAndRotation(Data.position, FRotator(Data.rotation.ToQuat()), false, nullptr, ETeleportType::None); // 0x14350ce60
}

// CL 31419 0x145525bf0
void ASpectatorRenderer::BeginPlay()
{
	Super::BeginPlay(); // 0x1434e8890

	if (EntityRenderer->entity != nullptr) // +0x2C0 -> +0xA8 (EntityRenderer not null-checked)
	{
		SetOwner(EntityRenderer->entity->GetOwner()); // vtable +0x370; entity OwnerPrivate +0x98
		if (ASpectatorCameraManagerPawn* Pawn = Cast<ASpectatorCameraManagerPawn>(EntityRenderer->entity->GetOwner()))
		{
			SpectatorPawn = Pawn; // +0x2A0
		}
		GetWorld();
		if (SpectatorPawn != nullptr)
		{
			const ENetMode NetMode = SpectatorPawn->GetNetMode(); // 0x1434fdb90
			bIsLocalPlayer = NetMode == NM_Standalone
				|| (NetMode == NM_Client && SpectatorPawn->GetLocalRole() == ROLE_AutonomousProxy) // +0x160
				|| SpectatorPawn->IsLocallyControlled(); // vtable +0x7D8
		}
		else
		{
			bIsLocalPlayer = false;
		}
	}

	if (!bIsLocalPlayer)
	{
		TArray<UStaticMeshComponent*> StaticMeshes; // TInlineAllocator-sized stack array in shipping (capacity 0x18)
		GetComponents<UStaticMeshComponent>(StaticMeshes);
		for (UStaticMeshComponent* Mesh : StaticMeshes)
		{
			if (Mesh != nullptr)
			{
				Mesh->SetGenerateOverlapEvents(false); // 0x143796f90
			}
		}
		if (IsValid(NametagComponent))
		{
			NametagComponent->RenderCullDistanceInMeters = 10.f; // +0x570
		}
	}
	else if (IsValid(NametagComponent))
	{
		NametagComponent->Deactivate();       // vtable +0x2C8
		NametagComponent->SetHiddenInGame(true); // 0x1437dd010 (DirtyOnly)
		NametagComponent->DetachFromComponent(FDetachmentTransformRules::KeepRelativeTransform); // vtable +0x4C8, rules 0x149653b0c
	}

	USpectatorManager* SpectatorManager = GetWorld()->GetSubsystem<USpectatorManager>(); // 0x14551e220 (not null-checked below)
	SetSpectatorVisible(!bIsLocalPlayer && !SpectatorManager->bHideSpectators); // 0x14554d430 inlined; +0x40
	// 0x14551d170: weak lambda (vtable 0x14867da80, body 0x14552c030) on the manager's +0x48 multicast.
	SpectatorManager->OnHideSpectatorsChanged.AddWeakLambda(this, [this]()
	{
		if (GetWorld() == nullptr)
		{
			return;
		}
		USpectatorManager* Manager = GetWorld()->GetSubsystem<USpectatorManager>();
		if (IsValid(Manager))
		{
			SetSpectatorVisible(!bIsLocalPlayer && !Manager->bHideSpectators);
		}
	});
}

// CL 31419 0x14554d430
void ASpectatorRenderer::SetSpectatorVisible(bool bVisible)
{
	if (IsValid(RootComponent)) // +0x1B0
	{
		RootComponent->SetVisibility(bVisible, true); // 0x1437e13f0 (Propagate)
	}
	if (IsValid(NametagComponent))
	{
		A2Fork::SetComponentHiddenBit(NametagComponent, 0x40, !bVisible, false); // 0x1437dca40
	}
}

// CL 31419 0x14554da10 (0x1454c7350[22284]; also inlined in ASpectatorCameraManagerPawn::Tick)
void ASpectatorRenderer::SetSpectatorName(const FString& Name)
{
	if (NametagComponent != nullptr && !bIsLocalPlayer && Name != CurrentName) // +0x2B8 / +0x2C8 / +0x2D0
	{
		NametagComponent->SetText(FText::FromString(Name)); // 0x141060460 / 0x14381d5f0
		CurrentName = Name;
	}
}
