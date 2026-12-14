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

	// CL 31419 Blueprint parameter tables (non-reflected): name -> value offset for each type (globals 0x1496da5e0 bool, 0x1496da540 float,
	// 0x1496da680 string) and the matching name lists (0x149d70108, 0x149d700f8, 0x149d70118), built once by 0x145301480.
	static TMap<FName, int32> BoolParameterOffsets;
	static TMap<FName, int32> FloatParameterOffsets;
	static TMap<FName, int32> StringParameterOffsets;
	static TArray<FString> BoolParameterNames;
	static TArray<FString> FloatParameterNames;
	static TArray<FString> StringParameterNames;

	// Deviation D-31419-CONFIG: the NetConfig value block is not reconstructed; the A2 config shim (UA2Config.cpp) fills these two hooks.
	// ResolveValueBuffer stands in for 0x1452ffb20 + the value buffer pointer (+0x130); BuildParameterTables for the once-only 0x145301480,
	// which shipping runs from Initialize (slot 88, 0x1453012f0) and the name getters (here also from the Blueprint getters).
	static const uint8* (*ResolveValueBuffer)(const UObject* Context);
	static void (*BuildParameterTables)();
};
