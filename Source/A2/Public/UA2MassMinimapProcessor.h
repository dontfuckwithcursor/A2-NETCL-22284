// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UAxMassProcessorBase.h"
#include "UA2MassMinimapProcessor.generated.h"


// shipping size 0x610
UCLASS(Blueprintable, BlueprintType, Config=Mass, DefaultConfig, EditInlineNew)
class A2_API UA2MassMinimapProcessor : public UAxMassProcessorBase
{
	GENERATED_BODY()

public:
	UA2MassMinimapProcessor(); // 0x14542f680

protected:
	virtual void ConfigureQueries() override; // slot 95, 0x14543b760
	virtual void Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context) override; // slot 96, 0x14543e4e0

	// Non-reflected (names inferred; hides UAxMassProcessorBase::EntityQuery at +0xC0, as in shipping).
	FMassEntityQuery EntityQuery;   // shipping +0x360
	int32 Int600 = 3;              // shipping +0x600 (ctor); use not yet identified. Name INFERRED.
	float Float604 = 12500.f;      // shipping +0x604 (ctor 0x46435000); use not yet identified. Name INFERRED.
};
