#include "UAAConfig.h"

TMap<FName, int32> UAAConfig::BoolParameterOffsets;
TMap<FName, int32> UAAConfig::FloatParameterOffsets;
TMap<FName, int32> UAAConfig::StringParameterOffsets;
TArray<FString> UAAConfig::BoolParameterNames;
TArray<FString> UAAConfig::FloatParameterNames;
TArray<FString> UAAConfig::StringParameterNames;
const uint8* (*UAAConfig::ResolveValueBuffer)(const UObject* Context) = nullptr;
void (*UAAConfig::BuildParameterTables)() = nullptr;

// Looks Name up in a parameter table; the value is read at that offset in Context's value buffer (0x1452ffb20, buffer +0x130).
static const uint8* FindBlueprintConfigValue(const TMap<FName, int32>& Offsets, const UObject* Context, FName Name)
{
	if (UAAConfig::BuildParameterTables != nullptr)
	{
		UAAConfig::BuildParameterTables(); // D-31419-CONFIG: shipping built the tables in Initialize
	}
	const uint8* Values = UAAConfig::ResolveValueBuffer != nullptr ? UAAConfig::ResolveValueBuffer(Context) : nullptr;
	const int32* Offset = Offsets.Find(Name);
	return Offset != nullptr && Values != nullptr ? Values + *Offset : nullptr;
}

// native thunk 0x1452ffd70
bool UAAConfig::BlueprintGetConfigBool(const UObject* Context, FName VariableName)
{
	// inline in the thunk: false for an unknown name
	const uint8* Value = FindBlueprintConfigValue(BoolParameterOffsets, Context, VariableName);
	return Value != nullptr ? *reinterpret_cast<const bool*>(Value) : false;
}

// native thunk 0x1452ffef0
float UAAConfig::BlueprintGetConfigFloat(const UObject* Context, FName VariableName)
{
	// inline in the thunk: 0 for an unknown name
	const uint8* Value = FindBlueprintConfigValue(FloatParameterOffsets, Context, VariableName);
	return Value != nullptr ? *reinterpret_cast<const float*>(Value) : 0.f;
}

// native thunk 0x145300070
FString UAAConfig::BlueprintGetConfigString(const UObject* Context, FName VariableName)
{
	// inline in the thunk: an empty string for an unknown name
	const uint8* Value = FindBlueprintConfigValue(StringParameterOffsets, Context, VariableName);
	return Value != nullptr ? *reinterpret_cast<const FString*>(Value) : FString(TEXT(""));
}

// native thunk 0x145300270
void UAAConfig::BlueprintSubscribeConfigBool(const UObject* Context, FName VariableName, FBoolUpdateEvent Event)
{
	// impl 0x1452fefe0: adds Event (wrapped) to the value block's subscriber list for the name's value (0x1452fecc0, 0x145305b20); it is called
	// when the live config changes. Deviation D-31419-CONFIG: the shim's values never change, so no subscription is kept.
}

// native thunk 0x145300390
void UAAConfig::BlueprintSubscribeConfigFloat(const UObject* Context, FName VariableName, FFloatUpdateEvent Event)
{
	// impl 0x1452ff1e0: adds Event (wrapped) to the value block's subscriber list for the name's value (0x1452fecc0, 0x145305b20); it is called
	// when the live config changes. Deviation D-31419-CONFIG: the shim's values never change, so no subscription is kept.
}

// native thunk 0x1453004b0
void UAAConfig::BlueprintSubscribeConfigString(const UObject* Context, FName VariableName, FStringUpdateEvent Event)
{
	// impl 0x1452ff3e0: adds Event (wrapped) to the value block's subscriber list for the name's value (0x1452fecc0, 0x145305b20); it is called
	// when the live config changes. Deviation D-31419-CONFIG: the shim's values never change, so no subscription is kept.
}

// native thunk 0x1453005d0
TArray<FString> UAAConfig::GetBoolValueParameterNames()
{
	// inline in the thunk: builds the tables once (0x145301480), then copies the name list (0x149d70108)
	if (BuildParameterTables != nullptr)
	{
		BuildParameterTables();
	}
	return BoolParameterNames;
}

// native thunk 0x145300700
TArray<FString> UAAConfig::GetFloatValueParameterNames()
{
	// inline in the thunk: builds the tables once (0x145301480), then copies the name list (0x149d700f8)
	if (BuildParameterTables != nullptr)
	{
		BuildParameterTables();
	}
	return FloatParameterNames;
}

// native thunk 0x145300830
TArray<FString> UAAConfig::GetStringValueParameterNames()
{
	// inline in the thunk: builds the tables once (0x145301480), then copies the name list (0x149d70118)
	if (BuildParameterTables != nullptr)
	{
		BuildParameterTables();
	}
	return StringParameterNames;
}

