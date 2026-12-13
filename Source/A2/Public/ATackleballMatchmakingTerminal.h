// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "ATackleballMatchmakingTerminal.generated.h"

class UStaticMeshComponent;

// shipping size 0x2B8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ATackleballMatchmakingTerminal : public AActor
{
	GENERATED_BODY()

public:
	// ctor 0x14542e0c0 (default ctor: InternalConstructor 0x14539a500 does not forward the initializer)
	ATackleballMatchmakingTerminal();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> TerminalMesh; // 0x02A0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> JoinQueueButton; // 0x02A8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> LeaveQueueButton; // 0x02B0

protected:
	virtual void BeginPlay() override; // slot 114, 0x14302f0a0
};
