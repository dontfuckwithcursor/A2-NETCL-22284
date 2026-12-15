// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UObject/Interface.h"
#include "UTicketHolder.generated.h"

class AModuleSlot;
class ATeamChangeActor;
class UPrimitiveComponent;
class USceneComponent;
class USphereComponent;


// shipping size 0x28
UINTERFACE(BlueprintType)
class SANDBOXENGINE_API UTicketHolder : public UInterface
{
	GENERATED_BODY()
};

class SANDBOXENGINE_API ITicketHolder
{
	GENERATED_BODY()

public:
	// Native (non-reflected) interface, CL 31419 layout: 37 slots, slot 0 = virtual dtor, slot 1 = _getUObject (GENERATED_BODY), then the
	// functions below in slot order. Names are the shipping ones, from the PURE_VIRTUAL messages in TicketHolder.h (0x1485632a0..0x148563990);
	// the default bodies are PURE_VIRTUAL as in shipping. The only implementer is UA2PlayerTeamComponent (interface at +0xB0, vtable
	// 0x148563f58); CL 22284's AVRPawn implementation and its names (GetTicketTeamIndex, SetTicketWasWaiting, ...) are gone.
	virtual void I_Client_SendVoipAssociations(const TArray<TScriptInterface<ITicketHolder>>& SameTeamPawns, const TArray<TScriptInterface<ITicketHolder>>& OtherTeamPawns) PURE_VIRTUAL(I_Client_SendVoipAssociations, ); // slot 2
	virtual void I_Client_TicketGiveSuccess(int32 CurrentTicket, bool bSilent) PURE_VIRTUAL(I_Client_TicketGiveSuccess, );         // slot 3
	virtual void I_Client_TicketGiveFailure() PURE_VIRTUAL(I_Client_TicketGiveFailure, );                                           // slot 4
	virtual void I_Client_UpdateTeamColors(const FTeamColor& TeamColor, int8 TeamIndex) PURE_VIRTUAL(I_Client_UpdateTeamColors, );   // slot 5
	virtual void I_Client_TicketCheckSuccess(int32 CurrentTicket, const FTeamColor& TeamColor, int8 TeamIndex, AModuleSlot* Slot, bool bSilent) PURE_VIRTUAL(I_Client_TicketCheckSuccess, ); // slot 6
	virtual void I_Client_TicketCheckFailure(int8 TeamIndex, const FString& TeamChangeSlotID, AModuleSlot* Slot) PURE_VIRTUAL(I_Client_TicketCheckFailure, ); // slot 7
	virtual void I_Client_SetQuestCompleted(const FString& String) PURE_VIRTUAL(I_Client_SetQuestCompleted, );                       // slot 8
	virtual void I_Client_EmitStatEvent(const FString& String, int32 I) PURE_VIRTUAL(I_Client_EmitStatEvent, );                      // slot 9
	virtual void I_ClearTeam() PURE_VIRTUAL(I_ClearTeam, );                                                                         // slot 10
	virtual int8 I_GetPawnTeamIndex() const PURE_VIRTUAL(I_GetPawnTeamIndex, return -1;);                                            // slot 11
	virtual FTeamColor I_GetPawnPreferredTeam() const PURE_VIRTUAL(I_GetPawnPreferredTeam, return FTeamColor(););                   // slot 12
	virtual int32 I_GetPawnCurrentTicket() const PURE_VIRTUAL(I_GetPawnCurrentTicket, return 0;);                                    // slot 13
	virtual void I_SetPawnCurrentTicket(int32 CurrentTicket) PURE_VIRTUAL(I_SetPawnCurrentTicket, );                                 // slot 14
	virtual void I_SetPawnTeamIndex(int8 TeamIndex) PURE_VIRTUAL(I_SetPawnTeamIndex, );                                              // slot 15
	virtual void I_SetColorAndTeamIndex(const FTeamColor& TeamColor, int8 TeamIndex) PURE_VIRTUAL(I_SetColorAndTeamIndex, );         // slot 16
	virtual void I_SetIgnoreComponentWhileMoving(UPrimitiveComponent* Component, bool bShouldIgnore) PURE_VIRTUAL(I_SetIgnoreComponentWhileMoving, ); // slot 17
	virtual void I_SetIgnoreActorWhileMoving(AActor* Actor, bool bShouldIgnore) PURE_VIRTUAL(I_SetIgnoreActorWhileMoving, );         // slot 18
	virtual void I_AddThrusterDisablingComponent(USceneComponent* Component) PURE_VIRTUAL(I_AddThrusterDisablingComponent, );        // slot 19
	virtual void I_SetGravityEnabled(bool bEnabled) PURE_VIRTUAL(I_SetGravityEnabled, );                                             // slot 20
	virtual FString I_GetStoredName() const PURE_VIRTUAL(I_GetStoredName, return FString(););                                       // slot 21
	virtual USphereComponent* I_GetHeadCollision() const PURE_VIRTUAL(I_GetHeadCollision, return nullptr;);                          // slot 22
	virtual FString I_SlotID() const PURE_VIRTUAL(I_SlotID, return FString(););                                                     // slot 23
	virtual void I_SetbArenaSignUpAlertReceived(bool bReceived) PURE_VIRTUAL(I_SetbArenaSignUpAlertReceived, );                      // slot 24
	virtual bool I_GetbArenaSignUpAlertReceived() const PURE_VIRTUAL(I_GetbArenaSignUpAlertReceived, return false;);                 // slot 25
	virtual TArray<ATeamChangeActor*> I_GetTeamChangeComponents() const PURE_VIRTUAL(I_GetTeamChangeComponents, return TArray<ATeamChangeActor*>();); // slot 26
	virtual AModuleSlot* I_GetGameModeSlot() const PURE_VIRTUAL(I_GetGameModeSlot, return nullptr;);                                 // slot 27
	virtual void I_SetGameModeSlot(AModuleSlot* Slot) PURE_VIRTUAL(I_SetGameModeSlot, );                                             // slot 28
	virtual void I_ChangeCollisionType(FName CollisionType) PURE_VIRTUAL(I_ChangeCollisionType, );                                   // slot 29
	virtual void I_DisableGrabbingFor(float Time) PURE_VIRTUAL(I_DisableGrabbingFor, );                                              // slot 30
	virtual FVector I_GetGravityDirection() const PURE_VIRTUAL(I_GetGravityDirection, return FVector::ZeroVector;);                  // slot 31
	virtual void I_SetVelocity(const FVector& Velocity, bool bIgnoreLimit) PURE_VIRTUAL(I_SetVelocity, );                            // slot 32
	virtual void I_AddImpulse(const FVector& Impulse, bool bAddToPushOffMomentum) PURE_VIRTUAL(I_AddImpulse, );                      // slot 33
	virtual void I_Client_TeamClearSuccess(bool bResetCurrentTicket, bool bFireSuccessEvent, bool bResetCollisionType) PURE_VIRTUAL(I_Client_TeamClearSuccess, ); // slot 34
	virtual void I_HandleRestrictedMovementOfPlayer(const FVector& NewDestination, const float NewMoveSpeed, AModuleSlot* Slot, const bool bKingsCourtKickout, const float NewHoldTimeSeconds) PURE_VIRTUAL(I_HandleRestrictedMovementOfPlayer, ); // slot 35
	virtual void I_Client_HandleRestrictedMovementOfPlayer(const FVector& NewDestination, const float NewMoveSpeed, AModuleSlot* Slot, const bool bKingsCourtKickout, const float NewHoldTimeSeconds) PURE_VIRTUAL(I_Client_HandleRestrictedMovementOfPlayer, ); // slot 36
};
