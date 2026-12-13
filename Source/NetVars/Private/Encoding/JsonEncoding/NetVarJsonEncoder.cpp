// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446432d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446434e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144643560); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14464ee30); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446d7530): cited-game function CHANGED since CL 22284 (0x14465b4f0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144660b90); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446dce90): cited-game function CHANGED since CL 22284 (0x144660fb0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144661820); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144661e20); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446683a0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446e5fa0): cited-game function CHANGED since CL 22284 (0x14466ade0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144677a40); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14467a830); re-reconstruct from the 31419 binary
// NOTE: NetVars JSON loader (bin0 helper #4). Done: NetVarReadJsonFile 0x1446e1880, NetVarLoadJsonRootObject 0x1446e5960, NetVarJsonObjectToNode 0x1446e5fa0 control flow.
// NOTE: (bin0 helper #5) Done: JSON->node converter NetVarJsonDecodeNode 0x1446d7530, context FNetVarJsonContext (ctor 0x1446c57b0 / dtor 0x1446c7b90),
// NOTE:   object children 0x1446d5ee0, number/bool/string decode 0x1446d56b0/0x1446d5a20/0x1446d5970 (shipping file BaseEncodings.cpp), wired into 0x1446e5fa0.
// NOTE: The decoder-map entries for the "type" branch are pushed by the registrars (NetworkedVariable.cpp). (Theo) Done: array nodes (factory 0x144643560[22284], decode 0x1446d5b20): the
// NOTE:   null child they used to return crashed NetVarJsonDecodeObject on config.json "worldObjects": [] (editor41).
// NOTE: Findings: 0x1446f6c40 / 0x1446683a0[22284] / 0x14467a830[22284] are the inlined FAnsiStringView overloads of FJsonObject::TryGetStringField / HasField / TryGetField
// NOTE:   (shipping source passed ANSI literals); 0x14117eaf0 = MakeShared<FJsonValueObject>; 0x141182dc0 = FJsonObject::GetField(FStringView, EJson),
// NOTE:   0x141182300 = FJsonValue::AsString, 0x141182070 = AsNumber, 0x141181fb0 = AsBool, 0x14118c2c0 = TryGetNumberField(float&), 0x14118b110 = TryGetBoolField.
#include "NetVarJsonEncoder.h"
#include "Dom/JsonObject.h"
#include "Dom/JsonValue.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "HAL/PlatformFileManager.h"
#include "GenericPlatform/GenericPlatformFile.h"
#include "Misc/FileHelper.h"

// 0x1446e1880
TSharedPtr<FJsonObject> NetVarReadJsonFile(FString JsonFilePath, bool& bOutSuccess, FString& OutInfoMessage)
{
	if (!FPlatformFileManager::Get().GetPlatformFile().FileExists(*JsonFilePath)) // 0x141026010 / 0x14102acc0, vtable +0x78
	{
		bOutSuccess = false;
		OutInfoMessage = TEXT("Read Json Failed, Was not able to find file");
		return nullptr;
	}

	FString JsonString = "";
	if (!FFileHelper::LoadFileToString(JsonString, *JsonFilePath)) // 0x1410f8670 (default hash/read flags: r8 = r9 = 0)
	{
		bOutSuccess = false;
		OutInfoMessage = TEXT("Read Json Failed, Was not able to load the file");
		return nullptr;
	}

	TSharedPtr<FJsonObject> RetJsonObject;
	if (!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(JsonString), RetJsonObject)) // 0x141199c80, 0x14117d2e0 (flags 0)
	{
		bOutSuccess = false;
		OutInfoMessage = TEXT("Read Json Failed, Was not able to parse the string");
		return nullptr;
	}

	bOutSuccess = true;
	OutInfoMessage = TEXT(""); // &Data (the shared empty TCHAR string)
	return RetJsonObject;
}

