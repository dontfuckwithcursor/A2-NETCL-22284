// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145370bc0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453ccb40): cited-game function CHANGED since CL 22284 (0x145378380); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453d2680); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453d72c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453da880); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453dbfd0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453e1450); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453e70f0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453e7470); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145476da0): cited-game function CHANGED since CL 22284 (0x1453e7d40); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453f2ee0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453f3260); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453f3d00); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453f4120); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453f48f0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454888c0): owned function CHANGED since CL 22284 (0x1453fa2b0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453fa555); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453fa570); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453fa59c); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453fa5a9); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453fa705); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453fa82b); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453fa838); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453fa850); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453faa20); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453faaf3); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453fb5d5); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453fb5f0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453fb604); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145404200); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454142b0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454bae20): cited-game function CHANGED since CL 22284 (0x145421cb0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145441230); re-reconstruct from the 31419 binary
// NOTE: Done: ctor (0x145465d70), BeginPlay (0x14546d420), EndPlay (0x145477040), EnableCharacterLODsNoManager (0x145476da0),
// NOTE: the five console variables this TU owns (static initializers 0x140f169a0 / 0x140f16b90 / 0x140f16c90 / 0x140f16ea0 / 0x140f173a0),
// NOTE: TickComponent (0x1454888c0) phases 1-5 (visibility, LOD selection, triangle budget, per-renderer LOD push) and
// NOTE: UpdateBucketInstanceCounts (0x1453e1450[22284]).
// NOTE: Done (IDA-verified): TickComponent phases 6-7 (per-instance writes + flush), SetInstanceCounts 0x1451ec180[22284] in
// NOTE: UpdateBucketInstanceCounts, CreateRenderBucket 0x1453e70f0[22284] and EnsureActorForRendering 0x14547c010. The bone palettes the
// NOTE: instances point at are filled by the UA2AnimationSubsystem manager tick 0x1453ccb40 (UA2AnimationSubsystem.cpp).
// NOTE: Findings: 0x14543fc30(World) = Cast<UA2GameInstance>(World->GetGameInstance()) (view origin GI+0x410, frustum GI+0x210);
// NOTE: 0x1453d2680[22284] = out-of-line IsA<APlayerRenderer>; 0x143311300 = TSoftObjectPtr<AActor>::Get; 0x145462aa0 = the visible-list
// NOTE: IntroSort (LOD descending, then distance descending); 0x145441230[22284] = APlayerRenderer::SetCharacterSceneLODs.
// NOTE: In shipping the GetMinDesiredSkeletalMeshLODLevel result is discarded (LOD stays 0 for entries without distance thresholds).
// NOTE: (mc helper #46) Done: RegisterCharacterNoManager 0x1453f3260[22284], UnregisterCharacterNoManager 0x145404200[22284], RegisterCharacter 0x1453f2ee0[22284]
// NOTE:   (bucket match 0x1453da880[22284]), bucket +0x08 Mesh.
#include "UA2CharacterSceneManagerComponent.h"
#include "UA2AnimationSubsystem.h"
#include "UA2GameInstance.h"
#include "UGameplayUtilityStatics.h"
#include "APlayerRenderer.h"
#include "AAxGameState.h"
#include "HAL/IConsoleManager.h"
#include "Engine/World.h"
#include "Engine/SkinnedAsset.h"
#include "Rendering/SkeletalMeshRenderData.h"
#include "AVRPawn.h"
#include "UA2Entity.h"
#include "UA2EntityRenderer.h"
#include "Engine/SkeletalMesh.h"
#include "UA2InstancedSkinningMeshComponent.h"
#include "UA2CosmeticLoadout.h"
#include "Kismet/GameplayStatics.h"

// FName is 8 bytes in shipping; editor builds use case-preserving 12-byte FNames, which grows TSoftObjectPtr.
#if !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(FCharacterSceneEntry, Bucket) == 0x28, "FCharacterSceneEntry layout (shipping +0x28)");
static_assert(STRUCT_OFFSET(FCharacterSceneEntry, LODDistanceSquaredThresholds) == 0x40, "FCharacterSceneEntry layout (shipping +0x40)");
static_assert(sizeof(FCharacterSceneEntry) == 0x58, "FCharacterSceneEntry shipping size 0x58");
#endif
static_assert(STRUCT_OFFSET(FCharacterSceneRenderBucket, BoundsRadius) == 0x48, "FCharacterSceneRenderBucket layout (shipping +0x48)");
static_assert(STRUCT_OFFSET(FCharacterSceneRenderBucket, LODStats) == 0x60, "FCharacterSceneRenderBucket layout (shipping +0x60)");
static_assert(sizeof(FCharacterSceneLODStats) == 0x20, "FCharacterSceneLODStats shipping size 0x20");

