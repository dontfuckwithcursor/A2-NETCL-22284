// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AxCoreTypes.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "UA2NetworkUtilityBPFL.generated.h"

class AActor;
class UActorComponent;
class UObject;

// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class AXCORE_API UA2NetworkUtilityBPFL : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintPure, Category="A2")
	static EA2NetMode GetNetMode(const UObject* Context); // thunk 0x14469df90
	UFUNCTION(BlueprintPure, Category="A2")
	static bool HasActorAuthority(const AActor* Actor); // thunk 0x14469e0d0
	UFUNCTION(BlueprintPure, Category="A2")
	static bool HasActorComponentAuthority(const UActorComponent* ActorComponent); // thunk 0x14469e180
	UFUNCTION(BlueprintPure, Category="A2")
	static bool HasWorldAuthority(const UObject* Context); // thunk 0x14469e250
	UFUNCTION(BlueprintPure, Category="A2")
	static bool IsClient(const UObject* Context); // thunk 0x14469e3a0
	UFUNCTION(BlueprintPure, Category="A2")
	static bool IsClientOrStandalone(const UObject* Context); // thunk 0x14469e4f0
	UFUNCTION(BlueprintPure, Category="A2")
	static bool IsDedicatedServer(const UObject* Context); // thunk 0x14469e650
	UFUNCTION(BlueprintPure, Category="A2")
	static bool IsListenServer(const UObject* Context); // thunk 0x14469e770
	UFUNCTION(BlueprintPure, Category="A2")
	static bool IsNetworkedWorld(const UObject* Context); // thunk 0x14469e8c0
	UFUNCTION(BlueprintPure, Category="A2")
	static bool IsServer(const UObject* Context); // thunk 0x14469ea10
	UFUNCTION(BlueprintPure, Category="A2")
	static bool IsStandalone(const UObject* Context); // thunk 0x14469eb60
	UFUNCTION(BlueprintCallable, Category="A2")
	static void LogNetModeRoleAndLocallyControlled(AActor* Actor, const FString& Context); // thunk 0x14469ecb0
};