// 0x1446e5fa0
FNetVarNodePtr NetVarJsonObjectToNode(TSharedPtr<FJsonObject> JsonObject, bool& bOutSuccess, FString& OutInfoMessage, FString RootName)
{
	if (!bOutSuccess)
	{
		return FNetVarNodePtr();
	}
	if (!JsonObject.IsValid())
	{
		return FNetVarNodePtr();
	}

	// The three FAnsiStringView overloads below are deprecated in 5.4; shipping calls them (ANSI literals in the source).
PRAGMA_DISABLE_DEPRECATION_WARNINGS
	if (RootName.IsEmpty()) // shipping: Num <= 1
	{
		JsonObject->TryGetStringField("key", RootName); // 0x1446f6c40 
	}

	(void)OutInfoMessage;
	if (JsonObject->HasField("value")) // 0x1446683a0[22284], string 0x1480232e4[22284]
	{
		FNetVarJsonContext Context(JsonObject->TryGetField("value"), RootName); // 0x14467a830[22284], 0x1446c57b0 (RootName copied, 0x140fcdca0)
		return NetVarJsonDecodeNode(Context, FName(RootName.Len(), RootName.GetCharArray().GetData())); // 0x141149ae0 (FNAME_Add), 0x1446d7530
	}
	else
	{
		TSharedPtr<FJsonValue> RootValue = MakeShared<FJsonValueObject>(JsonObject); // 0x14117eaf0
		FNetVarJsonContext Context(RootValue, RootName);
		return NetVarJsonDecodeNode(Context, FName(RootName.Len(), RootName.GetCharArray().GetData()));
	}
PRAGMA_ENABLE_DEPRECATION_WARNINGS
}

// ---------------------------------------------------------------------------------------------------------------------
// JSON -> node conversion
// ---------------------------------------------------------------------------------------------------------------------

TMap<FName, FNetVarJsonDecoderFn> GNetVarJsonDecoders; // 0x14957D580[22284]

// 0x1446c57b0
FNetVarJsonContext::FNetVarJsonContext(const TSharedPtr<FJsonValue>& InValue, FString InName)
{
	Value = InValue;
	Name = InName;
}

// 0x1446c7b90 (Name, Value, Object, Unknown00 released by their own destructors)
FNetVarJsonContext::~FNetVarJsonContext()
{
}

// The ANSI-literal field names below hit the FAnsiStringView overloads, deprecated in 5.4. Shipping calls them.
PRAGMA_DISABLE_DEPRECATION_WARNINGS

// 0x1446d56b0 (BaseEncodings.cpp:26)
void NetVarJsonDecodeNumber(FNetVarJsonContext& Context, FNetworkedNumber* Node)
{
	if (Context.Object.IsSet())
	{
		if (!Context.Object.GetValue()->TryGetNumberField("value", Node->Value)) // StringCast 0x140ff51e0 + 0x14118c2c0
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to find \"value\" property in config")); // logrec 0x1480e1d50
		}
	}
	else
	{
		Node->Value = (float)Context.Value.GetValue()->AsNumber(); // 0x141182070, cvtsd2ss
	}
}

// 0x1446d5a20 (BaseEncodings.cpp:52)
void NetVarJsonDecodeBool(FNetVarJsonContext& Context, FNetworkedBool* Node)
{
	if (Context.Object.IsSet())
	{
		if (!Context.Object.GetValue()->TryGetBoolField("value", Node->Value)) // StringCast 0x140ff51e0 + 0x14118b110
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to find \"value\" property in config")); // logrec 0x1480e1e30
		}
	}
	else
	{
		Node->Value = Context.Value.GetValue()->AsBool(); // 0x141181fb0
	}
}

// 0x1446d5970 (BaseEncodings.cpp:77)
void NetVarJsonDecodeString(FNetVarJsonContext& Context, FNetworkedString* Node)
{
	if (Context.Object.IsSet())
	{
		if (!Context.Object.GetValue()->TryGetStringField("value", Node->Value)) // 0x1446f6c40
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to find \"value\" property in config")); // logrec 0x1480e1e50
		}
	}
	else
	{
		Node->Value = Context.Value.GetValue()->AsString(); // 0x141182300
	}
}

