// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AA2GameModeReplicatedPlayers.generated.h"


// shipping size 0x2C8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2GameModeReplicatedPlayers : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(Replicated)
	TArray<uint16> PlayerIndices; // 0x02A8
	UPROPERTY(ReplicatedUsing=OnRep_Inputs)
	TArray<FBallSimPlayerInputs> PlayerInputs; // 0x02B8

	AA2GameModeReplicatedPlayers(); // 0x1454a57d0
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION()
	void OnRep_Inputs(); // thunk 0x145329a60

	virtual void BeginPlay() override; // CL 31419 shipping override

	/** CL 31419 shipping +0x2A0 (non-reflected): Iris exclusion group holding this actor (FNetObjectGroupHandle raw value). */
	uint32 ExclusionGroupHandle = 0;
};
