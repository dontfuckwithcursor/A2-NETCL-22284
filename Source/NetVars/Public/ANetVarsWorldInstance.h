// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NetVarsTypes.h"
#include "ANetVarsWorldInstance.generated.h"


// shipping size 0x2B8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class NETVARS_API ANetVarsWorldInstance : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Replicated, Category="A2")
	FName UniqueIdentifier; // 0x02A0
	UPROPERTY(EditAnywhere, Replicated, Category="A2")
	int32 priority = 0; // 0x02A8

	// ictor 0x1446bb210 passes only the object to AActor::AActor() 0x1434e0cc0, so the source used the default ctor.
	ANetVarsWorldInstance();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void BeginPlay() override; // slot 114, 0x1446d1a50

private:
	// +0x2A4..+0x2B0 (non-reflected): not written by the ctor 0x1446bb210 and untouched by every own function. Role unknown; no initializer
	// (shipping leaves it as zeroed UObject memory).
	uint8 Unknown2A4[0x2B0 - 0x2A4];
};
