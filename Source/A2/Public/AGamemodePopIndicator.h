// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "SandboxEngineTypes.h"
#include "AGamemodePopIndicator.generated.h"

class AModuleSlot;
class UMaterialInstanceDynamic;
class UStaticMeshComponent;

// shipping size 0x300
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AGamemodePopIndicator : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY()
	bool bIsGameRunning = false; // 0x02C8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FString SlotID; // 0x02D0
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<AModuleSlot> ModuleSlot; // 0x02E0
	UPROPERTY(EditAnywhere, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> MainIndicatorMesh; // 0x02E8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UMaterialInstanceDynamic> HomeMaterial; // 0x02F0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UMaterialInstanceDynamic> AwayMaterial; // 0x02F8

	UFUNCTION()
	void ChangeTeamColors(const TArray<FTeamColor>& TeamColors); // thunk 0x145371430
	UFUNCTION()
	void OnGameStart(); // thunk 0x145371b80
	UFUNCTION()
	void OnGameStop(); // thunk 0x145371ba0
	UFUNCTION()
	void TeamSizesChanged(const int32 TeamNumber, const int32 NewTeamSize, const int32 NewMaxSize); // thunk 0x145372000
	UFUNCTION()
	void TryBindingDelegates(); // thunk 0x145372950

	AGamemodePopIndicator(); // 0x14542d420
	virtual void BeginPlay() override; // 0x145435dc0
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // 0x14543d5e0
	virtual void Tick(float DeltaSeconds) override; // 0x145457a90

	// Non-reflected (shipping offsets; zeroed by the constructor)
	FDelegateHandle TeamSizesChangedHandle;  // +0x2A0 (ModuleState->OnTeamSizesChangedNative)
	uint8 Pad_02A8[0x8] = {};
	FDelegateHandle TeamColorsChangedHandle; // +0x2B0 (ModuleState->OnTeamColorsChanged)
	uint8 Pad_02B8[0x10] = {};
};
