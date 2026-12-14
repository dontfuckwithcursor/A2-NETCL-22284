// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453db840); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453dbfd0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453e7470); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453e7648); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453eacd0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145482220): cited-game function CHANGED since CL 22284 (0x1453f33a0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454824b0): cited-game function CHANGED since CL 22284 (0x1453f3780); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145492c70): cited-game function CHANGED since CL 22284 (0x145404900); re-reconstruct from the 31419 binary
// NOTE: Original source: A2\Source\A2\Private\GeneralComponents\A2GameObjectSceneManagerComponent.cpp (log record 0x148665968, line 567).
// NOTE: CL 31419 done from the disassembly: TickComponent 0x14548a1f0 (+ ParallelFor body 0x1454696b0), UpdateRendererInstanceCounts 0x14546feb0.
// NOTE: Done: RegisterGameObjectNoManager (0x1454824b0), UnregisterGameObjectNoManager (0x145492c70).
// NOTE: (mc #60) Done: ctor 0x145465ec0, BeginPlay 0x144752a70 (Super only), EndPlay 0x145477040, TickComponent 0x14548a1f0
// NOTE:   (vtable 0x14853af88 slot 121; 0x14853acd0 + 208*8 in the brief is the same entry counted from the renderer's vtable),
// NOTE:   RegisterGameObject 0x145482220 (+ renderer predicate 0x145468ad0), UnregisterGameObject 0x145492b80,
// NOTE:   EnsureActorForRendering 0x14547c280, CreateRenderer 0x1453e7470[22284], UpdateRendererInstanceCounts 0x1453e15e0[22284],
// NOTE:   the two console variables (static initializers 0x140f17190 / 0x140f17290).
// NOTE: Findings: 0x1453db840[22284] = UA2BatchableStaticMeshComponent batch matrix (see UA2SceneGameObject.cpp); 0x1453eacd0[22284] =
// NOTE:   UA2SceneGameObject::GetInstanceTransform; 0x1437e21e0 = USceneComponent::SetWorldTransform; 0x143713e90 = RegisterComponent;
// NOTE:   0x143717ce0 = SetCanEverAffectNavigation; 0x14350db00 = AActor::SetActorTransform; 0x1437ae800 = NewObject<USceneComponent>;
// NOTE:   0x143f0d6e0 = UStaticMesh::GetNumLODs; 0x143f0d740 / 0x143f0d7e0 = FStaticMeshLODResources::GetNumTriangles / GetNumVertices.
// NOTE: LightingScale (ISM +0x584) is written only when GameObjectScene is not empty and a2.rendering.GameObjectSceneFreezeRendering is 0.
// NOTE: The two inline USceneComponent::bWantsOnUpdateTransform clears (protected bitfield) go through FSceneComponentAccess below;
// NOTE:   the batchable matrix is A2GetBatchableStaticMeshMatrix 0x1453db840[22284].
#include "UA2GameObjectSceneManagerComponent.h"
#include "AAxGameState.h"
#include "UA2BatchableStaticMeshComponent.h"
#include "UA2CharacterLightingSettings.h"
#include "UA2CosmeticInterface.h"
#include "UA2CosmeticLoadout.h"
#include "UA2GameInstance.h"
#include "UA2InstancedStaticMeshComponent.h"
#include "UA2SceneGameObject.h"
#include "UA2SceneGameObjectRenderer.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "HAL/IConsoleManager.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "StaticMeshResources.h"
#include "UObject/Package.h"
#include "Async/ParallelFor.h"

namespace
{
	// USceneComponent::bWantsOnUpdateTransform is protected in UE 5.4; shipping clears the bit inline. Access through a derived type
	// (never instantiated) is the only way to write a protected bitfield of another object.
	struct FSceneComponentAccess : public USceneComponent
	{
		static void ClearWantsOnUpdateTransform(USceneComponent* Component)
		{
			static_cast<FSceneComponentAccess*>(Component)->bWantsOnUpdateTransform = false;
		}
	};
}

