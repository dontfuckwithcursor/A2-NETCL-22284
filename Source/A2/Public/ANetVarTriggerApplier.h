// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/TriggerVolume.h"
#include "UImGuiDebuggable.h"
#include "ANetVarTriggerApplier.generated.h"

class AActor;
class FNetVarStore;

// shipping size 0x320
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ANetVarTriggerApplier : public ATriggerVolume, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	int32 priority = 0; // 0x02F8
	UPROPERTY(EditAnywhere, Category="A2")
	FString configPath; // 0x0300

	UFUNCTION()
	void OnOverlapBegin(AActor* OverlappedActor, AActor* OtherActor); // thunk 0x145384d60
	UFUNCTION()
	void OnOverlapEnd(AActor* OverlappedActor, AActor* OtherActor); // thunk 0x145384f90

	FNetVarStore* AppliedNetVarConfig = nullptr; // shipping +0x308: the config layer store loaded from configPath in BeginPlay (0x1453eb7e0)
	bool bConfigApplied = false; // shipping +0x310
	bool bPendingApply = false; // shipping +0x311

	virtual void PostInitializeComponents() override; // slot 164, 0x14540d750
	virtual void BeginPlay() override;                // slot 114, 0x1453eb7e0
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 115, 0x1453f7ab0
	// 0x1453e7a60: links the config layer under the default root once NetVars are ready (else on the system's ready event)
	void ApplyConfig();
};
