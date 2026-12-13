// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UAxMothershipTransactionComponent.generated.h"

class APawn;

// shipping size 0xB8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UAxMothershipTransactionComponent : public UActorComponent
{
	GENERATED_BODY()

public:

	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void Server_GrantFeaturedCosmetic(const APawn* TargetPlayer); // thunk 0x143cabc60
};
