// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "NetConfigTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "UImGuiDebuggable.h"
#include "UAAConfig.generated.h"

class UObject;

// shipping size 0x1E8
UCLASS(Blueprintable, BlueprintType)
class NETCONFIG_API UAAConfig : public UWorldSubsystem, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_DELEGATE_OneParam(FBoolUpdateEvent, bool, Value);
	DECLARE_DYNAMIC_DELEGATE_OneParam(FFloatUpdateEvent, float, Value);
	DECLARE_DYNAMIC_DELEGATE_OneParam(FStringUpdateEvent, const FString&, Value);

	UFUNCTION(BlueprintPure, Category="A2")
	static bool BlueprintGetConfigBool(const UObject* Context, FName VariableName); // thunk 0x1452ffd70
	UFUNCTION(BlueprintPure, Category="A2")
	static float BlueprintGetConfigFloat(const UObject* Context, FName VariableName); // thunk 0x1452ffef0
	UFUNCTION(BlueprintPure, Category="A2")
	static FString BlueprintGetConfigString(const UObject* Context, FName VariableName); // thunk 0x145300070
	UFUNCTION(BlueprintCallable, Category="A2")
	static void BlueprintSubscribeConfigBool(const UObject* Context, FName VariableName, FBoolUpdateEvent Event); // thunk 0x145300270
	UFUNCTION(BlueprintCallable, Category="A2")
	static void BlueprintSubscribeConfigFloat(const UObject* Context, FName VariableName, FFloatUpdateEvent Event); // thunk 0x145300390
	UFUNCTION(BlueprintCallable, Category="A2")
	static void BlueprintSubscribeConfigString(const UObject* Context, FName VariableName, FStringUpdateEvent Event); // thunk 0x1453004b0
	UFUNCTION()
	static TArray<FString> GetBoolValueParameterNames(); // thunk 0x1453005d0
	UFUNCTION()
	static TArray<FString> GetFloatValueParameterNames(); // thunk 0x145300700
	UFUNCTION()
	static TArray<FString> GetStringValueParameterNames(); // thunk 0x145300830
};