static bool GCharacterSceneAllowLODReductionToNonSkinnedBool = false; // shipping byte_149C5C5EB
static FAutoConsoleVariableRef CVarCharacterSceneAllowLODReductionToNonSkinned(
	TEXT("a2.rendering.CharacterSceneAllowLODReductionToNonSkinned"),
	GCharacterSceneAllowLODReductionToNonSkinnedBool,
	TEXT("Performance tweak. Allows LODs to be reduced to the non-skinned LOD when adjusting for budget."),
	ECVF_Default);

static bool GCharacterSceneEnableRendering = true; // shipping byte_1495DF4D8 (static init 0x140f16b90)
static FAutoConsoleVariableRef CVarCharacterSceneEnableRendering(
	TEXT("a2.rendering.CharacterSceneEnableRendering"),
	GCharacterSceneEnableRendering,
	TEXT("Toggles character scene rendering."),
	ECVF_Default);

static bool GCharacterSceneFreezeRendering = false; // shipping byte_149C5C5EA (static init 0x140f16c90)
static FAutoConsoleVariableRef CVarCharacterSceneFreezeRendering(
	TEXT("a2.rendering.CharacterSceneFreezeRendering"),
	GCharacterSceneFreezeRendering,
	TEXT("Freezes character scene rendering."),
	ECVF_Default);

static int32 GCharacterSceneVisibleTriangleBudget = 30000; // shipping dword_1495DF4DC
static FAutoConsoleVariableRef CVarCharacterSceneVisibleTriangleBudget(
	TEXT("a2.rendering.CharacterSceneVisibleTriangleBudget"),
	GCharacterSceneVisibleTriangleBudget,
	TEXT("Performance tweak. Sets the desired maximum number of triangles for instancing."),
	ECVF_Default);

static int32 GInstancedSkinningForceLOD = -1; // shipping dword_1495DF4E4
static FAutoConsoleVariableRef CVarInstancedSkinningForceLOD(
	TEXT("a2.rendering.InstancedSkinningForceLOD"),
	GInstancedSkinningForceLOD,
	TEXT("For debugging. Force all instances to a specified LOD."),
	ECVF_Scalability);

namespace
{
	// 12-byte element of TickComponent's visible list.
	struct FCharacterSceneVisibleEntry
	{
		int32 EntryIndex;       // +0x0 index into CharacterEntries
		int32 LOD;              // +0x4
		float DistanceSquared;  // +0x8
	};
}

// 0x1453f4120[22284] (also inlined in TickComponent for the frame totals): per-frame reset of the counters; NumTriangles/NumVertices stay.
static void ResetLODStats(TArray<FCharacterSceneLODStats>& Stats)
{
	for (FCharacterSceneLODStats& Stat : Stats)
	{
		Stat.NumInstances = 0;
		Stat.Unknown04 = 0;
		Stat.BudgetedTriangles = 0;
		Stat.BudgetedVertices = 0;
		Stat.DesiredTriangles = 0;
		Stat.DesiredVertices = 0;
	}
}

UA2CharacterSceneManagerComponent::UA2CharacterSceneManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickGroup = TG_PostUpdateWork;
	TriangleRenderBudget = 30000;
	CharacterLightingScale = 1.0f;
	bEnableCharacterScene = false;
	bAllowLODReductionToNonSkinned = false;
	RenderBuckets.Reserve(3);
}

void UA2CharacterSceneManagerComponent::BeginPlay()
{
	Super::BeginPlay();
	AnimSys = GetWorld()->GetSubsystem<UA2AnimationSubsystem>();
	GCharacterSceneVisibleTriangleBudget = TriangleRenderBudget;
	GCharacterSceneAllowLODReductionToNonSkinnedBool = bAllowLODReductionToNonSkinned;
}

void UA2CharacterSceneManagerComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	RenderBuckets.Empty();
}

// 0x1454888c0
void UA2CharacterSceneManagerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction); // 0x14371c670
}

