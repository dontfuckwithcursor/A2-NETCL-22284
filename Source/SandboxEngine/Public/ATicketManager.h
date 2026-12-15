// @wip (CL 31419 delta)
// NOTE: (mc helper #45) Non-reflected members are placed at their shipping
// NOTE:   offsets (asserts at the end of ATicketManager.cpp); +0x330, +0x401..+0x417, +0x420 and the set at +0x428 are opaque.
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SandboxEngineTypes.h"
#include "UA2PlayerTeamComponent.h"
#include "UImGuiDebuggable.h"
#include "ULuauPlugin.h"
#include "UTeamChangeActorInterface.h"
#include "ATicketManager.generated.h"

class AActor;
class AModuleSlot;
class ATeamDisplay;
class ATicketDispenser;
class ULuauScriptComponent;
class UPrefabComponent;
class USceneComponent;
class UTeamChangeActorInterface;
class UTicketHolder;
class UModuleState;

// shipping size 0x460
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class SANDBOXENGINE_API ATicketManager : public AActor, public ILuauPlugin, public IImGuiDebuggable
{
	GENERATED_BODY()
public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTicketAction, TScriptInterface<ITicketHolder>, Pawn);
	FDelegateHandle TeamSizesChangedHandle;  // shipping +0x2C0[22284], +0x2C8 in CL 31419 (UModuleState::OnTeamSizesUpdated AddLambda in 0x1447acd50; Remove in EndPlay)
	FDelegateHandle TeamColorsChangedHandle; // shipping +0x2C8[22284], +0x2D0 in CL 31419 (UModuleState::OnTeamColorsChanged AddLambda in 0x1447acd50; Remove in EndPlay)
	UPROPERTY()
	TArray<TScriptInterface<ITicketHolder>> LocalCachedVerifiedTicketHolders; // 0x02D8
	UPROPERTY()
	bool bHasCreatedRollbackGamemode = false; // 0x02E8
	UPROPERTY()
	bool bHasInitialized = false; // 0x02E9
	UPROPERTY()
	bool bHasBegunPlay = false; // 0x02EA
	UPROPERTY(ReplicatedUsing=OnRep_Whitelist)
	bool bUseTeam0Whitelist = false; // 0x02EB
	UPROPERTY(ReplicatedUsing=OnRep_Whitelist)
	bool bUseTeam1Whitelist = false; // 0x02EC
	UPROPERTY(ReplicatedUsing=OnRep_Whitelist)
	TArray<FString> WhitelistStrings; // 0x02F0
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, ReplicatedUsing=OnRep_TeamColors, Category="A2")
	TArray<FTeamColor> TeamColors; // 0x0300
	const char* LuauClassName = "ticketManager"; // shipping +0x2F8 (ctor 0x1447a2890)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bUsingArenaSignUp = false; // 0x0318
	UPROPERTY(Instanced)
	TObjectPtr<USceneComponent> DefaultScene; // 0x0320
	UPROPERTY()
	bool bTicketManagerInitialized = false; // 0x0328
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString SlotID; // 0x0330
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_ModuleSlot, Category="A2")
	TObjectPtr<AModuleSlot> ModuleSlot; // 0x0340
	uint8 Pad_0330[0x10] = {}; // shipping +0x330..+0x33F: no user found in ATicketManager code
	UPROPERTY(Instanced)
	TObjectPtr<UPrefabComponent> ObjectPrefabComponent; // 0x0348
	UPROPERTY(BlueprintAssignable, Category="A2")
	FTicketAction TicketSuccess; // 0x0350
	UPROPERTY(BlueprintAssignable, Category="A2")
	FTicketAction TicketFailure; // 0x0360
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bOverrideTicketManagerLimits = false; // 0x0370
	UPROPERTY(BlueprintReadWrite, Replicated, Category="A2")
	float CurrentTicket = 0.f; // 0x0374
	UPROPERTY(BlueprintReadWrite, Replicated, Category="A2")
	float RequiredTicket = 0.f; // 0x0378
	UPROPERTY(BlueprintReadWrite, Replicated, Category="A2")
	TArray<TScriptInterface<ITicketHolder>> TicketHolders; // 0x0380
	UPROPERTY(BlueprintReadWrite, ReplicatedUsing=OnRep_VerifiedTicketHolders, Category="A2")
	TArray<TScriptInterface<ITicketHolder>> VerifiedTicketHolders; // 0x0390
	UPROPERTY()
	bool bBallSimulationNeedsRebuild = false; // 0x03A0
	UPROPERTY(BlueprintReadOnly, Replicated, Category="A2")
	TArray<FText> TeamDisplayStrings; // 0x03A8
	TArray<ATeamDisplay*> TeamDisplays;                                   // shipping +0x3B0 (A2 ATeamDisplay AddUnique(this) on its manager; EndPlay Empty 0x140fc5c50)
	TArray<ATicketDispenser*> TicketDispensers;                           // shipping +0x3C0 (SetTicketVisuals hides each one's TicketVisual +0x2D0; element type INFERRED from that use)
	TArray<TScriptInterface<ITeamChangeActorInterface>> TeamChangers;     // shipping +0x3D0 (16-byte elements; CheckOverlappingPawnTickets uses interface slot 2)
	UPROPERTY()
	TArray<TScriptInterface<ITeamChangeActorInterface>> TeamChangeActors; // 0x03B8
	UPROPERTY()
	TArray<int32> TeamSizes; // 0x03C8
	UPROPERTY()
	TArray<int32> MaxTeamSizes; // 0x03D8
	bool bTicketGiven = false; // shipping +0x400 (set when a ticket is handed out)
	uint8 Pad_0401[0x17] = {}; // shipping +0x404 qword zeroed by the ctor; no other user found
	UPROPERTY()
	TObjectPtr<AActor> TicketManager; // 0x03E8
	uint8 Pad_0420[0x8] = {};  // shipping +0x420 qword zeroed by the ctor; no other user found
	// NOTE: (0x144731820) TSet/TMap at +0x428 (Data +0x428, AllocationFlags +0x438, FirstFreeIndex +0x458, Hash +0x468, HashSize +0x470).
	// Sparse element stride 0x30, so the value is 0x28 bytes; the dtor frees only a heap pointer at value +0 (e.g. TMap<FString, FVector>).
	// No user outside the ctor 0x1447a2890 and the dtor, so the type is unknown and the storage is opaque (not freed here).
	uint8 Pad_0428[0x50] = {};
	bool Unknown478 = false;   // shipping +0x478 byte zeroed by the ctor; no other user found
	uint8 Pad_0479[0x7] = {};
	UPROPERTY(Instanced)
	TObjectPtr<ULuauScriptComponent> LuauComp; // 0x0450
	UPROPERTY(EditAnywhere, Category="A2")
	int32 DebugDrawColor = 0; // 0x0458

	// 0x1447a2890 (default ctor: AActor::AActor() 0x1434e0cc0)
	ATicketManager();
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void BeginPlay() override;                                       // slot 114, 0x1447afd00
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 115, 0x1447b9660

	// (mc helper #35) Per-world ticket-manager registry: shipping global TMap 0x1496906b0 (not a member; static init/atexit 0x1472b1200[22284]).
	// Written by the ModuleState-ready lambda of OnRep_ModuleSlot (0x1447acd50, add at 0x144719382[22284]) and by EndPlay (0x1447b9660,
	// remove at 0x14471f352[22284]). Read by GetTicketManagers (0x1447c39f0). Key = GetWorldRegistryKey(World).
	static TMap<int32, TArray<ATicketManager*>> TicketManagersByWorld;
	// 0x1447c39f0 (7 callers): copy of the registry entry for World, empty when there is none.
	static TArray<ATicketManager*> GetTicketManagers(const UWorld* World);
	// Inlined at 0x1447acd50 / 0x1447b9660 / 0x1447c39f0: -10 for no world or an Editor world, -11 for EditorPreview, otherwise
	// from the game instance's world context: Game -2, Editor -1, PIE its PIEInstance, anything else -10.
	static int32 GetWorldRegistryKey(const UWorld* World);
	// (mc helper #45) shipping global 0x149d25c10 (atexit 0x1472B17D0[22284]): RunTicketManagerTests executes it. Bound by the A2 module
	// (UTicketManagerSpawnerComponent ctor 0x145430140). Name INFERRED.
	static TDelegate<bool(ATicketManager*)> TicketManagerTestsDelegate;
	// (mc #55) 0x14471B130[22284] (not a UFUNCTION; 5 callers, among them the A2 ticket-manager test 0x1453BBE90[22284]). Verifies a holder that
	// already has a ticket (CurrentTicket <= RequiredTicket and != -1) on TeamIndex, or moves an already-verified holder to TeamIndex.
	// Name INFERRED.
	bool CheckTicket(TScriptInterface<ITicketHolder> Pawn, int32 TeamIndex, bool bCheckOverlapping, bool bSilent);

	UFUNCTION()
	void AddToTicketHolders(const TScriptInterface<ITicketHolder>& Pawn); // thunk 0x1447346d0
	UFUNCTION()
	void AddToVerifiedTicketHolders(const TScriptInterface<ITicketHolder>& Pawn); // thunk 0x144734770
	UFUNCTION()
	void AlertAllTicketHolders(); // thunk 0x144734810
	UFUNCTION()
	void CheckOverlappingPawnTickets(const TScriptInterface<ITicketHolder>& PawnToIgnore); // thunk 0x144734830
	UFUNCTION()
	void CheckTicketSuccess(TScriptInterface<ITicketHolder> Pawn, int32 TeamIndex, AModuleSlot* Slot, bool bSilent); // thunk 0x1447348d0
	UFUNCTION()
	bool CheckWhitelist(int32 TeamIndex, const FString& PlayerName); // thunk 0x144734a70
	UFUNCTION()
	void CompareAndAdjustTeamColors(const FTeamColor& CompareColor, FTeamColor& AdjustColor); // thunk 0x144734b60
	UFUNCTION()
	void EmitStatEventForAllPlayers(const FString& String, int32 I); // thunk 0x144734d20
	UFUNCTION()
	void EmitStatEventForAllPlayersOnTeam(int32 TeamIndex, const FString& String, int32 I); // thunk 0x144734e00
	UFUNCTION()
	void GenerateTeamDisplayStrings(); // thunk 0x144734f20
	UFUNCTION(BlueprintCallable, Category="A2")
	uint8 GetMaxPlayerCount(int32 TeamIndex); // thunk 0x144734f40
	UFUNCTION(BlueprintCallable, Category="A2")
	uint8 GetTeamPlayerCount(int32 TeamIndex); // thunk 0x144734fe0
	UFUNCTION(BlueprintCallable, Category="A2")
	bool GiveAndCheckTicket(TScriptInterface<ITicketHolder> Pawn, int32 TeamIndex, bool bIsSilent, bool bCheckOverlapping); // thunk 0x144735080
	UFUNCTION(BlueprintCallable, Category="A2")
	bool GiveTicket(TScriptInterface<ITicketHolder> Pawn, bool bSilent); // thunk 0x144735240
	UFUNCTION(BlueprintCallable, Category="A2")
	bool HandleClearTeam(TScriptInterface<ITicketHolder> Pawn, bool bResetCurrentTicket, bool bSilent, bool bPawnBeingDestroyed, bool bResetPawnCollision); // thunk 0x144735350
	UFUNCTION(BlueprintCallable, Category="A2")
	void KickOutLocalPlayerIfNotOnAllowList(); // thunk 0x144735530
	UFUNCTION(BlueprintCallable, Category="A2")
	void KickOutSpecificPlayer(const TScriptInterface<ITicketHolder>& Pawn); // thunk 0x144735550
	UFUNCTION()
	void OnConfigChanged(); // thunk 0x1447355f0
	UFUNCTION()
	void OnRep_ModuleSlot(); // thunk 0x144735610
	UFUNCTION()
	void OnRep_TeamColors(); // thunk 0x144735630
	UFUNCTION()
	void OnRep_VerifiedTicketHolders(); // thunk 0x144735650
	UFUNCTION()
	void OnRep_Whitelist(); // thunk 0x144735670
	UFUNCTION()
	bool RemoveFromTicketHolders(const TScriptInterface<ITicketHolder>& Pawn); // thunk 0x144735690
	UFUNCTION()
	bool RemovePawnFromVerifiedTicketHolders(const TScriptInterface<ITicketHolder>& Pawn); // thunk 0x144735740
	UFUNCTION()
	bool RunTicketManagerTests(); // thunk 0x1447357f0
	UFUNCTION()
	void SetQuestCompletedForAllPlayers(const FString& String); // thunk 0x144735820
	UFUNCTION()
	void SetQuestCompletedForAllPlayersOnTeam(int32 TeamIndex, const FString& String); // thunk 0x1447358c0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetTeamColors(const FTeamColor& HomeTeam, const FTeamColor& AwayTeam, const uint8 TeamColorToPrioritize); // thunk 0x1447359a0
	UFUNCTION()
	void ShuffleTeams(); // thunk 0x144735bb0
	UFUNCTION(BlueprintCallable, Category="A2")
	void UpdateTeamSizes(); // thunk 0x144735ca0