// 0x1446d5ee0
void NetVarJsonDecodeObject(FNetVarJsonContext& Context, FNetworkedObject* Node)
{
	TSharedPtr<FJsonObject> JsonObject = Context.Value.GetValue()->AsObject(); // FJsonValue vtable slot 0, copied
	for (const TPair<FString, TSharedPtr<FJsonValue>>& Field : JsonObject->Values)
	{
		FNetVarJsonContext ChildContext(Field.Value, Field.Key);
		FNetVarNodePtr Child = NetVarJsonDecodeNode(ChildContext, FName(Field.Key.Len(), Field.Key.GetCharArray().GetData())); // 0x141149ae0, 0x1446d7530
		// Shipping keeps the raw child pointer for the key, then moves the owner into Children (+0x88) and adds Name -> index (TSet emplace 0x141042150).
		// It also calls GetTypeHash(Child->Name) (0x1411553e0) first and discards the result.
		FNetworkedVariable* ChildNode = Child.Get();
		const int32 ChildIndex = Node->Children.Add(MoveTemp(Child));
		Node->ChildIndices.Add(ChildNode->Name, ChildIndex);
	}
}

// 0x1446d5b20: one child per array element, named by its index (FString::FromInt -> FName(Len, Data, FNAME_Add) 0x141149ae0).
void NetVarJsonDecodeArray(FNetVarJsonContext& Context, FNetworkedArray* Node)
{
	const TArray<TSharedPtr<FJsonValue>> Elements = Context.Value.GetValue()->AsArray(); // 0x141181e80, copied (Value read unchecked, as for objects)
	int32 Index = 0;
	for (const TSharedPtr<FJsonValue>& Element : Elements)
	{
		FNetVarJsonContext ChildContext(Element, FString::FromInt(Index));
		const FString IndexString = FString::FromInt(Index);
		FNetVarNodePtr Child = NetVarJsonDecodeNode(ChildContext, FName(IndexString.Len(), IndexString.GetCharArray().GetData())); // 0x1446d7530
		// Same insert as the object decoder: GetTypeHash(Child->Name) discarded, Children (+0x88) add, then Name -> index (0x141042150).
		FNetworkedVariable* ChildNode = Child.Get();
		const int32 ChildIndex = Node->Children.Add(MoveTemp(Child));
		Node->ChildIndices.Add(ChildNode->Name, ChildIndex);
		++Index;
	}
}

