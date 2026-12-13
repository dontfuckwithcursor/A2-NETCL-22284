// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "AA2ExclusionVolume.generated.h"

class AActor;
class APawn;
class UBoxComponent;
class UExclusionVolumeManagerComponent;
class ULevel;
class UPrimitiveComponent;
class USceneComponent;
class UWorld;

// shipping size 0x2F0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2ExclusionVolume : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, Category="A2")
	TArray<TSoftObjectPtr<UWorld>> WorldAssets; // 0x02A0
	UPROPERTY(EditAnywhere, Category="A2")
	bool bIsInclusionVolume = false; // 0x02B0
	UPROPERTY()
	bool bIsLevelsArrayInitialized = false; // 0x02B1
	UPROPERTY(Instanced)
	TObjectPtr<USceneComponent> Root; // 0x02B8
	UPROPERTY(Instanced)
	TObjectPtr<UExclusionVolumeManagerComponent> Manager; // 0x02C0
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> Bounds; // 0x02C8
	UPROPERTY(EditAnywhere, Category="A2")
	TArray<FName> Levels; // 0x02D0
	UPROPERTY(VisibleAnywhere, Category="A2")
	TArray<TObjectPtr<ULevel>> LevelAssets; // 0x02E0

	UFUNCTION()
	TArray<AA2ExclusionVolume*> GetOverlappingExclusionVolumes(const APawn* Pawn); // thunk 0x1453195f0
	UFUNCTION()
	TArray<AA2ExclusionVolume*> GetOverlappingInclusionVolumes(const APawn* Pawn); // thunk 0x1453196d0
	UFUNCTION()
	TArray<AA2ExclusionVolume*> GetOverlappingVolumes(const APawn* Pawn); // thunk 0x1453197b0
	UFUNCTION()
	void HandleEnteringExclusionVolume(const APawn* Pawn); // thunk 0x145319890
	UFUNCTION()
	void HandleEnteringInclusionVolume(const APawn* Pawn); // thunk 0x145319920
	UFUNCTION()
	void HandleExitingExclusionVolume(const APawn* Pawn); // thunk 0x1453199b0
	UFUNCTION()
	void HandleExitingInclusionVolume(const APawn* Pawn); // thunk 0x145319a40
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x145319f50
	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x14531a1b0

	virtual void BeginPlay() override;                                       // slot 114, 0x1453e9d10
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 115, 0x1453f7750

	// shipping 0x14540cd40 (no UFUNCTION): fills LevelAssets from Levels / WorldAssets.
	void InitializeLevelsArray();

private:
	// True when another overlapping volume in Volumes (not this one) also lists Level.
	bool IsLevelInOtherVolume(const TArray<AA2ExclusionVolume*>& Volumes, ULevel* Level);

	AA2ExclusionVolume(); // 0x1453df5a0
};
