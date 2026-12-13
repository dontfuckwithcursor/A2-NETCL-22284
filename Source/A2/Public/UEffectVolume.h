// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "ULuauBehavior.h"
#include "UEffectVolume.generated.h"

class AActor;
class UPrimitiveComponent;
class FNetVarStore;
class FNetworkedObject;

// shipping size 0x470
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UEffectVolume : public ULuauBehavior
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UPrimitiveComponent> OverlapComponent; // 0x0450

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x145371bc0
	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x145371e20


	UEffectVolume(); // 0x1453e2f80 (ComponentName "effectVolume")
	virtual void BeginPlay() override;                                    // slot 118, 0x1453ec980
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 119, 0x1453f7f50
	virtual void LuauSlot193_BindPrefab() override;                        // slot 193, 0x1453a3340[22284]
	virtual void LuauSlot195_OnGameDataChanged() override;                 // slot 195, 0x1453aa6e0[22284]
	virtual void LuauSlot202_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties) override; // slot 202, 0x1453a4210[22284]
	virtual void LuauSlot203_BuildDefaults(FNetworkedObject* Defaults) override; // slot 203, 0x1453fe350
	virtual void LuauSlot206_DrawImGuiDebug() override; // slot 206, 0x145411e50

protected:
	FNetVarStore* EffectStore = nullptr; // shipping +0x450: the effect config layer (priority from serverData, 10 until set)
	bool bEffectApplied = false;  // shipping +0x460 (non-reflected)
	int32 TeamIndexFilter = -1;   // shipping +0x464 (non-reflected; -1 = any team)

	void ApplyEffect();   // shipping 0x1453e7b00
	void RemoveEffect();  // shipping 0x1454202d0
};