// 0x1446d7530
FNetVarNodePtr NetVarJsonDecodeNode(FNetVarJsonContext& Context, FName Name)
{
	TSharedPtr<FJsonObject> JsonObject;
	if (Context.Object.IsSet())
	{
		JsonObject = Context.Object.GetValue();
	}
	else
	{
		// Shipping reads the value's type without checking Value.IsSet().
		switch (Context.Value.GetValue()->Type)
		{
		case EJson::String:
		{
			FNetVarNodePtr Node = NetVarMakeStringNode(Name); // 0x1446bc4d0
			NetVarJsonDecodeString(Context, static_cast<FNetworkedString*>(Node.Get())); // inlined here in shipping
			return Node;
		}
		case EJson::Number:
		{
			FNetVarNodePtr Node = NetVarMakeNumberNode(Name); // inlined here in shipping (Malloc 0x48 ... 0x1446c1980)
			NetVarJsonDecodeNumber(Context, static_cast<FNetworkedNumber*>(Node.Get())); // 0x1446d56b0
			return Node;
		}
		case EJson::Boolean:
		{
			FNetVarNodePtr Node = NetVarMakeBoolNode(Name); // inlined here in shipping (Malloc 0x40 ... 0x1446c1aa0)
			NetVarJsonDecodeBool(Context, static_cast<FNetworkedBool*>(Node.Get())); // 0x1446d5a20
			return Node;
		}
		case EJson::Array:
		{
			FNetVarNodePtr Node = NetVarMakeArrayNode(Name); // 0x144643560[22284]
			NetVarJsonDecodeArray(Context, static_cast<FNetworkedArray*>(Node.Get())); // 0x1446d5b20
			return Node;
		}
		case EJson::Object:
		{
			FJsonValue* JsonValue = Context.Value.IsSet() ? Context.Value.GetValue().Get() : nullptr; // cmove on the set flag (+0x40)
			JsonObject = JsonValue->AsObject();
			break;
		}
		default:
			return FNetVarNodePtr();
		}
	}

	if (JsonObject->HasField("type")) // 0x1446683a0[22284], string 0x14737bddc[22284]
	{
		// Typed value: dispatch to the decoder registered for the type name.
		Context.Object = JsonObject;
		Context.Value = JsonObject->TryGetField("value"); // 0x14467a830[22284], TOptional assign 0x14464ee30[22284]
		const TSharedPtr<FJsonValue> TypeField = JsonObject->GetField<EJson::String>("type"); // StringCast 0x140ff51e0 + 0x141182dc0(.., EJson::String)
		const FString TypeString = TypeField->AsString(); // 0x141182300
		const FName TypeName(TypeString.Len(), TypeString.GetCharArray().GetData()); // 0x141149ae0
		return GNetVarJsonDecoders.FindChecked(TypeName)(Context, Name); // inlined lookup on 0x14957D580[22284]; shipping has no not-found handling
	}

	if (JsonObject->TryGetField("value")) // 0x14467a830[22284] (temporary, released right away)
	{
		TSharedPtr<FJsonValue> InnerValue = JsonObject->TryGetField("value");
		Context.Object = JsonObject;
		Context.Value = JsonObject->TryGetField("value"); // 0x14464ee30[22284]
		switch (InnerValue->Type)
		{
		case EJson::String:
		{
			FNetVarNodePtr Node = NetVarMakeStringNode(Name); // 0x1446bc4d0
			NetVarJsonDecodeString(Context, static_cast<FNetworkedString*>(Node.Get())); // 0x1446d5970
			return Node;
		}
		case EJson::Number:
		{
			FNetVarNodePtr Node = NetVarMakeNumberNode(Name); // 0x1446432d0[22284]
			NetVarJsonDecodeNumber(Context, static_cast<FNetworkedNumber*>(Node.Get())); // 0x1446d56b0
			return Node;
		}
		case EJson::Boolean:
		{
			FNetVarNodePtr Node = NetVarMakeBoolNode(Name); // 0x1446434e0[22284]
			NetVarJsonDecodeBool(Context, static_cast<FNetworkedBool*>(Node.Get())); // 0x1446d5a20
			return Node;
		}
		case EJson::Array:
		{
			FNetVarNodePtr Node = NetVarMakeArrayNode(Name); // 0x144643560[22284]
			NetVarJsonDecodeArray(Context, static_cast<FNetworkedArray*>(Node.Get())); // 0x1446d5b20
			return Node;
		}
		default:
			break; // object/null "value": falls through to the object node
		}
	}

	// Object node (FNetworkedObject ctor 0x1446c5500 inlined: Malloc 0xA0, type 1, vtable 0x1480df458).
	FNetworkedObject* ObjectNode = new FNetworkedObject(Name);
	NetVarTrackObjectAllocation(ObjectNode); // 0x1446c1bf0
	NetVarJsonDecodeObject(Context, ObjectNode); // 0x1446d5ee0
	return FNetVarNodePtr(ObjectNode);
}

PRAGMA_ENABLE_DEPRECATION_WARNINGS

// 0x1446e5960
FNetVarNodePtr NetVarLoadJsonRootObject(FString JsonFilePath, bool& bOutSuccess, FString& OutInfoMessage, FString RootName)
{
	TSharedPtr<FJsonObject> JsonObject = NetVarReadJsonFile(JsonFilePath, bOutSuccess, OutInfoMessage);
	if (!bOutSuccess)
	{
		UE_LOG(LogTemp, Error, TEXT("There was an error loading the json at the path, %s, %s"), *JsonFilePath, *OutInfoMessage); // NetVarJsonEncoder.cpp:245
		return FNetVarNodePtr();
	}
	return NetVarJsonObjectToNode(JsonObject, bOutSuccess, OutInfoMessage, RootName);
}

// =====================================================================================================================
// Node -> JSON encoding (table 0x14968e760, visitors 0x1446dc840.., writer 0x144677a40[22284])
// =====================================================================================================================
#include "Serialization/JsonWriter.h"
#include "Misc/Base64.h"
#include "NetVarStore.h"

TArray<FNetVarJsonEncoderFn> GNetVarJsonEncoders = { nullptr }; // 0x14968e760 (type ids start at 1, like the other per-type tables)

namespace
{
	void SetValue(FNetVarJsonContext& Out, TSharedPtr<FJsonValue> Value)
	{
		Out.Value = MoveTemp(Value); // +0x30 (set flag +0x40)
	}

	// Name: the caller's key, or the node's name when that is empty (`if (Name.Len() <= 1) Name = Node->Name.ToString()`, 0x1411ad690[22284])
	void SetName(FNetVarJsonContext& Out, const FNetworkedVariable* Node, FString&& Name)
	{
		if (Name.Len() <= 0)
		{
			Name = Node->Name.ToString();
		}
		Out.Name = MoveTemp(Name); // +0x48
	}