static bool GGameObjectSceneEnableRendering = true; // shipping byte_1495DF4E8 (static init 0x140f17190)
static FAutoConsoleVariableRef CVarGameObjectSceneEnableRendering(
	TEXT("a2.rendering.GameObjectSceneEnableRendering"),
	GGameObjectSceneEnableRendering,
	TEXT("Toggles gameobject scene rendering."),
	ECVF_Default);

static bool GGameObjectSceneFreezeRendering = false; // shipping byte_149C5C650 (static init 0x140f17290)
static FAutoConsoleVariableRef CVarGameObjectSceneFreezeRendering(
	TEXT("a2.rendering.GameObjectSceneFreezeRendering"),
	GGameObjectSceneFreezeRendering,
	TEXT("Freezes game object scene rendering."),
	ECVF_Default);

namespace
{
	// 12-byte element of TickComponent's visible list.
	// CL 31419: 8 bytes (the 22284 +0x8 float is gone); filled by the ParallelFor visibility pass through an atomic slot counter.
	struct FGameObjectSceneVisibleEntry
	{
		int32 GameObjectIndex;  // +0x0 index into GameObjectScene
		int32 LOD;              // +0x4 always 0
	};
}

// 0x145465ec0
UA2GameObjectSceneManagerComponent::UA2GameObjectSceneManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;           // +0x42 |= 2
	bEnableGameObjectScene = true;                      // +0xE8 = 1
	PrimaryComponentTick.TickGroup = TG_PostUpdateWork; // +0x40 = 5
	ActorForRendering = nullptr;
	SceneGameObjectRenderers.Reserve(8);                // 0x140fc5c50 when Max < 8
}

// 0x144752a70: tail jump to UActorComponent::BeginPlay (shared ICF thunk).
void UA2GameObjectSceneManagerComponent::BeginPlay()
{
	Super::BeginPlay();
}

// 0x145477040 (shared with UA2CharacterSceneManagerComponent::EndPlay: both clear the +0xB8 array)
void UA2GameObjectSceneManagerComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason); // 0x143705b30
	SceneGameObjectRenderers.Empty();
}

