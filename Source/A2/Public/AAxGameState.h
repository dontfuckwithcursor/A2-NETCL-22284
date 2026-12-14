// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/GameStateBase.h"
#include "NetVarRef.h"
#include "AAxGameState.generated.h"

class AAxPlayerState;
class ABallSimManager;
class AObjectPoolingManager;
class UA2AnnouncementManagerComponent;
class UA2CharacterSceneManagerComponent;
class UA2GameObjectSceneManagerComponent;
class UA2GamemodeOptimizerManagerComponent;
class UA2MusicManagerComponent;
class UA2SoundComponent;
class UA2SpeakerManagerComponent;
class UAxBatchRenderingManagerComponent;
class UExclusionVolumeManagerComponent;
class UHUDIndicatorManagerComponent;
class UPropMovementManagerComponent;
class UReactiveHitManagerComponent;
class UVoipComponentManager;
class UVoipInputComponent;

// shipping size 0x440
UCLASS(Blueprintable, BlueprintType, Config=Game, NotPlaceable)
class A2_API AAxGameState : public AGameStateBase
{
	GENERATED_BODY()
public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGameWorldReady);
	// Non-reflected; first own members. CL 31419: AGameStateBase is 0x2F8 (reflection) instead of 0x2F0, so these sit at +0x2F8 / +0x2F9
	// (ctor 0x14542c7a0 `mov word [rdi+0x2f8],0`); the UE_A2 engine's AGameStateBase keeps the CL 22284 size (D-31419-ENGINE).
	bool bWorldReadyPending = false; // shipping +0x2F8 (consumed in Tick 0x1454577c0 once NetVars is ready)
	bool bPullUpPending = false;     // shipping +0x2F9 (CL 31419, name inferred: set once the world is ready; Tick pulls the game up when NetVars reports IsClientDoneSyncing)
	UPROPERTY()
	FOnGameWorldReady OnGameWorldReady; // 0x0300
	UPROPERTY(ReplicatedUsing=NotifyReplicatedServerTimings)
	TArray<float> ServerTimings; // 0x0310
	UPROPERTY(ReplicatedUsing=NotifyReplicatedServerCounters)
	TArray<float> ServerCounters; // 0x0320
	UPROPERTY(ReplicatedUsing=NotifyReplicatedServerActorCount)
	int32 ServerActorCount = 0; // 0x0330
	UPROPERTY(ReplicatedUsing=NotifyReplicatedServerPlayerControllerCount)
	int32 ServerPlayerControllerCount = 0; // 0x0334
	UPROPERTY(ReplicatedUsing=NotifyReplicatedServerAIControllerCount)
	int32 ServerAIControllerCount = 0; // 0x0338
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UAxBatchRenderingManagerComponent> BatchRenderingManagerComponent; // 0x0340
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UA2CharacterSceneManagerComponent> CharacterSceneManagerComponent; // 0x0348
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UA2GameObjectSceneManagerComponent> GameObjectSceneManagerComponent; // 0x0350
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UPropMovementManagerComponent> PropMovementManagerComponent; // 0x0358
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UHUDIndicatorManagerComponent> HUDIndicatorManagerComponent; // 0x0360
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UExclusionVolumeManagerComponent> ExclusionVolumeManagerComponent; // 0x0368
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UA2GamemodeOptimizerManagerComponent> GamemodeOptimizerManagerComponent; // 0x0370
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UReactiveHitManagerComponent> ReactiveHitManagerComponent; // 0x0378
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<AObjectPoolingManager> ObjectPoolingManager; // 0x0380
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UVoipComponentManager> VoipComponentManager; // 0x0388
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SpeakerManagerComponent> SpeakerManagerComponent; // 0x0390
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2AnnouncementManagerComponent> AnnouncementManagerComponent; // 0x0398
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> GaiaAnnouncerSoundComponent; // 0x03A0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UVoipInputComponent> RemoteGodVoiceSoundComponent; // 0x03A8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UVoipInputComponent> LocalGodVoiceSoundComponent; // 0x03B0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2MusicManagerComponent> MusicManagerComponent; // 0x03B8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> GeneralStationMusicComponent; // 0x03C0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> DriftballDistrictMusicComponent; // 0x03C8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> ParkourDistrictMusicComponent; // 0x03D0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> ClubDistrictMusicComponent; // 0x03D8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> DelayedMusicSource; // 0x03E0

	// Non-reflected (layout: nfix #1; names inferred). BeginPlay 0x1453dd6b8[22284] calls 0x1453d3640[22284](&Out, this, ...) and stores the
	// 0x20-byte result {uint64 @0, int32 @8, FString @0x10} here (0x1453dd6c9[22284] / 0x1453dd6d4[22284] / FString move into +0x3E0);
	// EndPlay hands a copy to 0x14545b3b0 (the NetVars unregister also used by AVRPawn / UA2OutOfBoundsComponent).
	// The ctor does not store +0x3D0/+0x3D8; it constructs the FString from an empty TEXT("") (0x1453d5f38[22284] -> 0x140fcdf50, 0x1473e7c90).
	FNetVarSubscriptionHandle VisualizePriorityPropsSubscription; // shipping +0x3D0..+0x3EF (config.gameStateSettings.visualizePriorityProps)
	UPROPERTY(Transient)
	TObjectPtr<ABallSimManager> BallSimManager; // 0x03E8

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	AAxGameState();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void PostInitializeComponents() override;
	virtual void HandleBeginPlay() override;
	virtual void OnRep_ReplicatedHasBegunPlay() override;
	virtual void Tick(float DeltaSeconds) override; // 0x1453f8eb0[22284]

	/** Native tick function (DiagnosticMessage "AAxGameState::FAxTickFunction", vtable off_14847D438). Ticks the AAMass entity system. */
	struct FAxTickFunction : public FTickFunction
	{
		AAxGameState* Target = nullptr; // +0x28
		virtual void ExecuteTick(float DeltaTime, ELevelTick TickType, ENamedThreads::Type CurrentThread, const FGraphEventRef& MyCompletionGraphEvent) override;
		virtual FString DiagnosticMessage() override;
		virtual FName DiagnosticContext(bool bDetailed) override;
	};

	/** Non-reflected state (offsets from the shipping binary). bWorldReadyPending (+0x2F0) and NetVarRegistration* (+0x3D0..) are declared above. */
	FAxTickFunction AxTickFunction; // shipping +0x3F0 (ctor 0x1453d5fb6[22284]; Target +0x418)

	/** CL 31419 0x14545a160 (name INFERRED): the pre-physics frame tick run by AxTickFunction. */
	void TickPrePhysics(float DeltaTime, ETickingGroup TickGroup);

	UFUNCTION()
	void EmitOnWorldReadyEvent(); // thunk 0x14531d550
	UFUNCTION(BlueprintPure, Category="A2")
	TArray<AAxPlayerState*> GetPlayerStates() const; // thunk 0x14531d8c0
	UFUNCTION()
	void NotifyReplicatedServerActorCount(); // thunk 0x14531db40
	UFUNCTION()
	void NotifyReplicatedServerAIControllerCount(); // thunk 0x14531db40
	UFUNCTION()
	void NotifyReplicatedServerCounters(); // thunk 0x14531db40
	UFUNCTION()
	void NotifyReplicatedServerPlayerControllerCount(); // thunk 0x14531db40
	UFUNCTION()
	void NotifyReplicatedServerTimings(); // thunk 0x14531db40
};