	// Triple: one number when all three components are equal, else [a, b, c] (0x144661e20[22284] / 0x144661820[22284])
	TSharedPtr<FJsonValue> EncodeTriple(double A, double B, double C)
	{
		if (A == B && A == C)
		{
			return MakeShared<FJsonValueNumber>(A);
		}
		TArray<TSharedPtr<FJsonValue>> Elements;
		Elements.Reserve(3); // 0x140fdc540(3)
		Elements.Add(MakeShared<FJsonValueNumber>(A));
		Elements.Add(MakeShared<FJsonValueNumber>(B));
		Elements.Add(MakeShared<FJsonValueNumber>(C));
		return MakeShared<FJsonValueArray>(Elements);
	}
}

TSharedPtr<FJsonValue> NetVarJsonEncodedValue(const FNetVarJsonContext& Encoded)
{
	if (Encoded.Object.IsSet()) // +0x28
	{
		return MakeShared<FJsonValueObject>(Encoded.Object.GetValue()); // 0x14117eaf0
	}
	return Encoded.Value.IsSet() ? Encoded.Value.GetValue() : TSharedPtr<FJsonValue>(); // +0x30
}

TSharedPtr<FJsonValue> NetVarJsonEncodeNode(const FNetworkedVariable* Node, FString* OutName)
{
	if (Node == nullptr || Node->Type >= GNetVarJsonEncoders.Num() || GNetVarJsonEncoders[Node->Type] == nullptr) // `if (type < dword 0x14968e768)`
	{
		return TSharedPtr<FJsonValue>();
	}
	FNetVarJsonContext Encoded{ TSharedPtr<FJsonValue>(), FString() };
	Encoded.Value.Reset();
	GNetVarJsonEncoders[Node->Type](Encoded, Node, FString());
	if (OutName != nullptr)
	{
		*OutName = Encoded.Name;
	}
	return NetVarJsonEncodedValue(Encoded);
}

void NetVarJsonEncodePlain(FNetVarJsonContext& Out, const FNetworkedVariable* Node, FString Name, FNetVarJsonVisitFn Visit)
{
	SetName(Out, Node, MoveTemp(Name));
	Visit(Out, Node);
}

void NetVarJsonEncodeTyped(FNetVarJsonContext& Out, const FNetworkedVariable* Node, FString Name, FName TypeName, FNetVarJsonVisitFn Visit)
{
	if (!Out.Object.IsSet()) // +0x28
	{
		TSharedPtr<FJsonObject> Typed = MakeShared<FJsonObject>(); // 0x1411de030
		Typed->SetStringField(TEXT("type"), TypeName.ToString()); // 0x1411daa50[22284]
		Out.Object = Typed;
	}
	SetName(Out, Node, MoveTemp(Name));
	Visit(Out, Node);
	Out.Object.GetValue()->SetField(TEXT("value"), Out.Value.IsSet() ? Out.Value.GetValue() : TSharedPtr<FJsonValue>()); // 0x1411da360[22284]
}

// 0x1446dc840
void NetVarJsonVisitNumber(FNetVarJsonContext& Out, const FNetworkedVariable* Node)
{
	const FNetworkedNumber* Number = static_cast<const FNetworkedNumber*>(Node);
	SetValue(Out, MakeShared<FJsonValueNumber>(Number->Value)); // +0x38 (float -> double)
	float Min, Max;
	FMemory::Memcpy(&Min, Number->Unknown3C, 4); // +0x3C
	FMemory::Memcpy(&Max, Number->Unknown3C + 4, 4); // +0x40
	if (Out.Object.IsSet() && (Min != 0.f || Max != 0.f))
	{
		Out.Object.GetValue()->SetNumberField(TEXT("minValue"), Min); // 0x1411da430[22284]
		Out.Object.GetValue()->SetNumberField(TEXT("maxValue"), Max);
	}
}

// 0x1446dcd10
void NetVarJsonVisitBool(FNetVarJsonContext& Out, const FNetworkedVariable* Node)
{
	SetValue(Out, MakeShared<FJsonValueBoolean>(static_cast<const FNetworkedBool*>(Node)->Value)); // +0x38
}

