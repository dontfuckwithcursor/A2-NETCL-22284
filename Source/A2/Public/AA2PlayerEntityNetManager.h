// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AA2PlayerEntityNetManager.generated.h"

class AA2GameModeReplicatedPlayers;
class USceneComponent;

// shipping size 0x8AD8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2PlayerEntityNetManager : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> Root; // 0x02A0
	UPROPERTY(Replicated)
	TArray<FString> ReplicatedGameModes; // 0x02A8
	UPROPERTY(Replicated)
	TArray<TObjectPtr<AA2GameModeReplicatedPlayers>> ReplicatedPlayers; // 0x02B8
	UPROPERTY(Transient)
	TArray<FReplicatedFrequentData> FrequentDataArray; // 0x02C8

	AA2PlayerEntityNetManager(); // 0x1454a5960
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void BeginPlay() override; // CL 31419 shipping override
};
