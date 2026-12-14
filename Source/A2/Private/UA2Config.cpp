// @wip (CL 31419 delta; deviation D-31419-CONFIG; see UA2Config.h)
// Seeding is the CL 22284 file path (UA2Config::ApplyConfigJsonValues / CopyConfigJsonValues), applied once to a shared block.
#include "UA2Config.h"
#include "UAAConfig.h"
#include "Misc/Paths.h"
#include "NetworkedVariable.h"
#include "NetVarJsonEncoder.h"
#include "A2NetVarUtils.h"

static void CopyConfigJsonValues(uint8* Block, const FA2ConfigSchemaNode* Node, const FNetworkedVariable* JsonNode)
{
	if (JsonNode == nullptr)
	{
		return;
	}
	const FNetworkedVariable* JsonChild = static_cast<const FNetworkedObjectBase*>(JsonNode)->FindChildByName(Node->Name);
	if (JsonChild == nullptr)
	{
		return;
	}
	if (Node->bIsGroup != 0)
	{
		if (JsonChild->Type != GNetVarTypeId_Object)
		{
			return;
		}
		for (const FA2ConfigSchemaNode* Child : static_cast<const FA2ConfigSchemaGroup*>(Node)->Children)
		{
			CopyConfigJsonValues(Block, Child, JsonChild);
		}
		return;
	}
	uint8* Value = Block + Node->Offset + 1;
	if (Node->Type == EA2ConfigValueType::Float && JsonChild->Type == GNetVarTypeId_Number)
	{
		*reinterpret_cast<float*>(Value) = static_cast<const FNetworkedNumber*>(JsonChild)->Value;
	}
	else if (Node->Type == EA2ConfigValueType::Bool && JsonChild->Type == GNetVarTypeId_Bool)
	{
		*reinterpret_cast<bool*>(Value) = static_cast<const FNetworkedBool*>(JsonChild)->Value;
	}
	else if (Node->Type == EA2ConfigValueType::String && JsonChild->Type == GNetVarTypeId_String)
	{
		*reinterpret_cast<FString*>(Value) = static_cast<const FNetworkedString*>(JsonChild)->Value;
	}
}

static FA2ConfigValueBlock& GetSeededConfigBlock()
{
	static FA2ConfigValueBlock Block(GA2ConfigSchema);
	static bool bSeeded = false;
	if (!bSeeded)
	{
		bSeeded = true;
		const FString JsonPath = FPaths::Combine(FPaths::ProjectContentDir(), FString("NetVars"), FString("config.json"));
		bool bSuccess = false;
		FString InfoMessage;
		FNetVarNodePtr Root = NetVarLoadJsonRootObject(JsonPath, bSuccess, InfoMessage, FString("root"));
		if (!bSuccess || !Root.IsValid())
		{
			UE_LOG(LogTemp, Warning, TEXT("UA2Config: could not load %s (%s); keeping schema defaults"), *JsonPath, *InfoMessage);
			return Block;
		}
		const FNetworkedVariable* ConfigNode = static_cast<FNetworkedObjectBase*>(Root.Get())->FindChildByName(FName("config"));
		if (ConfigNode != nullptr && ConfigNode->Type == GNetVarTypeId_Object)
		{
			for (const FA2ConfigSchemaNode* Group : GA2ConfigSchema->Children)
			{
				if (Group->bIsGroup != 0)
				{
					CopyConfigJsonValues(reinterpret_cast<uint8*>(&Block), Group, ConfigNode);
				}
			}
		}
	}
	return Block;
}

uint8* UA2Config::GetConfigValues(const UObject* Context)
{
	// shipping returns the static default block when Context has no world (0x149d6ff60)
	if (Context == nullptr || Context->GetWorld() == nullptr)
	{
		return reinterpret_cast<uint8*>(&GA2ConfigDefaultValues);
	}
	return reinterpret_cast<uint8*>(&GetSeededConfigBlock());
}

uint8* UA2Config::GetConfigValuePtr(const UObject* Context, const FA2ConfigKey& Key)
{
	if (Context == nullptr || Context->GetWorld() == nullptr)
	{
		return GA2ConfigDefaultValues.Values + Key.Offset; // 0x149d70090
	}
	return GetSeededConfigBlock().Values + Key.Offset;
}

// Deviation D-31419-CONFIG: feeds the UAAConfig Blueprint accessors from this shim.
// 0x145301480 collects, per type (float, bool, string, each its own pass), the schema leaves in pre-order and records each leaf's name ->
// value offset (+0x0C) and its name string. A later leaf with the same name replaces the earlier one in the offset table.
static void CollectConfigLeaves(const FA2ConfigSchemaNode* Node, EA2ConfigValueType Type, TArray<const FA2ConfigSchemaNode*>& Out)
{
	if (Node->bIsGroup != 0)
	{
		for (const FA2ConfigSchemaNode* Child : static_cast<const FA2ConfigSchemaGroup*>(Node)->Children)
		{
			CollectConfigLeaves(Child, Type, Out);
		}
	}
	else if (Node->Type == Type)
	{
		Out.Add(Node);
	}
}

static void BuildBlueprintConfigTables()
{
	static bool bBuilt = false; // 0x149d70258
	if (bBuilt)
	{
		return;
	}
	bBuilt = true;
	auto Fill = [](EA2ConfigValueType Type, TMap<FName, int32>& Offsets, TArray<FString>& Names)
	{
		Offsets.Reset();
		Names.Reset();
		TArray<const FA2ConfigSchemaNode*> Leaves;
		for (const FA2ConfigSchemaNode* Child : GA2ConfigSchema->Children)
		{
			CollectConfigLeaves(Child, Type, Leaves);
		}
		for (const FA2ConfigSchemaNode* Leaf : Leaves)
		{
			Names.Add(Leaf->Name.ToString());
			Offsets.Add(Leaf->Name, Leaf->Offset);
		}
	};
	Fill(EA2ConfigValueType::Float, UAAConfig::FloatParameterOffsets, UAAConfig::FloatParameterNames);
	Fill(EA2ConfigValueType::Bool, UAAConfig::BoolParameterOffsets, UAAConfig::BoolParameterNames);
	Fill(EA2ConfigValueType::String, UAAConfig::StringParameterOffsets, UAAConfig::StringParameterNames);
}

static const uint8* ResolveBlueprintConfigValues(const UObject* Context)
{
	if (Context == nullptr || Context->GetWorld() == nullptr)
	{
		return GA2ConfigDefaultValues.Values; // 0x149d6ff60 block
	}
	return GetSeededConfigBlock().Values;
}

static struct FA2ConfigBlueprintHooks
{
	FA2ConfigBlueprintHooks()
	{
		UAAConfig::ResolveValueBuffer = &ResolveBlueprintConfigValues;
		UAAConfig::BuildParameterTables = &BuildBlueprintConfigTables;
	}
} GA2ConfigBlueprintHooks;
