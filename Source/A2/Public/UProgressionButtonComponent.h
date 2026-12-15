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
	/** shipping +0x460 (non-reflected; AA2ProgressionButtonActor::BeginPlay 0x1454eca10 binds OnServerDataChanged to it). Name INFERRED. */
	FA2OnProgressionButtonServerDataChanged OnServerDataChanged;

	UFUNCTION(BlueprintCallable, Category="A2")
	void OnPressed(); // thunk 0x14538e440

	// slot 191, 0x1454f8530 (CL 31419): {Version 2, { 2 -> TargetQuest string -> Luau GUID property (0x1454e8c90) }}. Slot 204 is the base
	// in CL 31419 (0x145400580 jumps to 0x144768600): the 22284 "TargetQuest" string default is gone with the reflected TargetQuest.
	virtual FLuauBehaviorMigrations LuauSlot191_GetMigrations() override;
	// slot 192, 0x1454f8ca0 (CL 31419): registers the networked UPROPERTYs below with the class registry (FLuauBehaviorNetworkedProperties).
	virtual void LuauSlot192_RegisterNetworkedProperties(FLuauBehaviorNetworkedProperties& Out) override;
	// slot 197, 0x145500080: Super, then OnServerDataChanged (+0x460) broadcast.
	virtual void LuauSlot197_OnServerDataChanged() override;
};
