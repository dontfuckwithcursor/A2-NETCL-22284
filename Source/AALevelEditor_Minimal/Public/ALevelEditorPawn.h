// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AALevelEditor_MinimalTypes.h"
#include "GameFramework/Pawn.h"
#include "LuauTypes.h"
#include "ALevelEditorPawn.generated.h"

class APawn;
class APlayerController;
class UA2PlayerQuestComponent;
class UCameraComponent;
class UFloatingPawnMovement;
class UInputAction;
class UInputMappingContext;
class ULevelEditorConfiguration;
class UNetEventsBridge;
class UNetVarsBridge;
class USphereComponent;

// shipping size 0x460
UCLASS(Blueprintable, BlueprintType, Config=Game)
class AALEVELEDITOR_MINIMAL_API ALevelEditorPawn : public APawn
{
	GENERATED_BODY()
public:
	ALevelEditorPawn(); // ctor 0x1453094c0
	UPROPERTY(EditDefaultsOnly, Instanced, Category="A2")
	TObjectPtr<USphereComponent> RootCollision; // 0x03B0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<ULevelEditorConfiguration> MainConfiguration; // 0x03B8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UFloatingPawnMovement> MovementComponent; // 0x03E8
	UPROPERTY()
	TObjectPtr<APawn> VRPawn; // 0x03F0
	UPROPERTY(Instanced)
	TObjectPtr<UNetVarsBridge> MyNetVarBridge; // 0x03F8
	UPROPERTY(Instanced)
	TObjectPtr<UNetEventsBridge> MyNetEventBridge; // 0x0400
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputMappingContext> inputMapping; // 0x0410
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UInputAction> inputToggleDebugCam; // 0x0418
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UCameraComponent> FollowCamera; // 0x0420
	UPROPERTY(ReplicatedUsing=OnRep_Data)
	FReplicatedLevelEditorTransformData RepData; // 0x0428
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2PlayerQuestComponent> PlayerQuestComponent; // 0x0458

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // slot 62, 0x14530b430
	virtual void Tick(float DeltaSeconds) override;  // slot 158, 0x14530ca90
	virtual void Restart() override;                 // slot 249, 0x14530bbd0
	virtual void PawnClientRestart() override;       // slot 250, 0x14530ba30

	// 0x14530b4f0 (called by PawnClientRestart on the locally controlled pawn). Name INFERRED.
	void EnterLevelEditor();
	// 0x1452d7b70[22284]: 1 s looping timer callback set by EnterLevelEditor. Name INFERRED.
	void RequestWorldTimeTick();

	// shipping +0x3E0 (non-reflected): set once by EnterLevelEditor 0x14530b4f0; EndPlay 0x14530aa80 broadcasts
	// ULevelEditorMinimalSubsystem::OnLevelEditorPawnEnded only when set. Name INFERRED.
	bool bEnteredLevelEditor = false;

	UFUNCTION(Client, Reliable)
	void Client_FailedLock(const FString& idx); // thunk 0x145307a60
	UFUNCTION(Client, Reliable)
	void Client_GetRemoteLogs(const FSharableLogBunch& LogBunch) const; // thunk 0x145307b00
	UFUNCTION(Client, Reliable)
	void Client_GetRemoteRefs(const FSharableLuauLogRefBunch& LogBunch) const; // thunk 0x145307d70
	UFUNCTION(Client, Reliable)
	void Client_LockedObject(const FString& idx); // thunk 0x145307fb0
	UFUNCTION(Client, Reliable)
	void Client_ObjectUnlocked(const FString& idx); // thunk 0x145308050
	UFUNCTION(Client, Reliable)
	void Client_ReturnEditSessionData(const FString& SlotID, const TArray<uint8>& ArtifactData) const; // thunk 0x1453080f0
	UFUNCTION(Client, Reliable)
	void Client_SuccessfullyLockedObject(const FString& idx); // thunk 0x1453081f0
	UFUNCTION(Client, Unreliable)
	void Client_UpdateWorldTime(double clientTimestamp, double serverTimestamp); // thunk 0x145308290
	UFUNCTION()
	void OnRep_Data(); // thunk 0x145308370
	UFUNCTION(Server, Unreliable)
	void Server_ApplyData(const FReplicatedLevelEditorTransformData& NewData); // thunk 0x145308390

	// Non-reflected static multicast delegate (CL 31419 global 0x1496dab00; 0x1495c7eb0[22284], invocation list +0x00, count +0x08; atexit dtor
	// 0x1472c6cf0[22284]). Broadcast(clientTimestamp, serverTimestamp) by Client_UpdateWorldTime 0x14530a150. No C++ binder exists in
	// shipping (the only other reference is its destructor). Name inferred.
	DECLARE_MULTICAST_DELEGATE_TwoParams(FOnWorldTimeUpdated, double /*clientTimestamp*/, double /*serverTimestamp*/);
	static FOnWorldTimeUpdated OnWorldTimeUpdated;
	UFUNCTION(Server, Reliable)
	void Server_AttemptLockObject(const FString& idx); // thunk 0x145308470
	UFUNCTION(Server, Reliable)
	void Server_CallFunction(uint32 ActiveIndex) const; // thunk 0x145308510
	UFUNCTION(Server, Reliable)
	void Server_ExitLevelEditor(APlayerController* avrPlayerController); // thunk 0x1453085a0
	UFUNCTION(Server, Reliable)
	void Server_FreeRefIndex(const TArray<uint32>& IndexsToFree) const; // thunk 0x145308630
	UFUNCTION(Server, Reliable)
	void Server_FreeTableElements(const TArray<uint32>& IndexsToFree) const; // thunk 0x1453086d0
	UFUNCTION(Server, Reliable)
	void Server_RequestEditSessionData(const FString& SlotID) const; // thunk 0x145308770
	UFUNCTION(Server, Reliable)
	void Server_RequestLogs() const; // thunk 0x1436ace70
	UFUNCTION(Server, Reliable)
	void Server_RequestRefs(const TArray<uint64>& RefIndexes) const; // thunk 0x145308810
	UFUNCTION(Server, Reliable)
	void Server_RequestTableData(const TArray<uint32>& ActiveIndexs) const; // thunk 0x1453088b0
	UFUNCTION(Server, Unreliable)
	void Server_RequestWorldTime(double clientTimestamp); // thunk 0x145308950
	UFUNCTION(Server, Reliable)
	void Server_UnlockObject(const FString& idx); // thunk 0x1453089e0
	// shipping +0x3C8 (non-reflected): broadcast(SlotID, ArtifactData) by Client_ReturnEditSessionData 0x14530a0a0. Name INFERRED.
	DECLARE_MULTICAST_DELEGATE_TwoParams(FOnEditSessionDataReturned, const FString& /*SlotID*/, const TArray<uint8>& /*ArtifactData*/);
	mutable FOnEditSessionDataReturned OnEditSessionDataReturned;
};
