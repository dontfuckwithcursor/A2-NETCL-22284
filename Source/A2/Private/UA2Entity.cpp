// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145425a80); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145425aeb); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14542ce10); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145485ba0): cited-game function CHANGED since CL 22284 (0x145441ed0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14548a180): owned function CHANGED since CL 22284 (0x1454452c0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: done: ctor, InitializeComponent, BeginPlay, EndPlay, TickComponent (no native UFUNCTIONs), GetEntityView 0x145425a80[22284],
// NOTE:   HasValidMassHandle 0x14542ce10[22284] (entity #1, pedis-verified).
// NOTE: SpawnRenderer 0x145485ba0 + DestroyRenderer 0x145476980 done (IDA-verified). Mass calls were named from usage:
// NOTE:   sub_1448dd970 = FMassEntityConfig::GetOrCreateEntityTemplate, sub_144e5db80 = create entity from template (+ initial fragment values, verified),
// NOTE:   sub_144e5d970 = destroy entity (verified), sub_144754da0 = FMassEntityView::GetFragmentDataPtr(UScriptStruct).
#include "UA2Entity.h"
#include "UA2EntityRenderer.h"
#include "MassEntitySubsystem.h"
#include "MassEntityView.h"
#include "MassEntityConfigAsset.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

UA2Entity::UA2Entity()
{
	PrimaryComponentTick.bCanEverTick = true;
	bWantsInitializeComponent = true;
	bAutoSpawnRenderer = true;
	autoCopyTransformToRenderer = true;
	SetIsReplicatedByDefault(true); // sub_143728090(this, true)
}

// vtable slot 116, shipping 0x14547c780
void UA2Entity::InitializeComponent()
{
	Super::InitializeComponent();
	if (MassConfig == nullptr)
	{
		return;
	}
	UMassEntitySubsystem* EntitySubsystem = GetWorld()->GetSubsystem<UMassEntitySubsystem>();
	if (EntitySubsystem == nullptr)
	{
		return;
	}
	const FMassEntityTemplate& Template = MassConfig->GetConfig().GetOrCreateEntityTemplate(*GetWorld());
	FMassEntityManager& EntityManager = EntitySubsystem->GetMutableEntityManager();
	// 0x14521b710: CreateEntity(archetype +0x118, shared fragment values +0x90) (0x1447af7b0[22284]), then SetEntityFragmentsValues with the
	// template initial fragment values +0xD8 (0x1447bf030[22284]).
	MassHandle = EntityManager.CreateEntity(Template.GetArchetype(), Template.GetSharedFragmentValues());
	EntityManager.SetEntityFragmentsValues(MassHandle, Template.GetInitialFragmentValues());
	FMassEntityView View(EntityManager, MassHandle);
	if (FA2EntityFragment* Fragment = View.GetFragmentDataPtr<FA2EntityFragment>())
	{
		Fragment->EntityComp = this;
	}
}

// vtable slot 118, shipping 0x14546d4a0
void UA2Entity::BeginPlay()
{
	Super::BeginPlay();
	if (bAutoSpawnRenderer)
	{
		SpawnRenderer();
	}
}

// vtable slot 119, shipping 0x145477080
void UA2Entity::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	if (MassHandle.IsSet())
	{
		if (UMassEntitySubsystem* EntitySubsystem = GetWorld()->GetSubsystem<UMassEntitySubsystem>())
		{
			EntitySubsystem->GetMutableEntityManager().DestroyEntity(MassHandle); // 0x14521b4a0 -> FMassEntityManager::DestroyEntity 0x1447b17c0[22284]
			MassHandle = FMassEntityHandle();
		}
	}
	if (renderer && renderer->GetOwner())
	{
		GetWorld()->DestroyActor(renderer->GetOwner());
		renderer = nullptr;
	}
}

// vtable slot 121, shipping 0x14548a180
void UA2Entity::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (autoCopyTransformToRenderer && renderer)
	{
		renderer->GetOwner()->SetActorTransform(GetOwner()->GetActorTransform());
	}
}

