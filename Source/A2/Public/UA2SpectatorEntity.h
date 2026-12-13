// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UA2Entity.h"
#include "UA2SpectatorEntity.generated.h"

class ASpectatorCameraManagerPawn;

// shipping size 0x118
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2SpectatorEntity : public UA2Entity
{
	GENERATED_BODY()

public:
	UA2SpectatorEntity(); // ctor 0x14551fc80
	UPROPERTY()
	FReplicatedTransformData LocalData; // 0x00D0
	UPROPERTY()
	TObjectPtr<ASpectatorCameraManagerPawn> Pawn; // 0x00F0
	UPROPERTY(ReplicatedUsing=OnRep_Data)
	FReplicatedTransformData RepData; // 0x00F8

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void BeginPlay() override;                                       // slot 118, 0x14545b7d0[22284]
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 119, 0x14545b190
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121, 0x145488880[22284]

	// shipping 0x1455241d0 (name inferred): eases the remote pawn toward the replicated transform.
	void UpdateRemotePawnTransform(float DeltaTime);

	UFUNCTION()
	void OnRep_Data(); // thunk 0x145348680
	UFUNCTION(Server, Unreliable)
	void Server_ApplyData(const FReplicatedTransformData& NewData); // thunk 0x1453488b0
};
