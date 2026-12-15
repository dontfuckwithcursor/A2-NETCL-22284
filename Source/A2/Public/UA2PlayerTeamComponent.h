// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "SandboxEngineTypes.h"
#include "ULuauPlugin.h"
#include "UObject/NoExportTypes.h"
#include "UTicketHolder.h"
#include "UA2PlayerTeamComponent.generated.h"

class AArenaSignUpDrone;
class AModuleSlot;
class ATeamChangeActor;
class ATicketManager;
class AVRPawn;
class UTicketHolder;

// shipping size 0x1B0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2PlayerTeamComponent : public UActorComponent, public ILuauPlugin, public ITicketHolder
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FTicketAction);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FLocalPlayerEnteredGamemode, AModuleSlot*, Slot);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FLocalPlayerExitedGamemode);
	// Non-reflected (ctor 0x1453b7fe0 zeroes +0xB8..+0xD7; dtor 0x14532c430 frees both invocation lists). Names INFERRED from the
	// delegate types: +0xB8 is broadcast with the slot when the local player joins a gamemode (Client_TicketCheckSuccess), +0xC8 with
	// no arguments when it leaves (Client_TeamClearSuccess).
	FLocalPlayerEnteredGamemode LocalPlayerEnteredGamemode; // shipping +0xB8
	FLocalPlayerExitedGamemode LocalPlayerExitedGamemode;   // shipping +0xC8
	UPROPERTY()
	float MoveSpeed = 0.f; // 0x00D8
	UPROPERTY()
	float HoldTimeSeconds = 0.f; // 0x00DC
	UPROPERTY()
	bool bMovingPlayer = false; // 0x00E0
	UPROPERTY()
	bool bEjectingPlayer = false; // 0x00E1
	UPROPERTY()
	FVector Destination; // 0x00E8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<ATeamChangeActor> RecentTeamChanger; // 0x0100
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<AModuleSlot> RecentModuleSlot; // 0x0108
	UPROPERTY()
	FVector EjectionDirection; // 0x0110
	UPROPERTY()
	int32 PreviousTeamIndex = 0; // 0x0128
	UPROPERTY(Transient)
	TObjectPtr<AVRPawn> Pawn; // 0x0130
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, ReplicatedUsing=OnRep_GameModeSlot, Category="A2")
	TObjectPtr<AModuleSlot> GameModeSlot; // 0x0138
	UPROPERTY(Transient)
	TObjectPtr<ATicketManager> CurrentTicketManager; // 0x0140
	UPROPERTY()
	bool bArenaSignUpAlertReceived = false; // 0x0148
	UPROPERTY(BlueprintAssignable, Category="A2")
	FTicketAction TicketCheckFailure; // 0x0150
	UPROPERTY(BlueprintAssignable, Category="A2")
	FTicketAction TicketGiveSuccess; // 0x0160
	UPROPERTY(BlueprintAssignable, Category="A2")
	FTicketAction TicketGiveFailure; // 0x0170
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="A2")
	TArray<TObjectPtr<ATeamChangeActor>> TeamChangeComponents; // 0x0180
	UPROPERTY(Replicated)
	int8 CurrentPawnTeamIndex = 0; // 0x0190
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Replicated, Category="A2")
	FString SlotID; // 0x0198
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Replicated, Category="A2")
	int32 PawnCurrentTicket = 0; // 0x01A8

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	UA2PlayerTeamComponent(); // 0x1453b7fe0
	virtual void BeginPlay() override; // slot 118, 0x1453ba650
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121, 0x1453d1310

	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void ArenaSignUpReadyAlert();
	UFUNCTION()
	void CheckForRaceCondition(ATeamChangeActor* TeamChanger); // thunk 0x14532dd70
	UFUNCTION(BlueprintCallable, Category="A2")
	void ClearTeam(); // thunk 0x14532de00
	UFUNCTION(Client, Reliable)
	void Client_ArenaSignUpAlertReceived(bool bDroneIncluded, const FVector& ArenaSignUpActorLocation, TSubclassOf<AArenaSignUpDrone> DroneClass); // thunk 0x14532de20
	UFUNCTION(Client, Reliable)
	void Client_HandleRestrictedMovementOfPlayer(const FVector& NewDestination, const float NewMoveSpeed, AModuleSlot* Slot, const bool bKingsCourtKickout, const float NewHoldTimeSeconds); // thunk 0x14532df90
	UFUNCTION(Client, Reliable)
	void Client_SendVoipAssociations(const TArray<TScriptInterface<ITicketHolder>>& SameTeamPawns, const TArray<TScriptInterface<ITicketHolder>>& OtherTeamPawns); // thunk 0x14532e150
	UFUNCTION(Client, Reliable)
	void Client_TeamClearSuccess(bool bResetCurrentTicket, bool bFireSuccessEvent, bool bResetCollisionType); // thunk 0x14532e250
	UFUNCTION(Client, Reliable)
	void Client_TicketCheckFailure(int8 TeamIndex, const FString& TeamChangeSlotID, AModuleSlot* Slot); // thunk 0x14532e370
	UFUNCTION(Client, Reliable)
	void Client_TicketCheckSuccess(int32 CurrentTicket, const FTeamColor& TeamColor, int8 TeamIndex, AModuleSlot* Slot, bool bSilent); // thunk 0x14532e4a0
	UFUNCTION(Client, Reliable)
	void Client_TicketGiveFailure(); // thunk 0x14532e6a0
	UFUNCTION(Client, Reliable)
	void Client_TicketGiveSuccess(int32 CurrentTicket, bool bSilent); // thunk 0x14532e6c0
	UFUNCTION(Client, Reliable)
	void Client_UpdateTeamColors(const FTeamColor& TeamColor, int8 TeamIndex); // thunk 0x14532e790
	UFUNCTION(BlueprintPure, Category="A2")
	FTeamColor GetPawnCurrentTeamColor() const; // thunk 0x14532ea50
	UFUNCTION(BlueprintCallable, Category="A2")
	int32 GetPawnCurrentTicket(); // thunk 0x14375caa0
	UFUNCTION(BlueprintPure, Category="A2")
	FTeamColor GetPawnPreferredTeam() const; // thunk 0x14532eaa0
	UFUNCTION()
	int8 GetPawnTeamIndex() const; // thunk 0x14532eaf0
	UFUNCTION(BlueprintCallable, Category="A2")
	int32 GetPawnTeamIndexBlueprint(); // thunk 0x14532eb20
	UFUNCTION(BlueprintCallable, Category="A2")
	void GetTicketManagerAndClearTeam(const bool bPawnBeingDestroyed, const bool bResetPawnCollision); // thunk 0x14532ecd0
	UFUNCTION()
	void HandleRestrictedMovementOfPlayer(const FVector& NewDestination, const float NewMoveSpeed, AModuleSlot* Slot, const bool bKingsCourtKickout, const float NewHoldTimeSeconds); // thunk 0x14532eda0
	UFUNCTION()
	void OnRep_GameModeSlot() const; // thunk 0x14532f350
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void Server_ClearPawnTeam(); // thunk 0x143d395c0
	UFUNCTION(Server, Reliable)
	void Server_NotifyPlayerEnteredArena(const FString& NewSlotID); // thunk 0x14532f570
	UFUNCTION(Server, Reliable)
	void Server_NotifyPlayerLeftArena(const FString& NewSlotID); // thunk 0x14532f610
	UFUNCTION(Server, Reliable)
	void Server_SetPawnTeamIndex(const int8 NewTeamIndex); // thunk 0x14532f800
	UFUNCTION()
	void SetColorAndTeamIndex(const FTeamColor& NewCurrentColor, const int8 NewTeamIndex); // thunk 0x14532fa30
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetColorAndTeamIndex_Blueprint(const FTeamColor& NewCurrentColor, const int32 NewTeamIndex); // thunk 0x14532fb80
	UFUNCTION()
	void SetPawnCurrentTicket(int32 CurrentTicket); // thunk 0x14532fcd0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetPawnTeamIndex_Blueprint(const int32 NewTeamIndex); // thunk 0x14532fd60
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void TeamClearSuccess();
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void TicketCheckSuccess();

	// ITicketHolder (CL 31419 I-vtable 0x148563f58 at +0xB0; slot bodies 0x14532c810..0x14532d480, 0x143391cc0, 0x1448c0d20, 0x141fb8390, 0x142f9a390).
	virtual void I_Client_SendVoipAssociations(const TArray<TScriptInterface<ITicketHolder>>& SameTeamPawns, const TArray<TScriptInterface<ITicketHolder>>& OtherTeamPawns) override;
	virtual void I_Client_TicketGiveSuccess(int32 CurrentTicket, bool bSilent) override;
	virtual void I_Client_TicketGiveFailure() override;
	virtual void I_Client_UpdateTeamColors(const FTeamColor& TeamColor, int8 TeamIndex) override;
	virtual void I_Client_TicketCheckSuccess(int32 CurrentTicket, const FTeamColor& TeamColor, int8 TeamIndex, AModuleSlot* Slot, bool bSilent) override;
	virtual void I_Client_TicketCheckFailure(int8 TeamIndex, const FString& TeamChangeSlotID, AModuleSlot* Slot) override;
	virtual void I_Client_SetQuestCompleted(const FString& String) override;
	virtual void I_Client_EmitStatEvent(const FString& String, int32 I) override;
	virtual void I_ClearTeam() override;
	virtual int8 I_GetPawnTeamIndex() const override;
	virtual FTeamColor I_GetPawnPreferredTeam() const override;
	virtual int32 I_GetPawnCurrentTicket() const override;
	virtual void I_SetPawnCurrentTicket(int32 CurrentTicket) override;
	virtual void I_SetPawnTeamIndex(int8 TeamIndex) override;
	virtual void I_SetColorAndTeamIndex(const FTeamColor& TeamColor, int8 TeamIndex) override;
	virtual void I_SetIgnoreComponentWhileMoving(UPrimitiveComponent* Component, bool bShouldIgnore) override;
	virtual void I_SetIgnoreActorWhileMoving(AActor* Actor, bool bShouldIgnore) override;
	virtual void I_AddThrusterDisablingComponent(USceneComponent* Component) override;
	virtual void I_SetGravityEnabled(bool bEnabled) override;
	virtual FString I_GetStoredName() const override;
	virtual USphereComponent* I_GetHeadCollision() const override;
	virtual FString I_SlotID() const override;
	virtual void I_SetbArenaSignUpAlertReceived(bool bReceived) override;
	virtual bool I_GetbArenaSignUpAlertReceived() const override;
	virtual TArray<ATeamChangeActor*> I_GetTeamChangeComponents() const override;
	virtual AModuleSlot* I_GetGameModeSlot() const override;
	virtual void I_SetGameModeSlot(AModuleSlot* Slot) override;
	virtual void I_ChangeCollisionType(FName CollisionType) override;
	virtual void I_DisableGrabbingFor(float Time) override;
	virtual FVector I_GetGravityDirection() const override;
	virtual void I_SetVelocity(const FVector& Velocity, bool bIgnoreLimit) override;
	virtual void I_AddImpulse(const FVector& Impulse, bool bAddToPushOffMomentum) override;
	virtual void I_Client_TeamClearSuccess(bool bResetCurrentTicket, bool bFireSuccessEvent, bool bResetCollisionType) override;
	virtual void I_HandleRestrictedMovementOfPlayer(const FVector& NewDestination, const float NewMoveSpeed, AModuleSlot* Slot, const bool bKingsCourtKickout, const float NewHoldTimeSeconds) override;
	virtual void I_Client_HandleRestrictedMovementOfPlayer(const FVector& NewDestination, const float NewMoveSpeed, AModuleSlot* Slot, const bool bKingsCourtKickout, const float NewHoldTimeSeconds) override;
};
