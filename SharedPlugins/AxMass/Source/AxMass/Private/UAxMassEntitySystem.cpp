// @wip (CL 31419: carried from CL 22284 A2ImGui/AAMass, classes renamed; not yet verified against the 31419 binary)
// CL 22284 marker was: @reconstructed
// NOTE: The real vtable 0x1484a0698 (vtdiff) overrides the dtor, Initialize and Deinitialize. Initialize depends on UMassEntitySubsystem and creates a thread-safe shared native state object (+0x30).
// NOTE: The state object is an FMassCommandBuffer (identified from its deleter); Initialize after the allocation only assigns the shared ptr.
// NOTE: Done: ExecutePrePhysicsProcessors 0x144e5dcf0[22284], ExecutePostPhysicsProcessors 0x144e5dc60[22284] (FMassProcessingContext + RunProcessorsView).
// NOTE: CAVEAT: vtables.json/decomp/virtuals show the parent ctor/vtable for this class.
#include "UAxMassEntitySystem.h"
#include "MassEntitySubsystem.h"
#include "MassExecutor.h"
#include "MassCommandBuffer.h"
#include "MassProcessingTypes.h"

// 0x14521b550
void UAxMassEntitySystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency(UMassEntitySubsystem::StaticClass());
	// 0x144e5da5d[22284]: Malloc(0x40) + inline FMassCommandBuffer() (InitializeCriticalSection/spin 4000, CommandInstances empty,
	// bIsFlushing false), then a thread-safe default-deleter reference controller (vtable 0x148249b20). Shipping does not call
	// Super::Initialize (it is empty).
	State = MakeShareable(new FMassCommandBuffer());
}

// 0x14521b410
void UAxMassEntitySystem::Deinitialize()
{
	State.Reset();
}

// 0x144e5dcf0[22284] (same body as ExecutePostPhysicsProcessors, on PrePhysicsProcessors +0x40)
void UAxMassEntitySystem::ExecutePrePhysicsProcessors(float DeltaSeconds)
{
	if (GetWorld()->GetSubsystem<UAxMassEntitySystem>()) // 0x14521af80
	{
		UMassEntitySubsystem* EntitySubsystem = GetWorld()->GetSubsystem<UMassEntitySubsystem>(); // 0x14521b4c0 (returns the EntityManager)
		FMassProcessingContext ProcessingContext(EntitySubsystem->GetMutableEntityManager(), DeltaSeconds); // 0x144af3190
		UE::Mass::Executor::RunProcessorsView(ToRawPtrTArrayUnsafe(PrePhysicsProcessors), ProcessingContext); // 0x144b10860; ~FMassProcessingContext 0x144af4da0
	}
}

// 0x144e5dc60[22284]
void UAxMassEntitySystem::ExecutePostPhysicsProcessors(float DeltaSeconds)
{
	if (GetWorld()->GetSubsystem<UAxMassEntitySystem>()) // 0x14521af80
	{
		UMassEntitySubsystem* EntitySubsystem = GetWorld()->GetSubsystem<UMassEntitySubsystem>(); // 0x14521b4c0 (returns the EntityManager)
		FMassProcessingContext ProcessingContext(EntitySubsystem->GetMutableEntityManager(), DeltaSeconds); // 0x144af3190
		UE::Mass::Executor::RunProcessorsView(ToRawPtrTArrayUnsafe(PostPhysicsProcessors), ProcessingContext); // 0x144b10860; ~FMassProcessingContext 0x144af4da0
	}
}
