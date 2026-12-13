// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "ADiscEntity.h"
#include "Engine/HitResult.h"
#include "UObject/NoExportTypes.h"
#include "ACTFBall.generated.h"

class AA2CTFBase;
class AA2CTFManager;
class AActor;
class AVRPawn;
class UGrabComponent;
class UHUDIndicatorComponent;
class UPrimitiveComponent;

// shipping size 0x770
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ACTFBall : public ADiscEntity
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<TSubclassOf<AActor>> InvalidPlacementActorTypes; // 0x0648
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UHUDIndicatorComponent> HUDIndicator; // 0x0658
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, ReplicatedUsing=OnRep_CurrentStateUpdated, Category="A2")
	ECTFTeamState CurrentState; // 0x0660
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<AA2CTFManager> CTFManager; // 0x0668
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Replicated, Category="A2")
	TObjectPtr<AA2CTFBase> Base; // 0x0670
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	FColor TeamColor; // 0x0678
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	int32 TeamIndex = 0; // 0x067C
	UPROPERTY(BlueprintAssignable)
	FOnCTFFlagStateChanged OnStateChanged; // 0x0680
	UPROPERTY(BlueprintAssignable)
	FCTFFlagActorDelegate OnFlagReturnedToBase; // 0x0690
	UPROPERTY(BlueprintAssignable)
	FCTFFlagActorDelegate OnFlagDropped; // 0x06A0
	UPROPERTY(BlueprintAssignable)
	FCTFFlagActorDelegate OnFlagStolen; // 0x06B0
	UPROPERTY(BlueprintAssignable)
	FOnFlagPlantFailed OnFlagPlantFailed; // 0x06C0
	UPROPERTY(Replicated)
	TObjectPtr<AVRPawn> PlantPawn; // 0x06D0

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	/** shipping 0x14544f380 (name INFERRED; called by AVRPawn::Server_NotifyBallGrabbed_Implementation 0x1455c3100). */
	void OnBallGrabbedServer(AVRPawn* Pawn);
	/** shipping 0x14544f5c0 (name INFERRED; called by AVRPawn::Server_NotifyBallReleased_Implementation 0x1455c3120). */
	void OnBallReleasedServer(AVRPawn* Pawn);

	UFUNCTION(BlueprintCallable, Category="A2")
	void EndScoreSequence(); // thunk 0x1453574f0
	UFUNCTION()
	void HandleCollisionCTF(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, const FVector& NormalImpulse, const FHitResult& Hit); // thunk 0x145357ac0
	UFUNCTION()
	void OnBallGrabbedClient(UGrabComponent* GrabComponent); // thunk 0x145358180
	UFUNCTION()
	void OnBallReleasedClient(UGrabComponent* GrabComponent); // thunk 0x145358210
	UFUNCTION()
	void OnBeginMatchPreGameCountdown(); // thunk 0x1453582a0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnFlagReturnStarted();
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnFlagScored();
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnFlagScoredAuthority();
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnFlagScoredRemote();
	UFUNCTION()
	void OnPawnJoinedTeam(int32 PawnTeamIndex, AVRPawn* Pawn); // thunk 0x145358680
	UFUNCTION()
	void OnPawnLeftTeam(int32 PawnTeamIndex, AVRPawn* Pawn); // thunk 0x145358750
	UFUNCTION()
	void OnRep_CurrentStateUpdated(ECTFTeamState OldState); // thunk 0x145358820
	UFUNCTION(BlueprintCallable, Category="A2")
	void ReturnFlagToBase(); // thunk 0x145358a50
};