// 0x14548a1f0 (CL 31419, from the disassembly). The visibility pass moved into a ParallelFor (0x140fccda0, "ParallelFor Task") over
// dword_148665960 (= 2) chunks; the per-chunk body is 0x1454696b0 (thunk 0x145470530). Frame totals, LOD stats and the visible-slot
// counter are updated with lock-prefixed adds; objects whose owner or mesh is gone are counted there and removed after the instance pass.
void UA2GameObjectSceneManagerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction); // 0x14371c670

	if (GameObjectScene.Num() == 0 || GGameObjectSceneFreezeRendering == true)
	{
		return;
	}

	// The game instance holds the view origin and frustum (0x14543fc30); shipping does not null-check it.
	UWorld* World = GetWorld();
	UA2GameInstance* GameInstance = World ? World->GetGameInstance<UA2GameInstance>() : nullptr;

	int32 MaxLODs = 0;
	for (UA2SceneGameObjectRenderer* Renderer : SceneGameObjectRenderers)
	{
		MaxLODs = FMath::Max(Renderer->LODStats.Num(), MaxLODs);
		for (FCharacterSceneLODStats& Stat : Renderer->LODStats) // inlined reset: +0x8/+0xC stay
		{
			Stat.NumInstances = 0;
			Stat.Unknown04 = 0;
			Stat.BudgetedTriangles = 0;
			Stat.BudgetedVertices = 0;
			Stat.DesiredTriangles = 0;
			Stat.DesiredVertices = 0;
		}
	}

	TArray<FCharacterSceneLODStats> FrameTotals;
	FrameTotals.AddZeroed(MaxLODs);
	for (FCharacterSceneLODStats& Stat : FrameTotals)
	{
		Stat.NumInstances = 0;
		Stat.Unknown04 = 0;
		Stat.BudgetedTriangles = 0;
		Stat.BudgetedVertices = 0;
		Stat.DesiredTriangles = 0;
		Stat.DesiredVertices = 0;
	}

	TArray<FGameObjectSceneVisibleEntry> VisibleEntries;
	VisibleEntries.SetNumUninitialized(GameObjectScene.Num()); // Num = scene count, then 0x14113fa30
	int32 NumVisible = 0;
	int32 NumToRemove = 0;
	const FVector ViewOrigin = GameInstance->ViewOrigin; // 0x1436195c0
	const bool bFrustumCull = true; // captured constant (+0x48 of the lambda captures)
	const int32 NumChunks = 2;      // dword_148665960
	const int32 ChunkSize = (GameObjectScene.Num() - 1 + NumChunks) / NumChunks;

	ParallelFor(NumChunks, [this, ChunkSize, &VisibleEntries, &NumVisible, &NumToRemove, GameInstance, ViewOrigin, bFrustumCull, &FrameTotals](int32 ChunkIndex)
	{
		for (int32 Index = ChunkIndex * ChunkSize; Index < (ChunkIndex + 1) * ChunkSize && Index < GameObjectScene.Num(); ++Index)
		{
			UA2SceneGameObject* GameObject = GameObjectScene[Index];
			GameObject->bVisibleThisFrame = false;
			if (GameObject->Owner.Get() == nullptr || GameObject->Mesh.Get() == nullptr)
			{
				FPlatformAtomics::InterlockedIncrement(&NumToRemove);
				continue;
			}

			FVector Location;
			if (UA2BatchableStaticMeshComponent* Batchable = Cast<UA2BatchableStaticMeshComponent>(GameObject->Mesh.Get()))
			{
				const FMatrix Matrix = A2GetBatchableStaticMeshMatrix(Batchable); // 0x14546a8d0
				Location = FVector(FVector3f(Matrix.GetOrigin()));              // cvtpd2ps / cvtps2pd round trip
			}
			else
			{
				Location = GameObject->Mesh.Get()->GetComponentLocation(); // ComponentToWorld translation (+0x200)
			}

			UA2SceneGameObjectRenderer* Renderer = GameObject->Renderer;
			Renderer->StaticMesh.Get(); // shipping calls FWeakObjectPtr::Get here and discards the result
			const double DeltaY = ViewOrigin.Y - Location.Y;
			const double DeltaX = ViewOrigin.X - Location.X;
			const double DeltaZ = ViewOrigin.Z - Location.Z;
			const float DistanceSquared = (float)(DeltaY * DeltaY + DeltaX * DeltaX + DeltaZ * DeltaZ);
			UStaticMeshComponent* MeshA = GameObject->Mesh.Get();
			UStaticMeshComponent* MeshB = GameObject->Mesh.Get();
			const float MaxDrawDistanceSquared = MeshB->CachedMaxDrawDistance * MeshA->CachedMaxDrawDistance; // +0x260
			if (MaxDrawDistanceSquared > 0.0001f && DistanceSquared > MaxDrawDistanceSquared)
			{
				continue;
			}
			// CL 31419: batch-hidden batchable components are skipped.
			UA2BatchableStaticMeshComponent* BatchableForHidden = Cast<UA2BatchableStaticMeshComponent>(GameObject->Mesh.Get());
			if (BatchableForHidden && BatchableForHidden->bBatchHidden) // +0x614
			{
				continue;
			}
			if (GameObject->Owner.Get()->IsHidden()) // +0x64 bit 7
			{
				continue;
			}

			UA2BatchableStaticMeshComponent* BatchableForScale = Cast<UA2BatchableStaticMeshComponent>(GameObject->Mesh.Get());
			const FVector Scale = BatchableForScale ? BatchableForScale->GetComponentScale() : GameObject->Mesh.Get()->GetComponentScale(); // +0x220
			const float Radius = (float)Scale.GetMax() * Renderer->BoundsRadius; // +0x80
			if (!GameInstance->IsSphereInViewFrustum(Location, Radius) && bFrustumCull) // 0x1454433a0
			{
				continue;
			}

			GameObject->bVisibleThisFrame = true;
			const int32 NumTriangles = Renderer->LODStats[0].NumTriangles;
			const int32 NumVertices = Renderer->LODStats[0].NumVertices;
			FPlatformAtomics::InterlockedAdd(&FrameTotals[0].BudgetedTriangles, NumTriangles);
			FPlatformAtomics::InterlockedAdd(&FrameTotals[0].BudgetedVertices, NumVertices);
			FPlatformAtomics::InterlockedIncrement(&FrameTotals[0].NumInstances);
			FPlatformAtomics::InterlockedIncrement(&Renderer->LODStats[0].NumInstances);
			const int32 Slot = FPlatformAtomics::InterlockedAdd(&NumVisible, 1); // lock xadd: the previous value
			VisibleEntries.GetData()[Slot].GameObjectIndex = Index;
			VisibleEntries.GetData()[Slot].LOD = 0;
		}
	});

	if (!GGameObjectSceneEnableRendering)
	{
		VisibleEntries.Empty(); // NumVisible is not reset (shipping)
	}

	UpdateRendererInstanceCounts(); // 0x14546feb0

	for (int32 VisibleIndex = 0; VisibleIndex < NumVisible; ++VisibleIndex)
	{
		const FGameObjectSceneVisibleEntry& Visible = VisibleEntries.GetData()[VisibleIndex];
		UA2SceneGameObject* GameObject = GameObjectScene[Visible.GameObjectIndex];
		UA2SceneGameObjectRenderer* Renderer = GameObject->Renderer;
		if (GameObject->bVisibleThisFrame != true || GameObject->Owner.Get() == nullptr)
		{
			continue;
		}

		const int32 LOD = Visible.LOD;
		FA2InstancedStaticMeshInstance* Instance = Renderer->ISMComponent->GetInstance(LOD, Renderer->InstanceCountPerLOD[LOD]); // 0x144ae1c20
		if (Instance == nullptr)
		{
			continue;
		}

		// Transposed 3x4: each row is one matrix column, translation in the 4th float.
		const FMatrix44f Matrix = GameObject->GetInstanceTransform(); // 0x145479510
		float* Transform = Instance->Transform;
		Transform[0] = Matrix.M[0][0];
		Transform[1] = Matrix.M[1][0];
		Transform[2] = Matrix.M[2][0];
		Transform[3] = Matrix.M[3][0];
		Transform[4] = Matrix.M[0][1];
		Transform[5] = Matrix.M[1][1];
		Transform[6] = Matrix.M[2][1];
		Transform[7] = Matrix.M[3][1];
		Transform[8] = Matrix.M[0][2];
		Transform[9] = Matrix.M[1][2];
		Transform[10] = Matrix.M[2][2];
		Transform[11] = Matrix.M[3][2];

		if (Renderer->bHasCosmetic)
		{
			if (UA2CosmeticLoadout* Loadout = GameObject->CosmeticLoadout.Get())
			{
				// Same eight-vector block as UA2CharacterSceneManagerComponent::TickComponent (0x144ae3940 per vector), except vector 3:
				// shipping overrides W of one Color3 fetch with BadgeTextureIndex, then passes a second, untouched Color3 fetch.
				FVector4f Vector0 = Loadout->GetMaterialVector4Parameter(EA2CosmeticMaterialVec4Param::BaseColor);
				Vector0.W = Loadout->GetMaterialScalarParameter(EA2CosmeticMaterialScalarParam::BaseColorTextureIndex);
				Instance->SetCustomData(0, Vector0);
				FVector4f Vector1 = Loadout->GetMaterialVector4Parameter(EA2CosmeticMaterialVec4Param::Color1);
				Vector1.W = Loadout->GetMaterialScalarParameter(EA2CosmeticMaterialScalarParam::PatternTextureIndex);
				Instance->SetCustomData(1, Vector1);
				FVector4f Vector2 = Loadout->GetMaterialVector4Parameter(EA2CosmeticMaterialVec4Param::Color2);
				Vector2.W = Loadout->GetMaterialScalarParameter(EA2CosmeticMaterialScalarParam::EyesTextureIndex);
				Instance->SetCustomData(2, Vector2);
				FVector4f Vector3Discarded = Loadout->GetMaterialVector4Parameter(EA2CosmeticMaterialVec4Param::Color3);
				Vector3Discarded.W = Loadout->GetMaterialScalarParameter(EA2CosmeticMaterialScalarParam::BadgeTextureIndex);
				Instance->SetCustomData(3, Loadout->GetMaterialVector4Parameter(EA2CosmeticMaterialVec4Param::Color3));
				FVector4f Vector4 = Loadout->GetMaterialVector4Parameter(EA2CosmeticMaterialVec4Param::Emissive);
				Vector4.W = Loadout->GetMaterialScalarParameter(EA2CosmeticMaterialScalarParam::DynamicEmissiveValue);
				Instance->SetCustomData(4, Vector4);
				const FVector2D UVOffsets0 = Loadout->GetMaterialVector2Parameter(EA2CosmeticMaterialVec2Param::UVOffsets0);
				const FVector2D PlayerId = Loadout->GetMaterialVector2Parameter(EA2CosmeticMaterialVec2Param::PlayerId);
				Instance->SetCustomData(5, FVector4f((float)UVOffsets0.X, (float)UVOffsets0.Y, (float)PlayerId.X, (float)PlayerId.Y));
				Instance->SetCustomData(6, FVector4f(0.f, 0.f, 0.f, Loadout->GetMaterialScalarParameter(EA2CosmeticMaterialScalarParam::BlinkValue)));
				Instance->SetCustomData(7, FVector4f(0.f, 0.f, 0.f, Loadout->GetMaterialScalarParameter(EA2CosmeticMaterialScalarParam::FadeValue)));
			}
		}
		++Renderer->InstanceCountPerLOD[LOD];
	}

	// The only shipping writer of UA2InstancedStaticMeshComponent::LightingScale (+0x594).
	const float CharacterLightingScale = GetDefault<UA2CharacterLightingSettings>()->CharacterLightingScale; // +0x38
	for (UA2SceneGameObjectRenderer* Renderer : SceneGameObjectRenderers)
	{
		Renderer->ISMComponent->LightingScale = Renderer->bIsBatchable ? CharacterLightingScale : 1.0f;
		Renderer->ISMComponent->FlushInstanceData(); // 0x144ae0830
	}

	if (NumToRemove > 0)
	{
		for (int32 Index = 0; Index < GameObjectScene.Num(); ++Index)
		{
			UA2SceneGameObject* GameObject = GameObjectScene[Index];
			if (GameObject->Owner.Get() == nullptr || GameObject->Mesh.Get() == nullptr)
			{
				GameObjectScene.RemoveAtSwap(Index); // memmove 0x147269fd9 + shrink 0x140fc5bc0
				--Index;
			}
		}
	}
}

