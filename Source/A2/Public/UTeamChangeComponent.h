// @wip NOT COMPLETE: see UTeamChangeComponent.cpp line 1 (NetEvents / Luau clusters)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "SandboxEngineTypes.h"
#include "UImGuiDebuggable.h"
#include "ULuauBehavior.h"
#include "ULuauPlugin.h"
#include "UTeamChangeComponentInterface.h"
#include "UTeamChangeComponent.generated.h"

class AModuleSlot;
class AScoreboard;
class ATeamChangeActor;
class ATicketManager;
class AVRAIController;
class ULuauVM;
class USoundBase;

// shipping size 0x530
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UTeamChangeComponent : public ULuauBehavior, public ILuauPlugin, public IImGuiDebuggable, public ITeamChangeComponentInterface
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FTeamSizeChanged, int32, TeamSize, int32, TeamIndex);
	UPROPERTY(BlueprintAssignable)
	FTeamSizeChanged TeamSizeIncreased; // 0x0480
	UPROPERTY(BlueprintAssignable)
	FTeamSizeChanged TeamSizeDecreased; // 0x0490
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<ATeamChangeActor> TeamChangeActor; // 0x04C8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<AModuleSlot> TeamChangeSlot; // 0x04D0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 Arena = 0; // 0x04D8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 TeamSize = 0; // 0x04DC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 TeamMaxSize = 0; // 0x04E0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 TicketNumber = 0; // 0x04E4
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 RequiredTicketNumber = 0; // 0x04E8
	UPROPERTY()
	TArray<TObjectPtr<AVRAIController>> AIControllers; // 0x04F0
	UPROPERTY(Instanced)
	TObjectPtr<UTeamChangeComponent> TeamChange; // 0x0500
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TObjectPtr<ATicketManager> TicketManager; // 0x0508
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TArray<TObjectPtr<AScoreboard>> Scoreboards; // 0x0510
	UPROPERTY(EditAnywhere, Category="A2")
	int32 DebugDrawColor = 0; // 0x0520
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 TeamIndex = 0; // 0x0524
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<USoundBase> TeamChangeSound; // 0x0528

	UFUNCTION()
	static void BindLuauClasses(ULuauVM* LuauVM); // thunk 0x1453a74e0
	UFUNCTION()
	int32 GetTeamSize(); // thunk 0x1453aa060
	UFUNCTION()
	void HandleFiringClearerOverlapOnServer(int32 PlayerIndex) const; // thunk 0x1453aa2d0
	UFUNCTION()
	void HandleFiringSwitcherOverlapOnServer(int32 PlayerIndex) const; // thunk 0x1453aa360
	UFUNCTION()
	void OnTeamSizesChanged(int32 TeamName, int32 InTeamSize, int32 MaxSize); // thunk 0x1453abe30
	UFUNCTION()
	void OnTicketManagerRemoved(); // thunk 0x1453abf40
	UFUNCTION()
	void OnTicketManagerSpawned(ATicketManager* Manager); // thunk 0x1453abf60
	UFUNCTION()
	void PopulateVRPawnTeamChangerArray(); // thunk 0x1453ac490
	UFUNCTION()
	void RemoveSelfFromVRPawnTeamChangersArray(); // thunk 0x1453ac980
	UFUNCTION()
	void UpdateClientsideComponents(); // thunk 0x1453b08f0
	UFUNCTION()
	void UpdateColor(const TArray<FTeamColor>& TeamColors); // thunk 0x1453b0910

	UTeamChangeComponent();
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	// slot 200 0x14544b3f0: Super, the two "_TeamChangeActor_*Overlap_OnServer" listeners on the actor, the module state ticket-manager
	// hooks (handles +0x4B0 / +0x4B8) and the actor's gamemode begun / stopped bindings.
	virtual void LuauSlot196_OnGameDataChanged() override;                                     // slot 196, 0x1453adea0[22284]
	virtual void LuauSlot199_OnPrefabEvent() override;                                        // slot 199, 0x1453b3fa0[22284]
	virtual void LuauSlot200_BindGameData() override;
	virtual void LuauSlot201_UnbindNetVars() override;                                        // slot 201, 0x145432d40
	virtual void LuauSlot203_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties) override; // slot 203, 0x1453a5830[22284]
	virtual void LuauSlot204_BuildDefaults(FNetworkedObject* Defaults) override;              // slot 204, 0x145444ba0
	FDelegateHandle TicketManagerSpawnedHandle; // shipping +0x4B0
	FDelegateHandle TicketManagerRemovedHandle; // shipping +0x4B8

private:
	FDelegateHandle TeamSizesChangedHandle;   // shipping +0x4A0 (UModuleState native delegate +0x718)
	FDelegateHandle WhitelistChangedHandle;   // shipping +0x4A8 (UModuleState native delegate +0x748)
};
