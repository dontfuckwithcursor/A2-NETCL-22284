// @wip (CL 31419 delta)
// (mc helper #30) Added: ctor, BeginPlay/EndPlay overrides, non-reflected members (IImGui tail, +0x2C0..+0x2D8, +0x308..+0x360), visibility helper.
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UImGuiDebuggable.h"
#include "ULuauPlugin.h"
#include "AWhitelistDisplay.generated.h"

class AActor;
class ATicketManager;
class UAxTextRenderComponent;
class ULuauVM;
class UModuleState;
class USceneComponent;

// shipping size 0x378
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AWhitelistDisplay : public AActor, public ILuauPlugin, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	// Shipping +0x2A0..+0x2BF: IImGuiDebuggable base (0x20 bytes, after the ILuauPlugin vptr +0x298). See UImGuiDebuggable.h.
	const char* LuauClassName = "whitelistDisplay"; // shipping +0x2C0 (ctor)
	FDelegateHandle ModuleStateHandle;               // shipping +0x2D0 (static_assert): OnWhitelistChanged registration, removed in EndPlay
	FDelegateHandle TicketManagerSpawnedHandle;      // CL 31419: the BeginPlay module-state lambda's OnTicketManagerSpawned registration (never removed)
	FDelegateHandle TicketManagerRemovedHandle;      // CL 31419: the BeginPlay module-state lambda's OnTicketManagerRemoved registration (never removed)
	UPROPERTY(Instanced)
	TObjectPtr<USceneComponent> RootScene; // 0x02E8
	UPROPERTY()
	TObjectPtr<ATicketManager> TicketManager; // 0x02F0
	UPROPERTY(VisibleDefaultsOnly, Instanced, Category="A2")
	TObjectPtr<UAxTextRenderComponent> Team0DisplayText; // 0x02F8
	UPROPERTY(VisibleDefaultsOnly, Instanced, Category="A2")
	TObjectPtr<UAxTextRenderComponent> Team1DisplayText; // 0x0300
	UPROPERTY()
	TObjectPtr<AActor> WhitelistDisplay; // 0x0308
	uint64 Unknown308 = 0;            // shipping +0x308 zeroed by the ctor; use unknown
	// shipping +0x310..+0x35F: a default-constructed TSet (ctor 0x14542eb40: MaxBits 128 at +0x33C, FirstFree -1 at +0x340).
	// Element: see FA2UnknownStringKeyedSetElement (dtor 0x1453b8c70 empties it with the 48-byte-stride 0x1417db0b0).
	TSet<FA2UnknownStringKeyedSetElement> Unknown310;
	bool Unknown360 = false;          // shipping +0x360 zeroed by the ctor; use unknown
	uint8 Pad_0361[0x07] = {};
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 TeamIndex = 0; // 0x0370

	UFUNCTION()
	static void BindLuauClasses(ULuauVM* luauVM); // thunk 0x1453d38f0
	UFUNCTION()
	void OnDisplayChanged(bool bUseTeam0Whitelist, bool bUseTeam1Whitelist, const TArray<FString>& WhitelistStrings); // thunk 0x1453d3d30
	UFUNCTION()
	void UpdateColors() const; // thunk 0x1453d4520

	AWhitelistDisplay(const FObjectInitializer& ObjectInitializer);

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	// 0x1453c0cd0[22284]: shows/hides the root and both texts.
	void SetDisplayVisible(bool bVisible);
	void HandleModuleStateReady(UModuleState* State); // CL 31419 0x145430620
};
