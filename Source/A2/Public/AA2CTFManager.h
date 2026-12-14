// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AA2CTFManager.generated.h"

class AA2CTFBase;
class AA2CTFInclusionVolume;
class ACTFBall;
class AModuleSlot;
class AVRPawn;
class UA2ReplicatedTimerComponent;
class UModuleState;

// shipping size 0x418
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2CTFManager : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable)
	FCTFDelegate OnBeginSetup; // 0x02A0
	UPROPERTY(BlueprintAssignable)
	FCTFFlagDelegate OnFlagPlanted; // 0x02B0
	UPROPERTY(BlueprintAssignable)
	FCTFDelegate OnBeginPreGameCountdown; // 0x02C0
	UPROPERTY(BlueprintAssignable)
	FCTFDelegate OnPreGameCancelled; // 0x02D0
	UPROPERTY(BlueprintAssignable)
	FCTFDelegate OnBeginGame; // 0x02E0
	UPROPERTY(BlueprintAssignable)
	FOnCTFMatchEndedDelegate OnGameEnd; // 0x02F0
	UPROPERTY(BlueprintAssignable)
	FCTFTeamMemberDelegate OnJoinedTeam; // 0x0300
	UPROPERTY(BlueprintAssignable)
	FCTFTeamMemberDelegate OnLeftTeam; // 0x0310
	UPROPERTY(BlueprintAssignable)
	FCTFDelegate OnCTFIdle; // 0x0320
	UPROPERTY(BlueprintAssignable)
	FCTFDelegate OnStaleSetupWarning; // 0x0330
	UPROPERTY(BlueprintAssignable)
	FCTFDelegate OnStaleSetup; // 0x0340
	UPROPERTY(BlueprintAssignable)
	FCTFTeamDelegate OnTeamScored; // 0x0350
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Replicated, Category="A2")
	FA2CTFMatchConfig MatchConfig; // 0x0360
	UPROPERTY(EditAnywhere, BlueprintReadOnly, ReplicatedUsing=OnRep_TeamConfigs, Category="A2")
	TArray<FA2CTFTeamConfig> TeamConfigs; // 0x0398
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<AModuleSlot> ModuleSlot; // 0x03A8
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="A2")
	TSoftObjectPtr<AA2CTFInclusionVolume> FlagInclusionVolume; // 0x03B0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UA2ReplicatedTimerComponent> PreGameCountdownTimer; // 0x03D8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UA2ReplicatedTimerComponent> GameTimer; // 0x03E0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UA2ReplicatedTimerComponent> PostGameTimer; // 0x03E8
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, ReplicatedUsing=OnRep_TeamRuntimes, Category="A2")
	TArray<FA2CTFTeamRuntime> TeamRuntimes; // 0x03F0
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_GameState, Category="A2")
	ECTFGameState GameState; // 0x0400
	UPROPERTY(Replicated)
	ECTFGameEndReason EndReason; // 0x0401

	AA2CTFManager();
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void BeginPlay() override;                // slot 114, 0x145433b60
	virtual void PostInitializeComponents() override; // slot 164, 0x14544b1e0

	UFUNCTION(NetMulticast, Reliable)
	void BroadcastStaleSetup(); // thunk 0x1434525e0
	UFUNCTION(NetMulticast, Reliable)
	void BroadcastStaleSetupWarning(); // thunk 0x14349d700
	UFUNCTION(BlueprintPure, Category="A2")
	TArray<AA2CTFBase*> GetAllBases() const; // thunk 0x145314040
	UFUNCTION(BlueprintPure, Category="A2")
	TArray<ACTFBall*> GetAllFlags() const; // thunk 0x1453140c0
	UFUNCTION(BlueprintPure, Category="A2")
	FA2CTFTeamConfig GetTeamConfigFromIndex(int32 TeamIndex); // thunk 0x145314500
	UFUNCTION(BlueprintPure, Category="A2")
	FA2CTFTeamRuntime GetTeamRuntimeFromIndex(int32 TeamIndex); // thunk 0x145314680
	UFUNCTION()
	void HandleConfigChanged(); // thunk 0x145314760
	UFUNCTION(BlueprintPure, Category="A2")
	bool IsOnTeam(int32 TeamIndex, const AVRPawn* Pawn) const; // thunk 0x1453147e0
	UFUNCTION(BlueprintCallable, Category="A2")
	void JoinTeam(int32 TeamIndex, AVRPawn* Pawn); // thunk 0x1453148b0
	UFUNCTION(BlueprintCallable, Category="A2")
	void LeaveTeam(int32 TeamIndex, AVRPawn* Pawn); // thunk 0x145314980
	UFUNCTION()
	void OnCountdownTimerComplete(); // thunk 0x145314a50
	UFUNCTION()
	void OnGameTimerComplete(); // thunk 0x145314f30
	UFUNCTION()
	void OnPostGameTimerComplete(); // thunk 0x145315210
	UFUNCTION()
	void OnRep_GameState(ECTFGameState OldState); // thunk 0x145315230
	UFUNCTION()
	void OnRep_TeamConfigs(); // thunk 0x1453152b0
	UFUNCTION()
	void OnRep_TeamRuntimes(const TArray<FA2CTFTeamRuntime>& OldTeamRuntimes); // thunk 0x1453152d0

	// ---- non-reflected (CL 31419; names INFERRED) ----
	/** 0x14545a350: logs the transition, GameState = NewState (rep index 13 dirty), then HandleGameStateChanged(old). */
	void SetGameState(ECTFGameState NewState);
	/** 0x145441b40 (also OnRep_GameState): pending config re-apply on authority + the state-transition broadcasts. */
	void HandleGameStateChanged(ECTFGameState OldState);
	/** 0x145454d60 (callers OnGameTimerComplete and the flag scoring path): enters PostGame. */
	void StartPostGame();
	/** 0x14544e0a0 (caller OnPostGameTimerComplete): clears teams and flags, back to Idle. */
	void ResetToIdle();
	/** 0x14545c710 (OnRep_TeamConfigs, OnRep_TeamRuntimes): refreshes every flag. */
	void RefreshAllFlags();
	/** 0x1454392d0: team exists, has room (bCapTeamSizes) and the pawn's player name is allow-listed. */
	bool CanJoinTeam(int32 TeamIndex, const AVRPawn* Pawn) const;
	/** 0x1454404e0: TeamConfigs[i].TeamIndex of the first runtime team with a locally controlled member, or -1. */
	int32 GetLocalPlayerTeamIndex() const;
	/** 0x14543aad0 (caller AA2CTFBase::OnEnteredTeamBoundary, InGame only): scores when a flag reaches a base ("Checking if there is a score"). */
	void CheckForScore(ACTFBall* Flag, AA2CTFBase* EnteredBase);
	/** 0x14544d470 (module-ready lambdas 0x145439260 / 0x145430e70): applies the module's "Config" variables; deferred while not Idle. */
	void ApplyModuleConfig(UModuleState* State);

	/** 0x14544f600 (UA2CTFParticipantComponent join 0x14547ceb0): adds the pawn to the team runtime, may start the pre-game. */
	void AddPawnToTeam(int32 TeamIndex, AVRPawn* Pawn);
	/** 0x14544f7c0 (participant leave 0x14547d0a0): removes the pawn; an emptied team forfeits the match or cancels the pre-game. */
	void RemovePawnFromTeam(int32 TeamIndex, AVRPawn* Pawn);
	/** 0x14544f170 (CheckForScore): one point for ScoringTeam, then the score sequence or the end of the match. */
	void ScoreFlag(int32 ScoringTeam, AA2CTFBase* ScoringBase, ACTFBall* Flag);
	/** 0x1454550f0: "Starting Setup", arms the stale-setup timer, GameState = Setup. */
	void StartSetup();
	/** 0x145454e80: "Starting Pregame countdown", GameState = PreGame. */
	void StartPreGame();
	/** 0x145432330: every team has members and every one of its flags has a base. */
	bool AreAllTeamsReady() const;
	/** 0x145439440: a planted base of any flag lies within MinimumDistanceBetweenBases of Location (Flag unused). */
	bool IsTooCloseToExistingBase(const ACTFBall* Flag, const FVector& Location) const;
	/** 0x145443180: Pawn is a member of a team other than the one owning Flag. */
	bool IsPawnOnEnemyTeamOfFlag(const ACTFBall* Flag, const AVRPawn* Pawn) const;
	/** 0x145440bd0: TeamConfigs[...].TeamColor, black when the team does not exist. */
	FColor GetTeamColor(int32 TeamIndex) const;
	/** 0x145454a20 (timer, StaleSetupTimerHandle): "Firing Stale Setup Warning". */
	void OnStaleSetupWarningTimer();
	/** 0x145452fc0 (timer, StaleSetupTimerHandle): "Resetting due to stale setup". */
	void OnStaleSetupTimer();

	FTimerHandle StaleSetupTimerHandle; // shipping +0x408 (name INFERRED): StartSetup / OnStaleSetupWarningTimer, cleared by StartPreGame
	bool bConfigChangePending = false;  // shipping +0x410 (set when the config changes outside Idle)
};
