// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "ULuauBehavior.h"
#include "UTextComponent.generated.h"

class UMaterialInterface;

// shipping size 0x480
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UTextComponent : public ULuauBehavior
{
	GENERATED_BODY()

public:
	UPROPERTY(Transient)
	bool bBillboard = false; // 0x0450
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UMaterialInterface> BillboardTextMaterial; // 0x0458
	UPROPERTY(Transient)
	TObjectPtr<UMaterialInterface> InitialTextMaterial; // 0x0460
	UPROPERTY(BlueprintReadOnly, Transient, Category="A2")
	FString Text; // 0x0468

	UTextComponent(); // 0x1454e6a10

	virtual void LuauSlot197_OnServerDataChanged() override; // slot 197, 0x145500630
	// slot 192, 0x1454f8fa0 (CL 31419): registers the networked UPROPERTYs below with the class registry (FLuauBehaviorNetworkedProperties).
	virtual void LuauSlot192_RegisterNetworkedProperties(FLuauBehaviorNetworkedProperties& Out) override;
};
