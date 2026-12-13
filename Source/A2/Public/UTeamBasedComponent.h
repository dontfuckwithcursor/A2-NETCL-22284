// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
// (mc helper #15) ctor, EndPlay, ULuauBehavior game-virtual overrides 195/199/202/203 and the private helper UpdateTeamColors added.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UGoalComponent.h"
#include "ULuauBehavior.h"
#include "UObject/NoExportTypes.h"
#include "UTeamBasedComponent.generated.h"

// shipping size 0x470
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UTeamBasedComponent : public ULuauBehavior
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FBlueprintAction, const FLinearColor&, Primary, const FLinearColor&, Secondary);
	UPROPERTY(BlueprintAssignable)
	FBlueprintAction TeamColorsChanged; // 0x0450
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 TeamID = 0; // 0x0460

	UTeamBasedComponent(); // 0x14542fe70

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;              // slot 119, 0x1453f7f40

	virtual void LuauSlot195_OnGameDataChanged() override;                                 // slot 195, 0x1453add30[22284]
	virtual void LuauSlot199_BindGameData() override;                                      // slot 199, 0x1453929e0[22284]
	virtual void LuauSlot202_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties) override; // slot 202, 0x1453a4110[22284]
	virtual void LuauSlot203_BuildDefaults(FNetworkedObject* Defaults) override;           // slot 203, 0x1453a8130[22284]

private:
	// 0x145441670 (non-virtual; callers: slot 195 and the OnTeamColorsChanged lambda bound by slot 199). Name INFERRED.
	// TeamColors is taken by value (the callee frees the array, 0x14544181d).
	void UpdateTeamColors(TArray<FTeamColor> TeamColors);
};
