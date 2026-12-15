// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/WorldSubsystem.h"
#include "UA2MinimapSubsystem.generated.h"


// shipping size 0x48
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2MinimapSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // slot 88, 0x1454426a0 (no Super)
	virtual void Deinitialize() override;                                   // slot 89, 0x14543cae0 (folded with UA2PlayerEntitySubsystem's)

	// Non-reflected (names INFERRED). Filled by UA2MassMinimapProcessor::Execute while ActiveMinimaps > 0; read by AMinimap::UpdateMinimap.
	TArray<FA2MinimapEntry> Entries; // +0x30 (0x80-byte elements)
	int32 ActiveMinimaps = 0;        // +0x40: ++ by AMinimap::OnOverlapBegin, -- (clamped at 0) by OnOverlapEnd
};
