// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed (mc helpers #25 / #29 / #39).
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NetVarsTypes.h"
#include "ALocalNetworkedVaraibleConfig.generated.h"

class FNetVarStore;

// shipping size 0x2B8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class NETVARS_API ALocalNetworkedVaraibleConfig : public AActor
{
	GENERATED_BODY()

public:
	// ictor 0x1446bb1d0 passes only the object to AActor::AActor() 0x1434e0cc0, so the source used the default ctor.
	ALocalNetworkedVaraibleConfig();

	virtual void BeginPlay() override;                                    // slot 114, 0x1446d17a0
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 115, 0x1446df0a0
	virtual void Tick(float DeltaSeconds) override;                       // slot 158, 0x143039f30

private:
	// +0x298 (non-reflected). The store this actor loads its config into: created by BeginPlay (Malloc 0x670 + 0x1446c3f20), deleted by EndPlay
	// (0x1446cb2c0) without being reset. The ctor does not write it (no initializer: zeroed UObject memory), and the dtor 0x1446cae90 doesn't touch it.
	FNetVarStore* Store;

public:
	UPROPERTY(EditAnywhere, Category="A2")
	FString configPath; // 0x02A8
};