// 0x14546feb0
void UA2GameObjectSceneManagerComponent::UpdateRendererInstanceCounts()
{
	for (UA2SceneGameObjectRenderer* Renderer : SceneGameObjectRenderers)
	{
		const int32 NumLODs = Renderer->LODStats.Num();
		TArray<int32> InstanceCounts;
		InstanceCounts.AddZeroed(NumLODs);
		if (GGameObjectSceneEnableRendering == true)
		{
			for (int32 LODIndex = 0; LODIndex < NumLODs; ++LODIndex)
			{
				InstanceCounts[LODIndex] = Renderer->LODStats[LODIndex].NumInstances;
			}
		}
		Renderer->InstanceCountPerLOD.SetNumZeroed(0, EAllowShrinking::No);
		Renderer->InstanceCountPerLOD.AddZeroed(NumLODs);
		Renderer->ISMComponent->SetInstanceCounts(InstanceCounts); // 0x144ade830
	}
}

// 0x14547c280
void UA2GameObjectSceneManagerComponent::EnsureActorForRendering()
{
	if (ActorForRendering != nullptr)
	{
		return;
	}

	const FName Tag(TEXT("CharacterLightingLocation"));
	TArray<AActor*> TaggedActors;
	UGameplayStatics::GetAllActorsOfClassWithTag(GetWorld(), AActor::StaticClass(), Tag, TaggedActors); // 0x14390a2e0
	if (TaggedActors.Num() != 0)
	{
		ActorForRendering = TaggedActors[0];
		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("A2 WARNING: No actor with tag 'CharacterLightingLocation'. Defaulting to the character lighting location set in the A2 Game State blueprint."));
	FActorSpawnParameters SpawnParams; // 0x144016810
	SpawnParams.Owner = GetOwner();
	const FTransform SpawnTransform(FRotator::ZeroRotator, ActorForRenderingLocation);
	ActorForRendering = GetWorld()->SpawnActor(AActor::StaticClass(), &SpawnTransform, SpawnParams); // 0x143aaa9a0

	USceneComponent* Root = NewObject<USceneComponent>(ActorForRendering, FName(TEXT("A2 Game Object Scene Component - Root"))); // 0x1437ae800
	Root->RegisterComponent();                     // 0x143713e90
	Root->SetWorldTransform(FTransform::Identity); // 0x1437e21e0
	FSceneComponentAccess::ClearWantsOnUpdateTransform(Root); // 0x1453ed942[22284]: +0x192 &= ~0x08 (inline)
	Root->bNavigationRelevant = false;             // +0x92 &= ~0x20
	Root->SetCanEverAffectNavigation(false);       // 0x143717ce0
	ActorForRendering->SetRootComponent(Root);     // 0x143510cc0
	ActorForRendering->SetActorTransform(SpawnTransform); // 0x14350db00
}

