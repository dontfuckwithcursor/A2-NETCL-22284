// @wip (CL 31419 delta)
// NOTE: (mc #55) hand-edited (UpdateColors 0x14545bb10 and BindLuauClasses implemented in the .cpp); do NOT regen.
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
// (mc #55) Non-reflected members +0x2C0..+0x2D8, +0x2E8/+0x2F0, +0x318..+0x370 added (ctor 0x14542e720); layout asserted in the .cpp.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UImGuiDebuggable.h"
#include "ULuauPlugin.h"
#include "ATeamDisplay.generated.h"

class AActor;
class ATicketManager;
class UAxTextRenderComponent;
class ULuauVM;
class UPrefabComponent;

// shipping size 0x390
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ATeamDisplay : public AActor, public ILuauPlugin, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	// Shipping +0x2A0..+0x2BF: IImGuiDebuggable base (0x20 bytes, after the ILuauPlugin vptr +0x298). See UImGuiDebuggable.h.
	const char* LuauClassName = "teamDisplay";      // shipping +0x2C0 (ctor)
	// shipping +0x2C8 / +0x2D0 / +0x2D8: ModuleState subscriptions made by the BeginPlay ModuleState-ready lambda 0x14538eac0[22284], removed in
	// EndPlay 0x14539eb80[22284] (ModuleState +0x760 / +0x6E8 / +0x700). Names INFERRED.
	FDelegateHandle TeamDisplayStringsChangedHandle; // +0x2C8
	FDelegateHandle TicketManagerSpawnedHandle;      // +0x2D0
	FDelegateHandle TicketManagerRemovedHandle;      // +0x2D8
	UPROPERTY(VisibleDefaultsOnly, Instanced, Category="A2")
	TObjectPtr<UPrefabComponent> ObjectPrefabComp; // 0x02F0
	// CL 31419: Setup's run-once flag (shipping +0x2D0, ctor 0x14542e720). It cannot sit at its shipping offset here: the
	// reconstructed bases end 8 bytes later than shipping (LuauClassName +0x2C8 in CL 31419), so it takes this unused slot.
	bool bIsSetUp = false;
	uint8 Pad_bIsSetUp[7] = {};
	uint64 Unknown2F0 = 0;            // shipping +0x2F0 zeroed by the ctor; use unknown
	UPROPERTY()
	TObjectPtr<ATicketManager> TicketManager; // 0x0308
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UAxTextRenderComponent> DisplayText; // 0x0310
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UAxTextRenderComponent> TeamNameText; // 0x0318
	UPROPERTY()
	TObjectPtr<AActor> TeamDisplay; // 0x0320
	uint64 Unknown318 = 0;            // shipping +0x318 zeroed by the ctor; use unknown
	// shipping +0x320..+0x36F: a TSet/TMap (ctor: MaxBits 128 at +0x34C, FirstFree -1 at +0x350, i.e. a default-constructed TSet).
	// Element: see FA2UnknownStringKeyedSetElement (dtor 0x145349920[22284] empties it with the 48-byte-stride 0x1417db0b0).
	TSet<FA2UnknownStringKeyedSetElement> Unknown320;
	bool Unknown370 = false;          // shipping +0x370 zeroed by the ctor; use unknown
	uint8 Pad_0371[0x07] = {};
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 TeamIndex = 0; // 0x0388

	UFUNCTION()
	static void BindLuauClasses(ULuauVM* luauVM); // thunk 0x1453a73a0
	UFUNCTION()
	void Setup(); // thunk 0x1453af790
	UFUNCTION()
	void UpdateColors(); // thunk 0x1453b0a00


	ATeamDisplay(const FObjectInitializer& ObjectInitializer);
	virtual void BeginPlay() override; // 0x145395180[22284]
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // 0x14539eb80[22284]
};
