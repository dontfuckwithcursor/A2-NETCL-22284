// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UObject/NoExportTypes.h"
#include "UA2CTFParticipantComponent.generated.h"

class AA2CTFBaseSocket;
class AA2CTFManager;
class ACTFBall;
class AVRPawn;

// shipping size 0xB8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2CTFParticipantComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UA2CTFParticipantComponent(); // 0x145465d10
	UPROPERTY()
	TObjectPtr<AVRPawn> Pawn; // 0x00A8
	UPROPERTY(Replicated)
	TObjectPtr<AA2CTFManager> CTFGame; // 0x00B0

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintPure, Category="A2")
	bool IsCarryingEnemyFlag() const; // thunk 0x145314780
	UFUNCTION(BlueprintPure, Category="A2")
	bool IsOnATeam() const; // thunk 0x1453147b0
	UFUNCTION(Server, Reliable)
	void Server_JoinCTFTeam(int32 TeamIndex, AA2CTFManager* Game); // thunk 0x1453153b0
	UFUNCTION(Server, Reliable)
	void Server_LeaveCTFTeam(); // thunk 0x14351aa20
	UFUNCTION(Server, Reliable)
	void Server_PlantFlag(ACTFBall* Flag, const FVector& Location, const FVector& Normal); // thunk 0x145315480
	UFUNCTION(Server, Reliable)
	void Server_PlantFlagInSocket(ACTFBall* Flag, const AA2CTFBaseSocket* Socket); // thunk 0x1453155d0

	virtual void BeginPlay() override; // CL 31419 shipping override
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // CL 31419 shipping override
};