// 0x1453e7470[22284]
UA2SceneGameObjectRenderer* UA2GameObjectSceneManagerComponent::CreateRenderer(UStaticMeshComponent* A2StaticMeshComponent, bool bHasCosmetic, bool bIsBatchable)
{
	UStaticMesh* StaticMesh = A2StaticMeshComponent->GetStaticMesh();
	if (StaticMesh == nullptr)
	{
		return nullptr;
	}
	const int32 NumLODs = StaticMesh->GetNumLODs(); // 0x143f0d6e0
	if (NumLODs == 0)
	{
		return nullptr;
	}

	EnsureActorForRendering(); // 0x14547c280

	const FName ComponentName(*FString::Printf(TEXT("Instanced Static Mesh Component - %s"),
		*MakeUniqueObjectName(this, UA2InstancedStaticMeshComponent::StaticClass(), FName(NAME_Package)).ToString())); // 0x141394580
	UA2InstancedStaticMeshComponent* ISMComponent = NewObject<UA2InstancedStaticMeshComponent>(ActorForRendering, ComponentName);
	ISMComponent->RegisterComponent();                     // 0x143713e90
	ISMComponent->SetWorldTransform(FTransform::Identity); // 0x1437e21e0
	FSceneComponentAccess::ClearWantsOnUpdateTransform(ISMComponent); // 0x1453e7648[22284]: +0x192 &= ~0x08 (inline)
	ISMComponent->bNavigationRelevant = false;             // +0x92 &= ~0x20
	ISMComponent->SetCanEverAffectNavigation(false);       // 0x143717ce0
	ISMComponent->SetGenerateOverlapEvents(false);         // 0x143796f90
	ISMComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision); // vtable +0x730
	ISMComponent->AttachToComponent(ActorForRendering->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform); // vtable +0x4B8
	ISMComponent->InitFromStaticMeshComponent(A2StaticMeshComponent, bHasCosmetic); // 0x1451f00d0[22284]

	UMaterialInterface* Material = A2StaticMeshComponent->GetStaticMesh()->GetMaterial(0); // 0x143f0d3a0
	if (UMaterialInstanceDynamic* MID = Cast<UMaterialInstanceDynamic>(Material))
	{
		Material = MID->Parent;
	}

	UA2SceneGameObjectRenderer* Renderer = NewObject<UA2SceneGameObjectRenderer>(GetTransientPackage());
	Renderer->ISMComponent = ISMComponent;
	Renderer->StaticMesh = StaticMesh;
	Renderer->Material = Material;
	Renderer->SourceComponent = A2StaticMeshComponent;
	Renderer->bHasCosmetic = bHasCosmetic;
	Renderer->bIsBatchable = bIsBatchable;
	Renderer->LODStats.AddZeroed(NumLODs); // 0x1453dbfd0[22284]
	FStaticMeshRenderData* RenderData = StaticMesh->GetRenderData(); // 0x143f0e1b0
	for (int32 LODIndex = 0; LODIndex < NumLODs; ++LODIndex)
	{
		Renderer->LODStats[LODIndex].NumTriangles = RenderData->LODResources[LODIndex].GetNumTriangles(); // 0x143f0d740
		Renderer->LODStats[LODIndex].NumVertices = RenderData->LODResources[LODIndex].GetNumVertices();   // 0x143f0d7e0
	}
	const FBoxSphereBounds MeshBounds = StaticMesh->GetBounds(); // 0x143f0c420
	Renderer->Bounds = MeshBounds;
	Renderer->BoundsRadius = MeshBounds.SphereRadius;
	return Renderer;
}

