// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AAProgressionTypes.h"
#include "SandboxEngineTypes.h"
#include "ULuauBehavior.h"
#include "UProgressionKioskComponent.generated.h"


// shipping size 0x510
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UProgressionKioskComponent : public ULuauBehavior
{
	GENERATED_BODY()
public:
	UPROPERTY()
	TArray<FProgressionQuestReference> TargetQuests; // 0x0450
	UPROPERTY()
	FString Header; // 0x0460
	UPROPERTY()
	FString PreviousHeader; // 0x0470
	UPROPERTY()
	FString RewardHeader; // 0x0480

	UProgressionKioskComponent(); // 0x1454e6550

	virtual void LuauSlot197_OnServerDataChanged() override; // slot 197, 0x1454718d0[22284]
	UPROPERTY()
	TOptional<FA2GlyphColors> GlyphColors; // 0x0490
	UPROPERTY()
	TOptional<FProgressionQuestReference> ActivationQuest; // 0x04E4
	UPROPERTY()
	TOptional<FProgressionQuestReference> LicenceQuest; // 0x04F8
	// slot 192, 0x1454f8ce0 (CL 31419): registers the networked UPROPERTYs below with the class registry (FLuauBehaviorNetworkedProperties).
	virtual void LuauSlot192_RegisterNetworkedProperties(FLuauBehaviorNetworkedProperties& Out) override;
};
