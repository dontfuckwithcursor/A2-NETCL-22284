// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "ULuauPlugin.h"
#include "UObject/NoExportTypes.h"
#include "UTeamChangeActorInterface.h"
#include "ATeamChangeActor.generated.h"

class AActor;
class AVRPawn;
class UA2GameInstance;
class UAxTextRenderComponent;
class UBoxComponent;
class UMaterialInstance;
class UMaterialInstanceDynamic;
class UPrefabComponent;
class UPrimitiveComponent;
class UStaticMesh;
class UStaticMeshComponent;
class UTeamChangeComponent;

// shipping size 0x358
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ATeamChangeActor : public AActor, public ILuauPlugin, public ITeamChangeActorInterface
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<UA2GameInstance> GameInstance; // 0x02B0
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bUseTeamChangerEntranceDelay = false; // 0x02C8
	UPROPERTY()
	TObjectPtr<AVRPawn> SavedPawn; // 0x02D0
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UPrefabComponent> ObjectPrefabComp; // 0x02E0
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UAxTextRenderComponent> TeamSizeText; // 0x02E8
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UAxTextRenderComponent> WelcomeText; // 0x02F0
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> BlockerCollider; // 0x02F8
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> PropBlocker; // 0x0300
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> TeamClearerCollider; // 0x0308
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> InteriorOverlapCollider; // 0x0310
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> TeamSwitcherMesh; // 0x0318
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UTeamChangeComponent> TeamChangeComp; // 0x0320
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> LoadingBar; // 0x0328
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> Padlock; // 0x0330
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	TObjectPtr<UStaticMesh> PadlockLocked; // 0x0338
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	TObjectPtr<UStaticMesh> PadlockUnlocked; // 0x0340
	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> TeamChangeDynamicMaterial; // 0x0348
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UMaterialInstance> ParentMaterial; // 0x0350

	UFUNCTION()
	void CreateDynamicMaterial(); // thunk 0x14539b490
	UFUNCTION()
	void HandleGamemodeBegun(); // thunk 0x14539b530
	UFUNCTION()
	void HandleGamemodeStopped(); // thunk 0x14539b550
	UFUNCTION()
	void InteriorColliderEndOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x14539b570
	UFUNCTION()
	void InteriorColliderOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x14539b6d0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void PlayLockSound();
	UFUNCTION()
	void SetDynamicMaterialColor(const FLinearColor& NewColor) const; // thunk 0x14539c940
	UFUNCTION()
	void TeamClearerOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x14539d270
	UFUNCTION()
	void TeamClearerOverlappedOnServer(int32 PlayerIndex); // thunk 0x14539d4d0
	UFUNCTION()
	void TeamSwitcherEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x14539d560
	UFUNCTION()
	void TeamSwitcherOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x14539d6c0
	UFUNCTION()
	void TeamSwitcherOverlappedOnServer(int32 PlayerIndex); // thunk 0x14539d920

	// ITeamChangeActorInterface overrides (I-vtable 0x1485324c0[22284]; staged by mc helper #49, applied by Theo)
	virtual UPrimitiveComponent* GetTeamChangeOverlapComponent() override;          // slot 2, 0x14126a410 (I-this +0x70 = +0x310)
	virtual ITeamChangeComponentInterface* GetTeamChangeComponentInterface() override; // slot 3, 0x14539ae70


	ATeamChangeActor(); // 0x14542e260
	virtual void BeginPlay() override; // slot 114, 0x145436bc0: game instance + the four overlap bindings
	// 0x145458180: the entrance-delay state machine (loading bar "Percent", padlock mesh, switcher collision "OverlapAll" / "BlockAll").
	virtual void Tick(float DeltaSeconds) override;

protected:
	bool bPadlockLocked = false;      // shipping +0x2B0 (non-reflected; Tick flips it and calls 0x1453a2210[22284])
	bool bGamemodeActive = false;     // shipping +0x2B1 (non-reflected)
	float EntranceProgress = 0.f;     // shipping +0x2B8 (non-reflected; the loading bar "Percent", 1 = locked out, 0 = open)
	bool bSwitcherEnabled = false;    // shipping +0x2BD (non-reflected; TeamSwitcherOverlapped only acts while set)
	bool bBlockerActive = false;        // shipping +0x2BE (non-reflected; written by UTeamChangeComponent next to the blocker-collision toggle)
	bool bInteriorCheckEnabled = false; // shipping +0x2BF (non-reflected; gates the interior collider handlers)
	friend class UTeamChangeComponent;  // bin3 #3, Theo-approved
	friend class UA2PlayerTeamComponent;  // CL 31419: the team component writes bInteriorCheckEnabled (0x1453bf580 / 0x1453c0140)
	friend class AVRPawn;  // mc #43, Theo-approved (AVRPawn writes bInteriorCheckEnabled at 0x1454e3b57[22284] / 0x1454e4658[22284])

	bool IsValidLocalPlayerBody(AActor* OtherActor, UPrimitiveComponent* OtherComp) const;
};