// 0x1446dcbd0
void NetVarJsonVisitString(FNetVarJsonContext& Out, const FNetworkedVariable* Node)
{
	SetValue(Out, MakeShared<FJsonValueString>(static_cast<const FNetworkedString*>(Node)->Value)); // 0x1411de290 on +0x38
}

// 0x144660b90[22284]: base64 of the bytes (0x143113160), as a string
void NetVarJsonVisitBytes(FNetVarJsonContext& Out, const FNetworkedVariable* Node)
{
	SetValue(Out, MakeShared<FJsonValueString>(FBase64::Encode(static_cast<const FNetworkedBytes*>(Node)->Value)));
}

// 0x144661e20[22284]
void NetVarJsonVisitVector3(FNetVarJsonContext& Out, const FNetworkedVariable* Node)
{
	const FVector& V = static_cast<const FNetworkedVector3*>(Node)->Value; // +0x38 / +0x40 / +0x48
	SetValue(Out, EncodeTriple(V.X, V.Y, V.Z));
}

// 0x144661820[22284] (same shape as the vector; the decoder reads [Pitch, Yaw, Roll])
void NetVarJsonVisitRotation(FNetVarJsonContext& Out, const FNetworkedVariable* Node)
{
	const FRotator& R = static_cast<const FNetworkedRotation*>(Node)->Value;
	SetValue(Out, EncodeTriple(R.Pitch, R.Yaw, R.Roll));
}

// 0x1446dd210: every child through the table, keyed by the child's encoded name
void NetVarJsonVisitObject(FNetVarJsonContext& Out, const FNetworkedVariable* Node)
{
	TSharedPtr<FJsonObject> Object = MakeShared<FJsonObject>();
	for (const FNetVarNodePtr& Child : static_cast<const FNetworkedObjectBase*>(Node)->Children) // +0x88 / +0x90
	{
		FString ChildName;
		const TSharedPtr<FJsonValue> Value = NetVarJsonEncodeNode(Child.Get(), &ChildName);
		Object->SetField(ChildName, Value.IsValid() ? Value : MakeShared<FJsonValueNull>()); // 0x1411da390[22284]
	}
	SetValue(Out, MakeShared<FJsonValueObject>(Object)); // Malloc 0x30 + vtable 0x1493EAE00[22284]
}

// 0x1446dce90: the children's values in order
void NetVarJsonVisitArray(FNetVarJsonContext& Out, const FNetworkedVariable* Node)
{
	TArray<TSharedPtr<FJsonValue>> Elements;
	for (const FNetVarNodePtr& Child : static_cast<const FNetworkedObjectBase*>(Node)->Children)
	{
		const TSharedPtr<FJsonValue> Value = NetVarJsonEncodeNode(Child.Get());
		Elements.Add(Value.IsValid() ? Value : MakeShared<FJsonValueNull>());
	}
	SetValue(Out, MakeShared<FJsonValueArray>(Elements)); // 0x1411de0b0
}

// 0x144677a40[22284]
bool NetVarWriteJsonFile(FString JsonFilePath, const FNetworkedVariable* Node)
{
	TSharedPtr<FJsonObject> Root = MakeShared<FJsonObject>();
	FString Key;
	TSharedPtr<FJsonValue> Value = NetVarJsonEncodeNode(Node, &Key);
	if (!Value.IsValid())
	{
		Value = MakeShared<FJsonValueNull>();
	}
	Root->SetField(TEXT("value"), Value);   // 0x1411da360[22284]
	Root->SetStringField(TEXT("key"), Key); // 0x1411dab40[22284]
	FString Json;
	const TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&Json, 0); // 0x1411d2830[22284]
	if (!FJsonSerializer::Serialize(Root.ToSharedRef(), Writer, true)) // 0x1411e0370[22284]
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to seralize")); // NetVarJsonEncoder.cpp:189 (sic)
		return false;
	}
	UE_LOG(LogTemp, Log, TEXT("Saving %s to path %s"), *Json, *JsonFilePath); // :196
	if (!FFileHelper::SaveStringToFile(Json, *JsonFilePath, FFileHelper::EEncodingOptions::AutoDetect, &IFileManager::Get(), 0)) // 0x143151a60[22284]
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to write to path %s"), *JsonFilePath); // :199
		return false;
	}
	return true;
}