// 0x1453e1450[22284]
void UA2CharacterSceneManagerComponent::UpdateBucketInstanceCounts()
{
	for (FCharacterSceneRenderBucket* Bucket : RenderBuckets)
	{
		const int32 NumLODs = Bucket->LODStats.Num();
		TArray<int32> InstanceCounts;
		InstanceCounts.AddZeroed(NumLODs);
		if (GCharacterSceneEnableRendering == true)
		{
			for (int32 LODIndex = 0; LODIndex < NumLODs; ++LODIndex)
			{
				InstanceCounts[LODIndex] = Bucket->LODStats[LODIndex].NumInstances;
			}
		}
		Bucket->InstanceCountPerLOD.SetNumZeroed(0, EAllowShrinking::No);
		Bucket->InstanceCountPerLOD.AddZeroed(NumLODs);
		Bucket->Component->SetInstanceCounts(InstanceCounts); // 0x1451ec180[22284]
	}
}

// native thunk 0x14530fdc0
// impl 0x145476da0
void UA2CharacterSceneManagerComponent::EnableCharacterLODsNoManager(const UObject* Context, bool bNewEnable)
{
	UWorld* World = Context->GetWorld();
	if (!World)
	{
		return;
	}
	AAxGameState* GameState = Cast<AAxGameState>(World->GetGameState());
	if (GameState && GameState->CharacterSceneManagerComponent)
	{
		GInstancedSkinningForceLOD = bNewEnable ? -1 : 0;
	}
}

// ---- (mc helper #46) Character registration (non-reflected API).

static_assert(STRUCT_OFFSET(FCharacterSceneRenderBucket, Mesh) == 0x08, "FCharacterSceneRenderBucket layout (shipping +0x08, 0x1453da880[22284])");

// shipping 0x145443080: file-static copy of the AVRPawn.cpp helper (A2 is non-unity, so each TU keeps its own copy).
static bool IsLocalPlayerPawn(const APawn* Pawn)
{
	if (Pawn == nullptr)
	{
		return false;
	}
	if (Pawn->GetNetMode() == NM_Standalone)
	{
		return true;
	}
	if (Pawn->GetNetMode() == NM_Client && Pawn->GetLocalRole() == ROLE_AutonomousProxy)
	{
		return true;
	}
	return Pawn->IsLocallyControlled();
}

// 0x1453f3260[22284]
void UA2CharacterSceneManagerComponent::RegisterCharacterNoManager(AActor* Actor, const TArray<float>& LODDistances)
{
	if (Actor != nullptr)
	{
		if (UWorld* World = Actor->GetWorld()) // AActor::GetWorld 0x1434fbf50
		{
			// World +0x160 IsA AAxGameState (0x1412e8140 / 0x14531c300), then +0x340.
			AAxGameState* GameState = Cast<AAxGameState>(World->GetGameState());
			if (GameState && GameState->CharacterSceneManagerComponent)
			{
				GameState->CharacterSceneManagerComponent->RegisterCharacter(Actor, LODDistances); // tail call 0x1453f2ee0[22284]
			}
		}
	}
}

// 0x145404200[22284]
void UA2CharacterSceneManagerComponent::UnregisterCharacterNoManager(AActor* Actor)
{
	if (Actor != nullptr)
	{
		if (UWorld* World = Actor->GetWorld())
		{
			AAxGameState* GameState = Cast<AAxGameState>(World->GetGameState());
			if (GameState && GameState->CharacterSceneManagerComponent)
			{
				UA2CharacterSceneManagerComponent* Manager = GameState->CharacterSceneManagerComponent;
				for (int32 Index = 0; Index < Manager->CharacterEntries.Num(); ++Index)
				{
					// A temporary TSoftObjectPtr<AActor>(Actor) is built per iteration (FSoftObjectPath 0x14136b990 + weak assign) and the
					// soft paths are compared (0x141366860).
					if (Manager->CharacterEntries[Index].Actor == TSoftObjectPtr<AActor>(Actor))
					{
						Manager->CharacterEntries.RemoveAtSwap(Index); // 0x1453f3d00[22284] (element dtor + move last) + shrink 0x141b05580
						return;
					}
				}
			}
		}
	}
}

// 0x1453f2ee0[22284]
void UA2CharacterSceneManagerComponent::RegisterCharacter(AActor* Actor, const TArray<float>& LODDistances)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}

// 0x14547c010 (IDA-verified: same body as UA2GameObjectSceneManagerComponent::EnsureActorForRendering 0x14547c280 except the root name)
void UA2CharacterSceneManagerComponent::EnsureActorForRendering()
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

	USceneComponent* Root = NewObject<USceneComponent>(ActorForRendering, FName(TEXT("A2 Character Scene Component - Root"))); // 0x1437ae800
	Root->RegisterComponent();                     // 0x143713e90
	Root->SetWorldTransform(FTransform::Identity); // 0x1437e21e0
	// Shipping also clears USceneComponent::bWantsOnUpdateTransform (+0x192 &= ~0x08, inline); protected in UE 5.4 (as in the twin).
	Root->bNavigationRelevant = false;             // +0x92 &= ~0x20
	Root->SetCanEverAffectNavigation(false);       // 0x143717ce0
	ActorForRendering->SetRootComponent(Root);     // 0x143510cc0
	ActorForRendering->SetActorTransform(SpawnTransform); // 0x14350db00
}

