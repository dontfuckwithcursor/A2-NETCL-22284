// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// NOTE: bin1b: added the default ctor and the engine overrides (real vtable 0x148594538).
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/SphereComponent.h"
#include "Engine/TimerHandle.h"
#include "UObject/NoExportTypes.h"
#include "UA2ToolSpawnerKioskComponent.generated.h"

class AA2ToolBase;

// shipping size 0x5A0
UCLASS(Blueprintable, BlueprintType, Config=Engine, EditInlineNew)
class A2_API UA2ToolSpawnerKioskComponent : public USphereComponent
{
	GENERATED_BODY()

public:
	UA2ToolSpawnerKioskComponent(); // shipping 0x14555f220

	virtual void Activate(bool bReset = false) override; // slot 88, 0x145561580
	virtual void Deactivate() override; // slot 89, 0x145568e30
	virtual void BeginPlay() override; // slot 118, 0x145564930
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 119, 0x14556ae00

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FDelegateSpawnAction, TSubclassOf<AA2ToolBase>, ToolToSpawn1, const FVector&, SpawnLocation, const FRotator&, SpawnRotation);
	UPROPERTY(BlueprintAssignable, BlueprintCallable)
	FDelegateSpawnAction SpawnToolViaBlueprint; // 0x0558
	UPROPERTY(EditAnywhere, Category="A2")
	TSubclassOf<AA2ToolBase> ToolToSpawn; // 0x0568
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float SpawnReplacementDelay = 0.f; // 0x0570
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TObjectPtr<AA2ToolBase> CurrentTool; // 0x0578
	UPROPERTY()
	TArray<TObjectPtr<AA2ToolBase>> StoredTools; // 0x0580
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 StoredToolsMax = 0; // 0x0590
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FTimerHandle SpawnToolTimerHandle; // 0x0598

	UFUNCTION()
	void ReturnTool(AA2ToolBase* Tool); // thunk 0x14534da90
	UFUNCTION(Server, Reliable)
	void Server_SpawnTool(); // thunk 0x14534db40
	UFUNCTION(Server, Reliable)
	void Server_ToolTaken(AA2ToolBase* Tool); // thunk 0x14534dce0
	UFUNCTION()
	void SpawnTool(); // thunk 0x14534e020
	UFUNCTION()
	void ToolDestroyed(AA2ToolBase* Tool); // thunk 0x14534e510
};
