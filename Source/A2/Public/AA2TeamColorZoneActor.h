// @reconstructed (CL 31419)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "AA2TeamColorZoneActor.generated.h"

class AActor;
class AVRPawn;
class UBoxComponent;
class UPrimitiveComponent;
class USceneComponent;
class UStaticMeshComponent;

// shipping size 0x2F8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2TeamColorZoneActor : public AActor
{
	GENERATED_BODY()

public:
	AA2TeamColorZoneActor(const FObjectInitializer& ObjectInitializer);
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> RootScene; // 0x02A0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> RootMesh; // 0x02A8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> Team1Button; // 0x02B0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> Team2Button; // 0x02B8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> Team3Button; // 0x02C0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> Team4Button; // 0x02C8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> TeamBounds; // 0x02D0
	UPROPERTY()
	float LastTimeUsed = 0.f; // 0x02D8
	UPROPERTY()
	float CooldownBetweenUses = 0.f; // 0x02DC
	UPROPERTY()
	bool bPawnHadColorsSet = false; // 0x02E0
	UPROPERTY()
	FColor Team1Color; // 0x02E4
	UPROPERTY()
	FColor Team2Color; // 0x02E8
	UPROPERTY()
	FColor Team3Color; // 0x02EC
	UPROPERTY()
	FColor Team4Color; // 0x02F0

	UFUNCTION()
	void BeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x14534cae0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void EmitLockSoundAtLocation(const FVector& Location);
	UFUNCTION()
	void PawnLeftTeamBounds(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x14534d8b0
	UFUNCTION()
	void SetPlayerColor(const AVRPawn* Pawn, const FTeamColor& TeamColor, const int8 TeamIndex); // thunk 0x14534de00
	UFUNCTION()
	void Team1ButtonHitOnClient(const AVRPawn* LocalPawn); // thunk 0x14534e250
	UFUNCTION()
	void Team2ButtonHitOnClient(const AVRPawn* LocalPawn); // thunk 0x14534e2e0
	UFUNCTION()
	void Team3ButtonHitOnClient(const AVRPawn* LocalPawn); // thunk 0x14534e370
	UFUNCTION()
	void Team4ButtonHitOnClient(const AVRPawn* LocalPawn); // thunk 0x14534e400

private:
	// CL 31419 0x145442bf0 (name INFERRED), called by BeginOverlap: the overlapped button picks the team (Team1..4Button +0x2B0..+0x2C8,
	// Team1..4Color +0x2E4..+0x2F0, index 0..3) and SetPlayerColor runs with the zone colour (Team<N>ButtonHitOnClient inlined).
	void HandleTeamButtonOverlap(AVRPawn* LocalPawn, UPrimitiveComponent* OverlappedComponent);
};