// shipping 0x145425a80[22284] (pedis): World = cached WorldPrivate (+0xA0) or GetWorld_Uncached 0x14370bda0 (inlined GetWorld), subsystem
// 0x14521af80 (world unchecked); subsystem && Index (+0xC8) != 0 && SerialNumber (+0xCC) != 0 (inlined IsSet) -> GetEntityManager
// 0x14521b4c0 + FMassEntityView ctor 0x144af2630; otherwise a default view (0x145425aeb[22284]: zeroed, +0x10 = INDEX_NONE).
FMassEntityView UA2Entity::GetEntityView() const
{
	UMassEntitySubsystem* MassSubsystem = GetWorld()->GetSubsystem<UMassEntitySubsystem>();
	if (MassSubsystem && MassHandle.IsSet())
	{
		return FMassEntityView(MassSubsystem->GetEntityManager(), MassHandle);
	}
	return FMassEntityView();
}

// CL 31419 0x145479450: GetWorld (cached +0xA0), UMassEntitySubsystem (0x14521af80), handle (+0xC8 / +0xCC) set, then the view
bool UA2Entity::TryGetEntityView(FMassEntityView& OutView) const
{
	UMassEntitySubsystem* MassSubsystem = GetWorld()->GetSubsystem<UMassEntitySubsystem>();
	if (MassSubsystem == nullptr || !MassHandle.IsSet())
	{
		return false;
	}
	OutView = FMassEntityView(MassSubsystem->GetEntityManager(), MassHandle); // 0x14521b4c0, 0x144af2630
	return true;
}

// shipping 0x14542ce10[22284] (pedis): cmp [rcx+0xC8],0 / cmp [rcx+0xCC],0 -> FMassEntityHandle::IsSet.
bool UA2Entity::HasValidMassHandle() const
{
	return MassHandle.IsSet();
}

// shipping 0x145476980. DestroyActor 0x143a97b10(World, Actor, false, true).
void UA2Entity::DestroyRenderer()
{
	if (renderer && renderer->GetOwner())
	{
		GetWorld()->DestroyActor(renderer->GetOwner(), false, true);
		renderer = nullptr;
	}
}

// shipping 0x145485ba0 (IDA-verified). rendererClass (+0xA8) is dereferenced as TSubclassOf<AActor> (inlined IsChildOf AActor::StaticClass)
// both for the gate and for the spawn. The transform is built from the owner's RootComponent (+0x98 -> +0x1A8): scale +0x210,
// location +0x1F0, rotation through the FRotationConversionCache (+0x1C0, 0x14412fa20[22284]) and FRotator::Quaternion 0x1430f9650[22284], i.e.
// FTransform(GetActorRotation(), GetActorLocation(), GetActorScale3D()) with the AActor defaults when there is no root.
// Inlined SpawnActorDeferred: FActorSpawnParameters (0x1440899f0[22284]) with Owner/Instigator null, +0x30 = 0x0101 (AlwaysSpawn,
// MultiplyWithRoot), bDeferConstruction (|= 4 at +0x32); UWorld::SpawnActor 0x143aaa9a0. The spawned actor is used unchecked.
// FindComponentByClass = vtable +0x6F0; the retry after FinishSpawningActor 0x1439092f0 is the out-of-line 0x145461000.
// renderer->entity is UA2EntityRenderer +0xA8. Logs: LogTemp (0x1497f2c88) Error, A2Entity.cpp:85 / :100.
void UA2Entity::SpawnRenderer()
{
	if (!*rendererClass)
	{
		return;
	}
	if (renderer)
	{
		DestroyRenderer(); // 0x145476980
	}

	const AActor* Owner = GetOwner();
	const FTransform SpawnTransform(Owner->GetActorRotation(), Owner->GetActorLocation(), Owner->GetActorScale3D());

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	SpawnParams.TransformScaleMethod = ESpawnActorScaleMethod::MultiplyWithRoot;
	SpawnParams.bDeferConstruction = true;
	AActor* RendererActor = GetWorld()->SpawnActor(*rendererClass, &SpawnTransform, SpawnParams);

	renderer = RendererActor->FindComponentByClass<UA2EntityRenderer>();
	if (renderer)
	{
		renderer->entity = this;
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Found no EntityRenderer comp on %s, trying again after finishing spawn"), *RendererActor->GetName());
	}

	UGameplayStatics::FinishSpawningActor(RendererActor, SpawnTransform, ESpawnActorScaleMethod::MultiplyWithRoot); // 0x1439092f0

	if (renderer == nullptr)
	{
		renderer = RendererActor->FindComponentByClass<UA2EntityRenderer>(); // 0x145461000
		if (renderer)
		{
			renderer->entity = this;
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("Found no EntityRenderer comp on %s, failed second time"), *RendererActor->GetName());
		}
	}
}
