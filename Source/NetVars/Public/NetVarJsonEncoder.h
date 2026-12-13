// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// NetVars JSON loading (shipping source: NetVars\Private\Encoding\JsonEncoding\NetVarJsonEncoder.cpp, from logrec 0x1480e2238).
// Function names are INFERRED (no symbols); signatures follow the binary (by-value FStrings are freed by the callee in shipping).
#pragma once

#include "CoreMinimal.h"
#include "NetworkedVariable.h"
#include "Dom/JsonObject.h"
#include "Dom/JsonValue.h"

// JSON -> node decoding context (INFERRED name). Shipping sizeof 0x58: ctor 0x1446c57b0, dtor 0x1446c7b90 (member dtors, reverse order).
struct NETVARS_API FNetVarJsonContext
{
	// 0x1446c57b0: all three optionals unset, Value = InValue, Name = InName (the by-value FString is freed by the callee).
	FNetVarJsonContext(const TSharedPtr<FJsonValue>& InValue, FString InName);
	// 0x1446c7b90
	~FNetVarJsonContext();
	FNetVarJsonContext(const FNetVarJsonContext&) = delete;
	FNetVarJsonContext& operator=(const FNetVarJsonContext&) = delete;

	TOptional<TSharedPtr<void>> Unknown00;          // +0x00 (set flag +0x10). NOTE: the ctor 0x1446c57b0 leaves it unset and the dtor resets it; no reconstructed decoder sets or reads it, so its pointee type is unknown
	TOptional<TSharedPtr<FJsonObject>> Object;      // +0x18 (set flag +0x28) the enclosing {"value": ...} object, when the value came from one
	TOptional<TSharedPtr<FJsonValue>> Value;        // +0x30 (set flag +0x40) the JSON value to decode
	FString Name;                                   // +0x48
};
static_assert(sizeof(FNetVarJsonContext) == 0x58, "shipping sizeof 0x58");

// Per-type JSON decoders keyed by type name (the "type" field). TMap 0x14957D580[22284], filled by the type registrars.
// Filled by the type registrars (keys: the type-name FName globals 0x149C08510[22284].., values 0x1447094f0[22284]..; NetworkedVariable.cpp), and by
// SandboxEngine for "ObjectPrefab" / "ObjectMetaData".
using FNetVarJsonDecoderFn = FNetVarNodePtr (*)(FNetVarJsonContext& Context, FName Name);
extern NETVARS_API TMap<FName, FNetVarJsonDecoderFn> GNetVarJsonDecoders;

// 0x1446d7530: decodes Context into a node named Name (Name by value in r8). Shipping file of the per-type helpers: BaseEncodings.cpp.
NETVARS_API FNetVarNodePtr NetVarJsonDecodeNode(FNetVarJsonContext& Context, FName Name);

// Per-type "fill from context" helpers (BaseEncodings.cpp in shipping; INFERRED names).
NETVARS_API void NetVarJsonDecodeNumber(FNetVarJsonContext& Context, FNetworkedNumber* Node); // 0x1446d56b0 (BaseEncodings.cpp:26)
NETVARS_API void NetVarJsonDecodeBool(FNetVarJsonContext& Context, FNetworkedBool* Node);     // 0x1446d5a20 (BaseEncodings.cpp:52)
NETVARS_API void NetVarJsonDecodeString(FNetVarJsonContext& Context, FNetworkedString* Node); // 0x1446d5970 (BaseEncodings.cpp:77)
NETVARS_API void NetVarJsonDecodeObject(FNetVarJsonContext& Context, FNetworkedObject* Node); // 0x1446d5ee0
NETVARS_API void NetVarJsonDecodeArray(FNetVarJsonContext& Context, FNetworkedArray* Node);   // 0x1446d5b20

// 0x1446e1880: reads and parses a JSON file. bOutSuccess / OutInfoMessage carry the shipping messages.
NETVARS_API TSharedPtr<FJsonObject> NetVarReadJsonFile(FString JsonFilePath, bool& bOutSuccess, FString& OutInfoMessage);

// 0x1446e5fa0: converts a parsed JSON object into a node tree named RootName (or the object's "key" field when RootName is empty).
NETVARS_API FNetVarNodePtr NetVarJsonObjectToNode(TSharedPtr<FJsonObject> JsonObject, bool& bOutSuccess, FString& OutInfoMessage, FString RootName);

