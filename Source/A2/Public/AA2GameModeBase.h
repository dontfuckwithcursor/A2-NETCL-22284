// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Containers/CircularBuffer.h"
#include "A2Types.h"
#include "GameFramework/GameModeBase.h"
#include "UObject/NoExportTypes.h"
#include "AA2GameModeBase.generated.h"

class AA2SpawnCheckpointActor;
class AActor;
class ADiscEntity;
class APawn;
class APlayerController;
class APlayerRenderer;
class UNetVarsManager;

// 0x149d7b840 (AA2GameModeBase::BeginPlay): the world the Iris sphere prioritizer uses for config lookups.
extern A2_API UWorld* GA2PrioritizationWorld;

// shipping size 0x458
UCLASS(Blueprintable, BlueprintType, Config=Game, Transient, NotPlaceable)
class A2_API AA2GameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<AActor> AIControllerClass; // 0x0338
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<AActor> AIPlayerClass; // 0x0340
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<APawn> pawnClass; // 0x0350
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<APawn> loadingPawnClass; // 0x0358
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<ADiscEntity> tackleBallClass; // 0x0360
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<ADiscEntity> golfBallClass; // 0x0368
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<APlayerRenderer> playerRendererClass; // 0x0370
	UPROPERTY(EditAnywhere, Category="A2")
	TArray<FObjectPoolSettings> PoolClasses; // 0x0378
	UPROPERTY()
	TMap<TObjectPtr<APlayerController>, FTransform> ControllerDesiredPosition; // 0x0388
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<UNetVarsManager> netVarsManager; // 0x03D8
	UPROPERTY()
	TArray<TObjectPtr<AActor>> AllPlayerStarts; // 0x0408
	UPROPERTY()
	TArray<TObjectPtr<AActor>> NormalPlayerStarts; // 0x0418
	UPROPERTY()
	TArray<TObjectPtr<AActor>> StressTestPlayerStarts; // 0x0428
	UPROPERTY(Transient)
	TObjectPtr<AA2SpawnCheckpointActor> ActiveSpawnCheckpoint; // 0x0450

	UFUNCTION(BlueprintCallable, Category="A2")
	void ExitLoadingPawn(APlayerController* PlayerController); // thunk 0x145319450

	AA2GameModeBase(); // shipping 0x14542a560 (FObjectInitializer::Get(), vtable 0x14847bc10[22284])

	virtual void BeginPlay() override;                                       // slot 114, 0x1453dc730[22284]
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 115, 0x1453e8050[22284]
	virtual void Tick(float DeltaSeconds) override;                          // slot 158, 0x1453f8d90[22284]
	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override; // slot 239, 0x1453ed9e0[22284]
	virtual void PreLogin(const FString& Options, const FString& Address, const FUniqueNetIdRepl& UniqueId, FString& ErrorMessage) override; // slot 262, 0x1453f2470[22284]
	virtual void PostLogin(APlayerController* NewPlayer) override;           // slot 265, 0x1453f20b0[22284]
	virtual void Logout(AController* Exiting) override;                      // slot 267, 0x1453efc50[22284]
	virtual APlayerController* SpawnPlayerController(ENetRole InRemoteRole, const FString& Options) override; // slot 269, 0x1453f7d60[22284]
	virtual FString InitNewPlayer(APlayerController* NewPlayerController, const FUniqueNetIdRepl& UniqueId, const FString& Options, const FString& Portal) override; // slot 282, 0x145442410

	// Non-reflected members (shipping offsets)
	int32 PlayerIndexCounter = 0;            // shipping +0x340 (last PlayerIndex handed out by SetupPlayerAfterLogin; wraps 1..254)
	// (mc #55) 0x145440ea0 (3 callers, e.g. the ticket-manager test 0x1453BBE90[22284]; SetupPlayerAfterLogin inlines the same loop):
	// advances PlayerIndexCounter to the next index with no AVRPawn::GetPlayerByID match. Name INFERRED.
	uint8 GetNextFreePlayerIndex();
	TCircularBuffer<float> FrameTimeHistory{256, 0.011f}; // shipping +0x3D0 (IndexMask) / +0x3D8 (Elements): 256 x 0.011f
	bool bPlayerStartsInitialized = false;   // shipping +0x3E8 (set by InitializePlayerStarts once any APlayerStart was found)
	int32 NextPlayerStartIndex = 0;          // shipping +0x420 (round-robin cursor of ChoosePlayerStart; 8-byte slot in shipping)
	bool bOnlineDelegatesBound = false;      // shipping +0x428
	FDelegateHandle SessionJoinCompleteHandle; // shipping +0x430 (UA2SessionSubsystem::OnA2SessionJoinComplete)
	FDelegateHandle DisplayNameChangedHandle;  // shipping +0x438 (UA2AuthSubsystem::OnDisplayNameChanged)

private:
	void HandleSessionJoinComplete(bool bWasSuccessful, const FA2SessionSearchResult& JoinedSession); // shipping 0x1453ec380[22284]
	void HandleDisplayNameChanged(const FString& NewName);                                            // shipping 0x1453ec130[22284]
public:
	void SetupPlayerAfterLogin(APlayerController* NewPlayer); // shipping 0x1453f8340[22284] (also called by ASpectatorCameraManagerPawn)
	// CL 31419 0x145454310 (A2GameModeBase.cpp:424, new in 31419; called by USpectatorManager::TakeOwnership): spawns the configured spectator
	// pawn at the identity transform and possesses it with Controller.
	void SpawnSpectatorPawn(APlayerController* Controller);
private:
	void InitializePlayerStarts();                            // shipping 0x1453e1de0[22284]
	AActor* ChoosePlayerStart(const TArray<TObjectPtr<AActor>>& PlayerStarts, int32& InOutIndex) const; // shipping 0x1453eb210[22284]
};
