// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145590430): owned function CHANGED since CL 22284 (0x1454cc5b0); re-reconstruct from the 31419 binary
// NOTE: done: ctor 0x14555d240, BeginPlay 0x145563560, Tick 0x145590430, OnRep_TransitHandles (empty in shipping), GetLifetimeReplicatedProps.
// NOTE: the root component's name is the TU-static FName global 0x149d7c8d0 = "TransitHandleGrabbableComponent" (shared with the
// NOTE:   AAxTransitHandle ctor in the same unity TU).
// NOTE: net-mode checks: the binary tests InternalGetNetMode()==Standalone (handle spawning) and ==Client||==Standalone (ISM).
// NOTE:   AActor::IsNetMode(NM_DedicatedServer) is compile-time false in the client build, so the server branch is written as
// NOTE:   IsNetMode(NM_DedicatedServer) || IsNetMode(NM_Standalone) (the dedicated half is not visible in this binary).
// NOTE: findings: 0x149653b00 = FAttachmentTransformRules::KeepWorldTransform; ISM +0x6A0 = NumCustomDataFloats.
#include "AAxTransitRailing.h"
#include "AAxTransitHandle.h"
#include "Components/BoxComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Net/UnrealNetwork.h"

namespace
{
	const FName TransitRootComponentName(TEXT("TransitRailingRootComponent")); // global 0x149d7c8e0 NAME_TransitRailingRootComponent (static init 0x140f0b700[22284])
}

// ctor 0x14555d240
AAxTransitRailing::AAxTransitRailing(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TransitRootComponentName);
	TransitHandles.SetNum(NumHandlesToCreate); // NumHandlesToCreate is still 0 here; the binary inlines it as SetNum(0)

	bReplicates = true;
}

// vtable slot 62, shipping 0x14556e870
void AAxTransitRailing::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AAxTransitRailing, TransitHandles);
}

// slot 114, 0x145563560
void AAxTransitRailing::BeginPlay()
{
	Super::BeginPlay();

	if (!HandleMesh)
	{
		return;
	}

	TransitHandles.Reserve(NumHandlesToCreate);

	if (IsNetMode(NM_DedicatedServer) || IsNetMode(NM_Standalone))
	{
		for (int32 i = 0; i < NumHandlesToCreate; ++i)
		{
			AAxTransitHandle* Handle = GetWorld()->SpawnActor<AAxTransitHandle>(AAxTransitHandle::StaticClass(), FActorSpawnParameters());
			Handle->SetActorTransform(GetActorTransform());

			const FBox MeshBounds = HandleMesh->GetBoundingBox();
			if (Handle->CollisionComponent)
			{
				Handle->CollisionComponent->SetBoxExtent(MeshBounds.GetExtent());
			}

			TransitHandles.Add(Handle);
		}
	}

	if (IsNetMode(NM_Client) || IsNetMode(NM_Standalone))
	{
		static const FName ISMBaseName(TEXT("TransitRailing_ISM_"));
		const FName ISMName = MakeUniqueObjectName(this, AAxTransitRailing::StaticClass(), ISMBaseName);

		ISMComponent = NewObject<UInstancedStaticMeshComponent>(this, UInstancedStaticMeshComponent::StaticClass(), ISMName);
		ISMComponent->RegisterComponent();
		ISMComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepWorldTransform);
		ISMComponent->NumCustomDataFloats = 0;
		ISMComponent->SetStaticMesh(HandleMesh);

		const int32 NumMaterials = ISMComponent->GetNumMaterials();
		for (int32 i = 0; i < FMath::Min(NumMaterials, HandleMeshMaterialOverrides.Num()); ++i)
		{
			ISMComponent->SetMaterial(i, HandleMeshMaterialOverrides[i]);
		}

		ISMComponent->SetHiddenInGame(false, true);
	}
}

// slot 158, 0x145590430
void AAxTransitRailing::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (ISMComponent)
	{
		ISMComponent->ClearInstances();
		ISMComponent->PreAllocateInstancesMemory(TransitHandles.Num());

		for (AAxTransitHandle* Handle : TransitHandles)
		{
			if (Handle)
			{
				const FTransform HandleTransform = Handle->GetActorTransform();
				if (HandleTransform.IsValid())
				{
					ISMComponent->AddInstance(HandleTransform, false);
				}
			}
		}
	}
}

// native thunk 0x14531db40 (body is empty in shipping)
void AAxTransitRailing::OnRep_TransitHandles()
{
}