// 0x1446e5960: NetVarReadJsonFile + NetVarJsonObjectToNode, with an Error log on failure.
// Used by UA2Config::InitParameterTables 0x1454301d0[22284] with FPaths::Combine(ProjectContentDir, "NetVars", "config.json") and RootName "root".
// Shipping's `if (Root) 0x1446d8600(Root)` at the caller is the inlined FNetVarNodePtr deleter.
NETVARS_API FNetVarNodePtr NetVarLoadJsonRootObject(FString JsonFilePath, bool& bOutSuccess, FString& OutInfoMessage, FString RootName);

// ---------------------------------------------------------------------------------------------------------------------
// Node -> JSON encoding (the per-type table 0x14968e760 and its users 0x1446dce90 / 0x1446dd210 / 0x144677a40[22284]).
// An encoder fills an FNetVarJsonContext (the same 0x58 struct the decoders read): Value = the JSON value, Object = the
// {"type": <type name>, "value": ...} wrapper when the node needs its type spelled out, Name = the key (the node's name when the
// caller passes an empty one).
using FNetVarJsonEncoderFn = void (*)(FNetVarJsonContext& Out, const FNetworkedVariable* Node, FString Name);
extern NETVARS_API TArray<FNetVarJsonEncoderFn> GNetVarJsonEncoders; // 0x14968e760, index = node type id (pushed by the registrars)

// Per-type value visitors (0x1446dc840 number, 0x1446dcd10 bool, 0x1446dcbd0 string, 0x144660b90[22284] bytes, 0x144661e20[22284] vector,
// 0x144661820[22284] rotation, 0x1446dd210 object, 0x1446dce90 array): set Out.Value (number adds minValue/maxValue to Out.Object when set).
NETVARS_API void NetVarJsonVisitNumber(FNetVarJsonContext& Out, const FNetworkedVariable* Node);
NETVARS_API void NetVarJsonVisitBool(FNetVarJsonContext& Out, const FNetworkedVariable* Node);
NETVARS_API void NetVarJsonVisitString(FNetVarJsonContext& Out, const FNetworkedVariable* Node);
NETVARS_API void NetVarJsonVisitBytes(FNetVarJsonContext& Out, const FNetworkedVariable* Node);
NETVARS_API void NetVarJsonVisitVector3(FNetVarJsonContext& Out, const FNetworkedVariable* Node);
NETVARS_API void NetVarJsonVisitRotation(FNetVarJsonContext& Out, const FNetworkedVariable* Node);
NETVARS_API void NetVarJsonVisitObject(FNetVarJsonContext& Out, const FNetworkedVariable* Node);
NETVARS_API void NetVarJsonVisitArray(FNetVarJsonContext& Out, const FNetworkedVariable* Node);

using FNetVarJsonVisitFn = void (*)(FNetVarJsonContext& Out, const FNetworkedVariable* Node);
// 0x14470bb80[22284] / 0x14470bc50[22284] / 0x14470b9e0[22284] / 0x144791840 pattern: Name (or the node's name), then the visitor.
NETVARS_API void NetVarJsonEncodePlain(FNetVarJsonContext& Out, const FNetworkedVariable* Node, FString Name, FNetVarJsonVisitFn Visit);
// 0x14470c890[22284] pattern: Object = {"type": TypeName}, Name, the visitor, then Object["value"] = Value.
NETVARS_API void NetVarJsonEncodeTyped(FNetVarJsonContext& Out, const FNetworkedVariable* Node, FString Name, FName TypeName, FNetVarJsonVisitFn Visit);

// 0x144667c70[22284]: the value to store for an encoded node (the type wrapper object when there is one, else the plain value).
NETVARS_API TSharedPtr<FJsonValue> NetVarJsonEncodedValue(const FNetVarJsonContext& Encoded);
// Table lookup on Node->Type (shipping skips nodes whose type id is past the table).
NETVARS_API TSharedPtr<FJsonValue> NetVarJsonEncodeNode(const FNetworkedVariable* Node, FString* OutName = nullptr);

// 0x144677a40[22284]: writes Node as {"value": <encoded node>, "key": <its name>} to JsonFilePath (pretty-printed writer). Logs and returns false when
// serialization or the file write fails. JsonFilePath by value (freed by the callee in shipping).
NETVARS_API bool NetVarWriteJsonFile(FString JsonFilePath, const FNetworkedVariable* Node);
