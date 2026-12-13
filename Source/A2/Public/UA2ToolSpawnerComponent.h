// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// NOTE: bin1b: added ctor, engine overrides, new virtuals slots 325/326, SpawnTool and bPendingReset (+0x550).
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/SphereComponent.h"
#include "UA2ToolSpawnerComponent.generated.h"

class AA2ToolBase;

// shipping size 0x570
UCLASS(Blueprintable, BlueprintType, Config=Engine, EditInlineNew)
class A2_API UA2ToolSpawnerComponent : public USphereComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(ReplicatedUsing=OnRep_Tool, Transient)
	TObjectPtr<AA2ToolBase> Tool; // 0x0560
	UPROPERTY(EditAnywhere, Category="A2")
	TSubclassOf<AA2ToolBase> ToolClass; // 0x0568

	UA2ToolSpawnerComponent(); // shipping 0x14555f150 (ictor 0x14534abf0)

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override; // slot 62, 0x1454aefa0[22284]
	virtual void Activate(bool bReset = false) override; // slot 88, 0x14549d1a0[22284]
	virtual void Deactivate() override; // slot 89, 0x1454a6a90[22284]
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 119, 0x1454aa1e0[22284]
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121, 0x1454cde50[22284]

	virtual bool IsPointInside(const FVector& Point) const; // slot 325, 0x145571c10 (name is a guess)
	virtual void ResetTool(); // slot 326, 0x1454c0ea0[22284] (name is a guess)

	void SpawnTool(); // 0x1454ca690[22284]
	void CheckToolLeftSpawner(); // 0x1454a3730[22284] (TickComponent helper; name is a guess)

	// Non-reflected (shipping offsets)
	bool bPendingReset = false; // +0x550

	UFUNCTION(Client, Reliable)
	void Client_ResetTool(); // thunk 0x14534cd60
	UFUNCTION()
	void OnRep_Tool() const; // thunk 0x14534d600
	UFUNCTION(Server, Reliable)
	void Server_ResetTool(); // thunk 0x14534db40
};