private:
	// 0x1447c7530: called by BeginPlay, the OnRep_ModuleSlot thunk and OnRep_TeamColors. Name INFERRED.
	void InitializeFromModuleSlot();
	// Body of the ModuleState-ready lambda 0x1447acd50. Name INFERRED.
	void OnModuleStateReady(UModuleState* State);
	// 0x14472C610[22284]: OnRep_Whitelist's target. Name INFERRED.
	void BroadcastWhitelistChanged();
	// 0x144728CB0[22284]: UpdateTeamSizes and the UModuleState::OnTeamSizesUpdated handler (0x144719140[22284]). Name INFERRED.
	void ApplyTeamSizes(const TArray<int32>& NewTeamSizes, TArray<int32> NewMaxTeamSizes);
public: // called by ULoadedGameMode::SpawnTicketManager
	// CL 31419 0x1447af3e0 (caller 0x1447c76e0). Name INFERRED. MaxTeamSizes = NewMaxTeamSizes; RequiredTicket grows by the change in the summed sizes.
	void SetMaxTeamSizes(const TArray<int32>& NewMaxTeamSizes);
	// CL 31419 0x1447c76e0 (caller ULoadedGameMode::SpawnTicketManager 0x14477df70). Name INFERRED.
	void InitializeTeamSizes(const TArray<int32>& NewMaxTeamSizes);
private:
	// 0x1447dab10: called by ApplyTeamSizes. Name INFERRED.
	void UpdateTeamColorPriority(const TArray<int32>& OldTeamSizes);
};
