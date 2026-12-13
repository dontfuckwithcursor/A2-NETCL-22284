// @wip (CL 31419: carried from CL 22284 A2ImGui/AAMass, classes renamed; not yet verified against the 31419 binary)
// CL 22284 marker was: @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AxMassTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "UAxMassEntitySystem.generated.h"

class UMassProcessor;
struct FMassCommandBuffer;

// shipping size 0x60
UCLASS(Blueprintable, BlueprintType)
class AXMASS_API UAxMassEntitySystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY(Transient)
	TArray<TObjectPtr<UMassProcessor>> PrePhysicsProcessors; // 0x0040
	UPROPERTY(Transient)
	TArray<TObjectPtr<UMassProcessor>> PostPhysicsProcessors; // 0x0050

	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // 0x14521b550
	virtual void Deinitialize() override;                                 // 0x14521b410

	// 0x144e5dcf0[22284] (caller 0x14543ea70): runs PrePhysicsProcessors on the world's Mass entity manager.
	void ExecutePrePhysicsProcessors(float DeltaSeconds);
	// 0x144e5dc60[22284] (caller AAxGameState::Tick 0x1453f8eb0[22284]): runs PostPhysicsProcessors on the world's Mass entity manager.
	void ExecutePostPhysicsProcessors(float DeltaSeconds);

private:
	// +0x30: FMassCommandBuffer (0x40 bytes: AppendingCommandsCS +0x00, CommandInstances +0x28, bIsFlushing +0x38). Identified from
	// the shared-ptr deleter 0x144b037c0 -> ~FMassCommandBuffer 0x144af4590 (deletes each CommandInstances entry, frees the array,
	// DeleteCriticalSection).
	TSharedPtr<FMassCommandBuffer, ESPMode::ThreadSafe> State;
};
