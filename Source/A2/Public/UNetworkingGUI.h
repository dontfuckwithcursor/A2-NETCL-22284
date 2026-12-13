// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/WorldSubsystem.h"
#include "UNetworkingGUI.generated.h"


// shipping size 0x40
UCLASS(Blueprintable, BlueprintType)
class A2_API UNetworkingGUI : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	// ctor 0x145466a70 (default ctor: InternalConstructor 0x145382ed0 does not forward the initializer)
	UNetworkingGUI();

	// Non-reflected. Named from its default value: no shipping reader was found (no code calls UNetworkingGUI::StaticClass 0x145382220).
	FString ServerAddress; // shipping +0x30
};