// native thunk 0x14531a770
// impl 0x145482220
void UA2GameObjectSceneManagerComponent::RegisterGameObject(UStaticMeshComponent* A2StaticMeshComponent, bool bNeedsCosmetics)
{
	if (!bEnableGameObjectScene || A2StaticMeshComponent == nullptr)
	{
		return;
	}
	if (A2StaticMeshComponent->GetStaticMesh() == nullptr)
	{
		return;
	}

	AActor* Owner = A2StaticMeshComponent->GetOwner();
	for (int32 Index = 0; Index < GameObjectScene.Num(); ++Index)
	{
		UA2SceneGameObject* Existing = GameObjectScene[Index];
		if (Existing->Owner == Owner && Existing->Mesh == A2StaticMeshComponent) // 0x141e259d0
		{
			return;
		}
	}

	UA2CosmeticLoadout* Loadout = nullptr;
	bool bHasCosmetic = false;
	if (bNeedsCosmetics == true)
	{
		// The batchable component carries its own loadout; anything else asks its owner (GetInterfaceAddress 0x14138fc60).
		UObject* CosmeticSource = Cast<UA2BatchableStaticMeshComponent>(A2StaticMeshComponent) ? (UObject*)A2StaticMeshComponent : (UObject*)Owner;
		if (IA2CosmeticInterface* Cosmetic = Cast<IA2CosmeticInterface>(CosmeticSource))
		{
			Loadout = Cosmetic->GetCosmeticLoadout(); // interface vtable +0x10
			bHasCosmetic = Loadout != nullptr;
		}
	}

	UMaterialInterface* Material = A2StaticMeshComponent->GetStaticMesh()->GetMaterial(0); // 0x143f0d3a0
	if (UMaterialInstanceDynamic* MID = Cast<UMaterialInstanceDynamic>(Material))
	{
		Material = MID->Parent;
	}
	const bool bIsBatchable = Cast<UA2BatchableStaticMeshComponent>(A2StaticMeshComponent) != nullptr;

	// 0x145468ad0: the predicate captures {component, material, bHasCosmetic, bIsBatchable} by value.
	TObjectPtr<UA2SceneGameObjectRenderer>* Found = SceneGameObjectRenderers.FindByPredicate(
		[A2StaticMeshComponent, Material, bHasCosmetic, bIsBatchable](const UA2SceneGameObjectRenderer* Candidate)
		{
			UStaticMesh* ComponentMesh = A2StaticMeshComponent->GetStaticMesh();
			const bool bSameMesh = Candidate->StaticMesh.Get()->GetName() == ComponentMesh->GetName(); // FString ==, case-insensitive
			const bool bSameMaterial = Candidate->Material == Material;
			return bSameMesh && bSameMaterial && bHasCosmetic == Candidate->bHasCosmetic && bIsBatchable == Candidate->bIsBatchable;
		});

	UA2SceneGameObjectRenderer* Renderer;
	if (Found != nullptr)
	{
		Renderer = *Found;
		if (Renderer == nullptr)
		{
			return;
		}
	}
	else
	{
		Renderer = CreateRenderer(A2StaticMeshComponent, bHasCosmetic, bIsBatchable); // 0x1453e7470[22284]
		if (Renderer == nullptr)
		{
			return;
		}
		SceneGameObjectRenderers.Add(Renderer);
	}

	UA2SceneGameObject* GameObject = NewObject<UA2SceneGameObject>(GetTransientPackage());
	GameObject->Owner = Owner;
	GameObject->Mesh = A2StaticMeshComponent;
	GameObject->CosmeticLoadout = Loadout;
	GameObject->Renderer = Renderer;
	GameObject->NumLODs = Renderer->StaticMesh.Get()->GetNumLODs(); // 0x143f0d6e0
	GameObject->Unknown4C = 0;
	GameObject->bVisibleThisFrame = true;
	GameObjectScene.Add(GameObject);
	A2StaticMeshComponent->SetHiddenInGame(true); // 0x1437dd010, EVisibilityPropagation::DirtyOnly
}

