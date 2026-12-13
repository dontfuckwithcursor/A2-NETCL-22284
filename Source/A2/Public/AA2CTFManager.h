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

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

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
};
