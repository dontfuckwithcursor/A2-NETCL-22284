// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UAxMassProcessorBase.h"
#include "UA2MassMinableScannerProcessor.generated.h"


// shipping size 0x360
UCLASS(Blueprintable, BlueprintType, Config=Mass, DefaultConfig, EditInlineNew)
class A2_API UA2MassMinableScannerProcessor : public UAxMassProcessorBase
{
	GENERATED_BODY()

public:
	UA2MassMinableScannerProcessor(); // 0x1454626e0

protected:
	virtual void ConfigureQueries() override; // slot 95, 0x145473b70
	virtual void Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context) override; // slot 96, 0x1454780d0
};