// native thunk 0x14531a840
// impl 0x1454824b0
void UA2GameObjectSceneManagerComponent::RegisterGameObjectNoManager(UStaticMeshComponent* A2StaticMeshComponent, bool bNeedsCosmetics)
{
	UWorld* World = A2StaticMeshComponent->GetWorld();
	if (!World)
	{
		return;
	}
	AAxGameState* GameState = Cast<AAxGameState>(World->GetGameState());
	if (GameState && GameState->GameObjectSceneManagerComponent)
	{
		GameState->GameObjectSceneManagerComponent->RegisterGameObject(A2StaticMeshComponent, bNeedsCosmetics);
	}
}

// native thunk 0x14531aba0
// impl 0x145492b80
void UA2GameObjectSceneManagerComponent::UnregisterGameObject(UStaticMeshComponent* A2StaticMeshComponent)
{
	if (A2StaticMeshComponent == nullptr)
	{
		return;
	}
	AActor* Owner = A2StaticMeshComponent->GetOwner();
	for (int32 Index = 0; Index < GameObjectScene.Num(); ++Index)
	{
		UA2SceneGameObject* GameObject = GameObjectScene[Index];
		if (GameObject->Owner == Owner && GameObject->Mesh == A2StaticMeshComponent) // 0x141e259d0
		{
			GameObjectScene.RemoveAtSwap(Index); // shrink 0x140fc5bc0
			return;
		}
	}
}

// native thunk 0x14531ac30
// impl 0x145492c70
void UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(UStaticMeshComponent* A2StaticMeshComponent)
{
	if (!IsValid(A2StaticMeshComponent) || !A2StaticMeshComponent->GetWorld())
	{
		return;
	}
	AAxGameState* GameState = Cast<AAxGameState>(A2StaticMeshComponent->GetWorld()->GetGameState());
	if (GameState && GameState->GameObjectSceneManagerComponent)
	{
		// Shipping inlines UnregisterGameObject here (minus its null check); same owner/mesh search and RemoveAtSwap.
		GameState->GameObjectSceneManagerComponent->UnregisterGameObject(A2StaticMeshComponent);
	}
}