// 0x1453e70f0[22284] (IDA-verified). Mirrors UA2GameObjectSceneManagerComponent::CreateRenderer 0x1453e7470[22284]: the component is created on
// ActorForRendering (+0xC8, the NewObject outer and the attach parent), not on GetOwner(). 0x143717ce0 = SetCanEverAffectNavigation,
// vtable +0x730 = SetCollisionEnabled, +0x4B8 = AttachToComponent. Mesh vtable +0x3D8 = GetLODNum, +0x3A0 = GetResourceForRendering,
// +0x3E8 = GetBounds. Per LOD the stats take section 0's NumTriangles (+0x08) and NumVertices (+0x48) of LODRenderData[i] (TIndirectArray).
FCharacterSceneRenderBucket* UA2CharacterSceneManagerComponent::CreateRenderBucket(AActor* Renderer)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
	return nullptr;
}


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// 0x1454888c0
void UA2CharacterSceneManagerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction); // 0x14371c670

	// Phase 1
	if (CharacterEntries.Num() == 0 || GCharacterSceneFreezeRendering == true)
	{
		return;
	}

	// Phase 2: the game instance holds the view origin and frustum (0x14543fc30; no null check on the result in shipping).
	UWorld* World = GetWorld();
	UA2GameInstance* GameInstance = World ? Cast<UA2GameInstance>(World->GetGameInstance()) : nullptr;

	int32 MaxLODs = 0;
	for (FCharacterSceneRenderBucket* Bucket : RenderBuckets)
	{
		MaxLODs = FMath::Max(Bucket->LODStats.Num(), MaxLODs);
		ResetLODStats(Bucket->LODStats);
	}

	TArray<FCharacterSceneLODStats> FrameTotals;
	FrameTotals.AddZeroed(MaxLODs); // 0x1453dbfd0[22284]
	ResetLODStats(FrameTotals);

	TArray<FCharacterSceneVisibleEntry> VisibleEntries;
	VisibleEntries.Reserve(CharacterEntries.Num()); // 0x145483a90

	// Phase 3: LOD selection and visibility per entry.
	const FVector ViewOrigin = GameInstance->ViewOrigin;
	for (int32 EntryIndex = 0; EntryIndex < CharacterEntries.Num(); ++EntryIndex)
	{
		FCharacterSceneEntry& Entry = CharacterEntries[EntryIndex];
		Entry.bVisibleThisFrame = false;

		APlayerRenderer* Renderer = Cast<APlayerRenderer>(Entry.Actor.Get()); // 0x143311300 + 0x1453d2680[22284]
		if (!Renderer)
		{
			continue;
		}

		const FVector ActorLocation = Renderer->GetActorLocation();
		FCharacterSceneRenderBucket* Bucket = Entry.Bucket;
		const float DistanceSquared = (float)FVector::DistSquared(ActorLocation, ViewOrigin);
		const int32 NumLODs = Renderer->CurrentSkinnedAsset->GetResourceForRendering()->LODRenderData.Num(); // vtable +0x3A0

		int32 LOD = 0;
		if (Entry.LODDistanceSquaredThresholds.Num() != 0)
		{
			for (int32 ThresholdIndex = Entry.LODDistanceSquaredThresholds.Num() - 1; ThresholdIndex >= 0; --ThresholdIndex)
			{
				if (DistanceSquared >= Entry.LODDistanceSquaredThresholds[ThresholdIndex]) // 0x1453fa570[22284] comiss/jae
				{
					LOD = ThresholdIndex;
					break;
				}
			}
		}
		else
		{
			// Shipping discards the return value (0x1453fa555[22284]: eax is never read, LOD stays 0).
			UGameplayUtilityStatics::GetMinDesiredSkeletalMeshLODLevel(Renderer, ActorLocation, Bucket->BoundsRadius);
		}

		Entry.NumLODs = NumLODs;
		Entry.VisibleLOD = -1;
		if (GInstancedSkinningForceLOD >= 0)
		{
			LOD = GInstancedSkinningForceLOD;
		}
		LOD = FMath::Max(FMath::Min(LOD, NumLODs - 1), 0); // min first, then max (0x1453fa59c[22284]..0x1453fa5a9[22284])
		Entry.DesiredLOD = LOD;

		if (DistanceSquared > Entry.MaxDrawDistanceSquared)
		{
			continue;
		}

		if (Entry.bAlwaysVisible)
		{
			Entry.VisibleLOD = LOD;
			Entry.bVisibleThisFrame = true;
			++FrameTotals[LOD].NumInstances;
			++Bucket->LODStats[LOD].NumInstances;
		}
		else
		{
			const float Radius = Bucket->BoundsRadius;
			if (!GameInstance->ViewFrustum.IntersectSphere(ActorLocation, Radius)) // 0x14381d1c0
			{
				continue;
			}
			Entry.bVisibleThisFrame = true;
			Entry.VisibleLOD = LOD;
			const int32 NumTriangles = Bucket->LODStats[LOD].NumTriangles;
			const int32 NumVertices = Bucket->LODStats[LOD].NumVertices;
			FCharacterSceneLODStats& Total = FrameTotals[LOD];
			++Total.NumInstances;
			Total.BudgetedTriangles += NumTriangles;
			Total.BudgetedVertices += NumVertices;
			Total.DesiredTriangles += NumTriangles;
			Total.DesiredVertices += NumVertices;
			FCharacterSceneLODStats& BucketStat = Bucket->LODStats[LOD];
			++BucketStat.NumInstances;
			BucketStat.BudgetedTriangles += NumTriangles;
			BucketStat.BudgetedVertices += NumVertices;
			BucketStat.DesiredTriangles += NumTriangles;
			BucketStat.DesiredVertices += NumVertices;
		}

		VisibleEntries.Add({ EntryIndex, LOD, DistanceSquared });
	}

	// Phase 4: triangle budget. Predicate verified in the IntroSort 0x145462aa0 (selection loop: Pred(*Max, *Item) =
	// Max.LOD == Item.LOD ? Item.Dist < Max.Dist : Max.LOD > Item.LOD), i.e. LOD descending, then distance descending.
	VisibleEntries.Sort([](const FCharacterSceneVisibleEntry& A, const FCharacterSceneVisibleEntry& B)
	{
		return A.LOD == B.LOD ? A.DistanceSquared > B.DistanceSquared : A.LOD > B.LOD;
	});

	int32 TotalTriangles = 0;
	for (const FCharacterSceneLODStats& Total : FrameTotals)
	{
		TotalTriangles += Total.DesiredTriangles; // +0x18 (0x1453fa705[22284])
	}

	TArray<FCharacterSceneVisibleEntry*> Candidates;
	Candidates.Reserve(VisibleEntries.Num()); // 0x1453f48f0[22284]
	for (FCharacterSceneVisibleEntry& Visible : VisibleEntries)
	{
		const FCharacterSceneEntry& Entry = CharacterEntries[Visible.EntryIndex];
		if (Entry.DesiredLOD != Entry.NumLODs - 1
			&& (GCharacterSceneAllowLODReductionToNonSkinnedBool || Entry.NumLODs <= 1 || Entry.DesiredLOD != Entry.NumLODs - 2)
			&& GInstancedSkinningForceLOD < 0)
		{
			Candidates.Add(&Visible);
		}
	}

	int32 NumRemainingCandidates = Candidates.Num();
	while (NumRemainingCandidates > 0 && TotalTriangles > GCharacterSceneVisibleTriangleBudget)
	{
		for (int32 CandidateIndex = 0; CandidateIndex < Candidates.Num(); ++CandidateIndex)
		{
			FCharacterSceneVisibleEntry* Candidate = Candidates[CandidateIndex];
			if (Candidate == nullptr)
			{
				continue;
			}
			// Shipping leaves TickComponent entirely here (0x1453fa82b[22284] / 0x1453fa838[22284] / 0x1453fa850[22284] -> 0x1453fb604[22284], cleanup + return).
			if (!CharacterEntries.IsValidIndex(Candidate->EntryIndex))
			{
				return;
			}
			FCharacterSceneEntry& Entry = CharacterEntries[Candidate->EntryIndex];
			FCharacterSceneRenderBucket* Bucket = Entry.Bucket;
			if (Bucket == nullptr)
			{
				return;
			}

			const int32 FromLOD = Candidate->LOD;
			const int32 ToLOD = FromLOD + 1;
			FrameTotals[FromLOD].BudgetedTriangles -= Bucket->LODStats[FromLOD].NumTriangles;
			FrameTotals[ToLOD].BudgetedTriangles += Bucket->LODStats[ToLOD].NumTriangles;
			TotalTriangles += Bucket->LODStats[ToLOD].NumTriangles - Bucket->LODStats[FromLOD].NumTriangles;
			--FrameTotals[FromLOD].NumInstances;
			++FrameTotals[ToLOD].NumInstances;
			--Bucket->LODStats[FromLOD].NumInstances;
			++Bucket->LODStats[ToLOD].NumInstances;
			Entry.VisibleLOD = ++Candidate->LOD;

			if (TotalTriangles <= GCharacterSceneVisibleTriangleBudget)
			{
				break;
			}
			if ((!GCharacterSceneAllowLODReductionToNonSkinnedBool && Candidate->LOD == Entry.NumLODs - 2) || Candidate->LOD == Entry.NumLODs - 1)
			{
				--NumRemainingCandidates;
				Candidates[CandidateIndex] = nullptr;
			}
		}
	}

	// Phase 5: push the LODs to the renderers.
	for (FCharacterSceneEntry& Entry : CharacterEntries)
	{
		if (APlayerRenderer* Renderer = Cast<APlayerRenderer>(Entry.Actor.Get()))
		{
			Renderer->SetCharacterSceneLODs(Entry.NumLODs, Entry.DesiredLOD, Entry.VisibleLOD); // 0x145441230[22284]
		}
	}
	if (!GCharacterSceneEnableRendering)
	{
		VisibleEntries.Empty();
	}
	UpdateBucketInstanceCounts(); // 0x1453e1450[22284]

	// Phase 6: thread-safe static (guard dword_149C5C8A8, storage qword_1495DF4F8, 10 elements via 0x1411d9090, atexit 0x1472c7c10[22284]).
	// FLinearColor(FColor) conversions (sRGBToLinearTable, alpha 255/255). No use of it is visible in the Hex-Rays output of this function.
	[[maybe_unused]] static const TArray<FLinearColor> LODDebugColors = {
		FLinearColor(FColor::Red), FLinearColor(FColor::Green), FLinearColor(FColor::Blue), FLinearColor(FColor::Yellow),
		FLinearColor(FColor::Cyan), FLinearColor(FColor::Magenta), FLinearColor(FColor::Orange), FLinearColor(FColor::Purple),
		FLinearColor(FColor::Turquoise), FLinearColor(FColor::Emerald) };

	// Phase 6 (0x1453faa20[22284]..0x1453fb5d5[22284]): one instance record per visible character.
	//   - GetInstance 0x1451ef570[22284] (null when the component has no instance data yet).
	//   - Transform = FTransform(FRotator(0, -90, 0)) * Renderer->GetActorTransform(): Pitch/Yaw from the 16-byte constant 0x14855e590[22284], Roll
	//     zeroed (xorps at 0x1453faaf3[22284]), unit scale; written as a transposed 3x4 (rows = matrix columns, translation in the 4th float).
	//   - AnimationData = data pointer of the animation manager's InstanceAnimationData[Renderer->AnimationInstanceId] (0x145370bc0[22284]).
	//   - Material block from the cosmetic loadout (IA2CosmeticInterface vtable +0x10), setters 0x1451f1460[22284] / 14d0 / 14f0 / 1510 / 14b0 / 1530.
	for (const FCharacterSceneVisibleEntry& Visible : VisibleEntries)
	{
		FCharacterSceneEntry& Entry = CharacterEntries[Visible.EntryIndex];
		APlayerRenderer* Renderer = Cast<APlayerRenderer>(Entry.Actor.Get());
		if (!Entry.bVisibleThisFrame || Renderer == nullptr)
		{
			continue;
		}
		FCharacterSceneRenderBucket* Bucket = Entry.Bucket;
		const int32 LOD = Visible.LOD;
		FA2InstancedSkinningMeshInstance* Instance = Bucket->Component->GetInstance(LOD, Bucket->InstanceCountPerLOD[LOD]);
		if (Instance == nullptr)
		{
			continue;
		}

		const FMatrix44f Matrix((FTransform(FRotator(0.0, -90.0, 0.0)) * Renderer->GetActorTransform()).ToMatrixWithScale());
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

		// Shipping indexes the manager with AnimationInstanceId unchecked; guarded here because the editor build range-checks TArray.
		if (AnimSys != nullptr && Renderer->AnimationInstanceId != INDEX_NONE)
		{
			Instance->AnimationData = (uint64)AnimSys->GetInstanceAnimationData(Renderer->AnimationInstanceId)->GetData(); // 0x145370bc0[22284]
		}

		if (UA2CosmeticLoadout* Loadout = Renderer->GetCosmeticLoadout())
		{
			FVector4f Vector0 = Loadout->GetMaterialVector4Parameter(EA2CosmeticMaterialVec4Param::BaseColor);
			Vector0.W = Loadout->GetMaterialScalarParameter(EA2CosmeticMaterialScalarParam::EyesTextureIndex);
			Instance->SetMaterialVector0(Vector0);
			FVector4f Vector1 = Loadout->GetMaterialVector4Parameter(EA2CosmeticMaterialVec4Param::MaskColor1);
			Vector1.W = Loadout->GetMaterialScalarParameter(EA2CosmeticMaterialScalarParam::BlinkValue);
			Instance->SetMaterialVector1(Vector1);
			FVector4f Vector2 = Loadout->GetMaterialVector4Parameter(EA2CosmeticMaterialVec4Param::MaskColor2);
			Vector2.W = Loadout->GetMaterialScalarParameter(EA2CosmeticMaterialScalarParam::CommsValue);
			Instance->SetMaterialVector2(Vector2);
			FVector4f Vector3 = Loadout->GetMaterialVector4Parameter(EA2CosmeticMaterialVec4Param::MaskColor3);
			Vector3.W = Loadout->GetMaterialScalarParameter(EA2CosmeticMaterialScalarParam::BadgeTextureIndex);
			Instance->SetMaterialVector3(Vector3);
			const FVector2D MaskAtlasUVOffsets = Loadout->GetMaterialVector2Parameter(EA2CosmeticMaterialVec2Param::MaskAtlasUVOffsets);
			const FVector2D NumberAtlasUVOffsets = Loadout->GetMaterialVector2Parameter(EA2CosmeticMaterialVec2Param::NumberAtlasUVOffsets);
			Instance->SetMaterialVector2D0(FVector2f((float)MaskAtlasUVOffsets.X, (float)MaskAtlasUVOffsets.Y));
			Instance->SetMaterialVector2D1(FVector2f((float)NumberAtlasUVOffsets.X, (float)NumberAtlasUVOffsets.Y));
		}
		++Bucket->InstanceCountPerLOD[LOD];
	}

	// Phase 7 (0x1453fb5f0[22284]): flush every bucket (0x1451edfb0[22284]).
	for (FCharacterSceneRenderBucket* Bucket : RenderBuckets)
	{
		Bucket->Component->FlushInstanceData();
	}
}
// 0x1453f2ee0[22284]
void UA2CharacterSceneManagerComponent::RegisterCharacter(AActor* Actor, const TArray<float>& LODDistances)
{
	if (!bEnableCharacterScene || Actor == nullptr) // +0xF0
	{
		return;
	}
	APlayerRenderer* Renderer = Cast<APlayerRenderer>(Actor); // inlined IsA, StaticClass 0x145386bb0
	if (Renderer == nullptr || Renderer->entityRenderer == nullptr) // +0x2C0
	{
		return;
	}
	USkeletalMesh* Mesh = Cast<USkeletalMesh>(Renderer->CurrentSkinnedMesh); // +0x968, StaticClass 0x143e392a0
	if (Mesh == nullptr)
	{
		return;
	}

	FCharacterSceneRenderBucket* Bucket = nullptr;
	// Predicate 0x1453da880[22284] (lambda, Mesh captured by reference): FString == (case-insensitive) of the two object names.
	if (FCharacterSceneRenderBucket** Found = RenderBuckets.FindByPredicate([&Mesh](const FCharacterSceneRenderBucket* Candidate)
		{
			return Candidate->Mesh->GetName() == Mesh->GetName();
		}))
	{
		Bucket = *Found;
	}
	else
	{
		Bucket = CreateRenderBucket(Renderer); // 0x1453e70f0[22284]
		RenderBuckets.Add(Bucket);             // +0xB8
	}
	if (Bucket == nullptr)
	{
		return;
	}

	// The entry is built on the stack: soft pointer, Bucket (+0x28), MaxDrawDistanceSquared (+0x30), qword +0x38 = 0 (DesiredLOD,
	// VisibleLOD), thresholds (+0x40), flags byte (+0x50: both bits cleared, bit0 = local pawn, bit1 set). +0x34 (NumLODs) is not written.
	FCharacterSceneEntry Entry;
	Entry.Actor = Actor;
	Entry.Bucket = Bucket;
	Entry.MaxDrawDistanceSquared = Renderer->MaxRenderDistanceInMeters * Renderer->MaxRenderDistanceInMeters * 10000.0f; // +0x510
	Entry.DesiredLOD = 0;
	Entry.VisibleLOD = 0;
	Entry.bAlwaysVisible = false;
	if (UA2Entity* Entity = Renderer->entityRenderer->entity) // +0xA8
	{
		if (AActor* Owner = Entity->GetOwner()) // +0x98
		{
			if (AVRPawn* Pawn = Cast<AVRPawn>(Owner)) // StaticClass 0x1453a1040
			{
				Entry.bAlwaysVisible = IsLocalPlayerPawn(Pawn); // 0x145443080
			}
		}
	}
	Entry.bVisibleThisFrame = true;
	for (const float Distance : LODDistances)
	{
		Entry.LODDistanceSquaredThresholds.Add(Distance * Distance);
	}

	// Soft-path compare (0x141366860); copy-construct into a new slot (0x1453d72c0[22284]) only when no entry has this actor.
	if (CharacterEntries.IndexOfByPredicate([&Entry](const FCharacterSceneEntry& Existing) { return Existing.Actor == Entry.Actor; }) == INDEX_NONE)
	{
		CharacterEntries.Add(Entry); // +0xA8
	}
}
// 0x1453e70f0[22284] (IDA-verified). Mirrors UA2GameObjectSceneManagerComponent::CreateRenderer 0x1453e7470[22284]: the component is created on
// ActorForRendering (+0xC8, the NewObject outer and the attach parent), not on GetOwner(). 0x143717ce0 = SetCanEverAffectNavigation,
// vtable +0x730 = SetCollisionEnabled, +0x4B8 = AttachToComponent. Mesh vtable +0x3D8 = GetLODNum, +0x3A0 = GetResourceForRendering,
// +0x3E8 = GetBounds. Per LOD the stats take section 0's NumTriangles (+0x08) and NumVertices (+0x48) of LODRenderData[i] (TIndirectArray).
FCharacterSceneRenderBucket* UA2CharacterSceneManagerComponent::CreateRenderBucket(AActor* Renderer)
{
	EnsureActorForRendering(); // 0x14547c010

	const FName ComponentName(*FString::Printf(TEXT("Instanced Skinning Mesh Component - %s"),
		*MakeUniqueObjectName(this, UA2InstancedSkinningMeshComponent::StaticClass(), FName(NAME_Package)).ToString())); // EName 0xCF
	UA2InstancedSkinningMeshComponent* Component = NewObject<UA2InstancedSkinningMeshComponent>(ActorForRendering, ComponentName);
	Component->RegisterComponent();                     // 0x143713e90
	Component->SetWorldTransform(FTransform::Identity); // 0x1437e21e0
	// Shipping also clears USceneComponent::bWantsOnUpdateTransform (+0x192 &= ~0x08, inline); protected in UE 5.4 (as in the twin).
	Component->bNavigationRelevant = false;             // +0x92 &= ~0x20
	Component->SetCanEverAffectNavigation(false);       // 0x143717ce0
	Component->SetGenerateOverlapEvents(false);
	Component->SetCollisionEnabled(ECollisionEnabled::NoCollision); // vtable +0x730
	Component->AttachToComponent(ActorForRendering->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform); // vtable +0x4B8

	// Renderer +0x968 is read directly (the only caller passes an APlayerRenderer); Cast<USkeletalMesh> twice in shipping.
	USkeletalMesh* Mesh = Cast<USkeletalMesh>(static_cast<APlayerRenderer*>(Renderer)->CurrentSkinnedMesh);
	Component->SetMesh(Mesh); // 0x1451eff70[22284]

	FCharacterSceneRenderBucket* Bucket = new FCharacterSceneRenderBucket(); // Malloc(0x70); BoundsRadius = 1.0f, arrays zeroed
	Bucket->Component = Component;
	Bucket->Mesh = Mesh;
	const int32 NumLODs = Mesh->GetLODNum();
	Bucket->LODStats.AddZeroed(NumLODs);
	const FSkeletalMeshRenderData* RenderData = Mesh->GetResourceForRendering();
	for (int32 LODIndex = 0; LODIndex < NumLODs; ++LODIndex)
	{
		const FSkelMeshRenderSection& Section = RenderData->LODRenderData[LODIndex].RenderSections[0];
		Bucket->LODStats[LODIndex].NumTriangles = Section.NumTriangles;
		Bucket->LODStats[LODIndex].NumVertices = Section.NumVertices;
	}
	Bucket->Bounds = Mesh->GetBounds();
	Bucket->BoundsRadius = (float)Bucket->Bounds.SphereRadius;
	return Bucket;
}
#endif // CL 22284 reference (stubbed)
