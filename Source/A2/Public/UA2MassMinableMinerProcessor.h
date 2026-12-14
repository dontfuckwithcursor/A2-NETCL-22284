// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UAxMassProcessorBase.h"
#include "UA2MassMinableMinerProcessor.generated.h"


// shipping size 0x360
UCLASS(Blueprintable, BlueprintType, Config=Mass, DefaultConfig, EditInlineNew)
class A2_API UA2MassMinableMinerProcessor : public UAxMassProcessorBase
{
	GENERATED_BODY()

public:
	UA2MassMinableMinerProcessor(); // 0x145462690

protected:
	virtual void ConfigureQueries() override; // slot 95, 0x145473b10
	virtual void Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context) override; // slot 96, 0x145477dd0
};
