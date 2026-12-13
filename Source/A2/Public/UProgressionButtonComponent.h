// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "SandboxEngineTypes.h"
#include "ULuauBehavior.h"
#include "UProgressionButtonComponent.generated.h"


// shipping size 0x470
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UProgressionButtonComponent : public ULuauBehavior
{
	GENERATED_BODY()
public:
	UProgressionButtonComponent(); // ctor 0x1454e6410
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FA2OnProgressionButtonServerDataChanged);
	UPROPERTY()
	FProgressionQuestReference TargetQuest; // 0x0450

	UFUNCTION(BlueprintCallable, Category="A2")
	void OnPressed(); // thunk 0x14538e440

	virtual void LuauSlot204_BuildDefaults(FNetworkedObject* Defaults) override; // slot 204, 0x14546d7b0[22284] (Super last); 196 = Super thunk
	// slot 192, 0x1454f8ca0 (CL 31419): registers the networked UPROPERTYs below with the class registry (FLuauBehaviorNetworkedProperties).
	virtual void LuauSlot192_RegisterNetworkedProperties(FLuauBehaviorNetworkedProperties& Out) override;
};
