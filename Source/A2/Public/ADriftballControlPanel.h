// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "ULuauPlugin.h"
#include "NetVarRef.h"
#include "ADriftballControlPanel.generated.h"

class AActor;
class AVRPawn;
class UA2GameInstance;
class UBoxComponent;
class UDriftballControlPanelComponent;
class UEventComponent;
class UMaterialInstance;
class UPrefabComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;

// shipping size 0x350
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ADriftballControlPanel : public AActor, public ILuauPlugin
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<UA2GameInstance> GameInstance; // 0x02A8
	UPROPERTY(Instanced)
	TObjectPtr<UEventComponent> EventComponent; // 0x02B0
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UDriftballControlPanelComponent> ControlPanelComp; // 0x02B8
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bUseTeamChangerEntranceDelay = false; // 0x02D0
	UPROPERTY()
	TObjectPtr<AVRPawn> SavedPawn; // 0x02D8
	UPROPERTY()
	float TimeLastButtonUsed = 0.f; // 0x02E4
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UPrefabComponent> ObjectPrefabComp; // 0x02E8
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> RestartButtonMesh; // 0x02F0
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> PracticeModeButtonMesh; // 0x02F8
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> LoadingBar; // 0x0300
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> HandPrintIconMesh; // 0x0308
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UMaterialInstance> ParentMaterial; // 0x0310
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> HandScannerCollider; // 0x0318
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> ProximityCollider; // 0x0320

	UFUNCTION()
	void HandScannerEndOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x14536a200
	UFUNCTION()
	void HandScannerOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x14536a360
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void PlayLockSound();
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void PlayPracticeButtonSound();
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void PlayRestartButtonSound();
	UFUNCTION()
	void PracticeButtonOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x14536aa70
	UFUNCTION()
	void RestartButtonOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x14536acd0

	ADriftballControlPanel();

	virtual void BeginPlay() override; // slot 114, 0x1453eb3f0
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 115, 0x1453f79f0
	virtual void Tick(float DeltaSeconds) override;

	FNetVarSubscriptionHandle ControlPanelSettingsSubscription; // shipping +0x328 (non-reflected; config.controlPanelSettings). Name INFERRED.
	bool bAllowRestarts = false; // shipping +0x348: config.controlPanelSettings.allowRestarts; RestartButtonOverlapped needs it. Name INFERRED.
	// 0x1453fcb50 (name from the subscription's debug string): bAllowRestarts = the config value.
	void HandleNetVarUpdate();

	// Non-reflected members (shipping offsets)
	bool bUnknown2B8 = false;     // shipping +0x2B8
	bool bUnknown2B9 = false;     // shipping +0x2B9
	bool bUnknown2BA = false;     // shipping +0x2BA
	float Unknown2BC = 0.1f;      // shipping +0x2BC
	float LoadingPercent = 1.f;   // shipping +0x2C0 ("Percent" scalar on LoadingBar; 1 = locked, 0 = unlocked)
	bool bUnknown2C4 = false;     // shipping +0x2C4
	bool bUnlocked = true;        // shipping +0x2C5 (buttons only react while set)
	int32 Unknown2D8 = 3;         // shipping +0x2D8
};
