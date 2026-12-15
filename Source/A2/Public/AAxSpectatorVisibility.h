// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AAxSpectatorVisibility.generated.h"


// shipping size 0x2A8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AAxSpectatorVisibility : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	bool bEditorTestMode = false; // 0x02A0

	AAxSpectatorVisibility(); // 0x14551f130
	virtual void BeginPlay() override; // slot 114, 0x145525710
};
