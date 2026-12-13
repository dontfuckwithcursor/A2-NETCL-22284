// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446401d0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446c59d0): cited-game function CHANGED since CL 22284 (0x14464c430); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446f1700): cited-game function CHANGED since CL 22284 (0x144675a60); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145358380); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145358dd0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453c81b0): cited-game function CHANGED since CL 22284 (0x145372580); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453725de); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453725e6); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x145372677); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453726c8); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453c9380): owned function CHANGED since CL 22284 (0x145373730); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145374750); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145379f90); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14537a031); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453eb700); re-reconstruct from the 31419 binary
// NOTE: done: AddFeatureFlag (0x1453b8e00), AddFeatureFlagWithValue (0x1453b8ee0), GetFeatureFlag (0x1453c6d80), Initialize (0x1453c9380),
// NOTE:   GetWorld (slot 49, 0x140ff23c0), BindToWorld (0x145379f90[22284]: "config"/"featureFlags" FindOrAddObject 0x145358380[22284] + Subscribe 0x145358dd0[22284]),
// NOTE:   the subscription callback 0x145374750[22284], ApplyFeatureFlagValue 0x1453c81b0 + its helpers 0x1453c85c0 (default value) / 0x1453c8330 (command line).
// NOTE: ctor 0x145317ba0 is the implicit one (member initializers; +0x108 = FString("") is FNetVarSubscriptionHandle's default).
// NOTE: Finding: 0x145374750[22284] does not rebuild FeatureFlagsByName; it re-applies every definition (same body as Initialize's third loop).
// NOTE: Finding: ApplyFeatureFlagValue's NetVars part only looks "config" -> "featureFlags" up and releases the refs (no value is read in shipping).
// NOTE: Runtime: the subscription registers only once UNetVarSystem's ctor 0x1446c59d0 builds the registry/manager (bin0 #10); no null guards added.
#include "UA2FeatureFlagSubsystem.h"
#include "NetVarSubscriptionRegistry.h"
#include "U_Interface_NetVarSystem.h"
#include "UNetVarSystem.h"
#include "UNetVarsManager.h"
#include "Engine/World.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

namespace
{
	// Shipping: one shared A2-module FName global each (dynamic initializers 0x140efb466[22284] / 0x140efbb46[22284], ANSI FName ctor 0x141149d20), also read
	// by AVRPawn, AAxGameState and UA2OutOfBoundsComponent. File-local here until a shared key header is reconstructed.
	const FName NAME_NetVarConfig("config");             // 0x149d70ad8
	const FName NAME_NetVarFeatureFlags("featureFlags"); // 0x149d71130
}

void UA2FeatureFlagSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	// All three loops iterate by-value copies (FString copy per element) in shipping.
	for (FA2FeatureFlag Def : FeatureFlagDefinitions)
	{
		FeatureFlagsByName.Add(Def.Name, Def); // 0x1453b1ce0
	}
	for (FA2FeatureFlagValue Value : FeatureFlagValues)
	{
		FeatureFlagValuesByName.Add(Value.Name, Value); // 0x1453b1ed0
	}
	// Inlined in shipping: the same body as 0x145374750[22284] (by-value copy, unchecked FeatureFlagsByName lookup, ApplyFeatureFlagValue 0x1453c81b0).
	OnFeatureFlagsNetVarChanged();
}

// slot 49, 0x140ff23c0
UWorld* UA2FeatureFlagSubsystem::GetWorld() const
{
	return BoundWorld; // +0x118
}

// native thunk 0x145318f50
void UA2FeatureFlagSubsystem::AddFeatureFlag(const FA2FeatureFlag& NewFlag)
{
	FeatureFlagsByName.Add(NewFlag.Name, NewFlag);
	ApplyFeatureFlagValue(FeatureFlagsByName.FindChecked(NewFlag.Name));
}

// native thunk 0x145319080
void UA2FeatureFlagSubsystem::AddFeatureFlagWithValue(const FA2FeatureFlag& NewFlag, const FA2FeatureFlagValue& NewValue)
{
	FA2FeatureFlag Flag;
	Flag.Name = NewFlag.Name;
	Flag.Type = NewFlag.Type;
	Flag.Defined = true;
	switch (NewFlag.Type)
	{
	case EA2FeatureFlagValueType::Bool:
		Flag.BoolVal = NewValue.BoolVal;
		break;
	case EA2FeatureFlagValueType::String:
		Flag.StringVal = NewValue.StringVal;
		break;
	case EA2FeatureFlagValueType::Int:
		Flag.IntVal = NewValue.IntVal;
		break;
	case EA2FeatureFlagValueType::Float:
		Flag.FloatVal = NewValue.FloatVal;
		break;
	}
	FeatureFlagsByName.Add(NewFlag.Name, Flag);
}

// native thunk 0x1453194e0, impl 0x1453c6d80
bool UA2FeatureFlagSubsystem::GetFeatureFlag(FName FlagName, FA2FeatureFlag& OutFlag)
{
	if (const FA2FeatureFlag* Found = FeatureFlagsByName.Find(FlagName))
	{
		OutFlag = *Found;
		return true;
	}
	return false;
}

// 0x145379f90[22284]
void UA2FeatureFlagSubsystem::BindToWorld(UWorld* InWorld)
{
#if !WITH_CASE_PRESERVING_NAME
	// Layout checks (inside a member for access to the protected members). Shipping offsets from 0x145317ba0 / 0x145379f90[22284] / 0x140ff23c0.
	static_assert(STRUCT_OFFSET(UA2FeatureFlagSubsystem, FeatureFlagsByName) == 0x40, "shipping +0x40");
	static_assert(STRUCT_OFFSET(UA2FeatureFlagSubsystem, FeatureFlagValuesByName) == 0xA0, "shipping +0xA0");
	static_assert(STRUCT_OFFSET(UA2FeatureFlagSubsystem, bBoundToWorld) == 0xF0, "shipping +0xF0");
	static_assert(STRUCT_OFFSET(UA2FeatureFlagSubsystem, FeatureFlagsSubscription) == 0xF8, "shipping +0xF8");
	static_assert(STRUCT_OFFSET(UA2FeatureFlagSubsystem, BoundWorld) == 0x118, "shipping +0x118");
	static_assert(sizeof(UA2FeatureFlagSubsystem) == 0x120, "shipping size 0x120");
#endif

	BoundWorld = InWorld; // +0x118
	// Shipping order: subscribe into a temporary handle, run the callback once, release the path ref (0x1446f1700), and only then move-assign the
	// handle into +0xF8 (0x14537a031[22284]). The immediately-invoked lambda keeps that order without default-constructing a local handle (shipping has
	// no FString ctor call here). INFERRED source shape.
	FeatureFlagsSubscription = [this]()
	{
		// UNetVarsManager::Get 0x1446e0de0 on GetWorld() (vtable +0x188), netVarSystem (+0x58), GetRootRef 0x1411a14a0.
		FNetVarRef FeatureFlagsRef = FNetVarRef::FindOrAddObject(UNetVarsManager::Get(GetWorld())->netVarSystem->GetRootRef(),
			NAME_NetVarConfig, NAME_NetVarFeatureFlags); // 0x145358380[22284]
		// Holder +0x30 = the subscription manager; template instance 0x145358dd0[22284] bound to 0x145374750[22284].
		FNetVarSubscriptionHandle NewSubscription = FeatureFlagsRef.Holder->SubscriptionManager->Subscribe(FeatureFlagsRef, this,
			&UA2FeatureFlagSubsystem::OnFeatureFlagsNetVarChanged);
		OnFeatureFlagsNetVarChanged(); // 0x145374750[22284]
		return NewSubscription;
	}();
	bBoundToWorld = true; // +0xF0
	OnFeatureFlagsNetVarChanged(); // 0x145374750[22284] (tail call)
}

// 0x145374750[22284]
void UA2FeatureFlagSubsystem::OnFeatureFlagsNetVarChanged()
{
	for (FA2FeatureFlag Def : FeatureFlagDefinitions) // by-value copy (FString copy 0x140fcdca0)
	{
		// No null check in shipping: a miss passes address 8 (pair + 8 with a null pair).
		ApplyFeatureFlagValue(FeatureFlagsByName.FindChecked(Def.Name)); // 0x1453c81b0
	}
}

// 0x1453c85c0
void UA2FeatureFlagSubsystem::ApplyFeatureFlagDefaultValue(FA2FeatureFlag& Flag)
{
	if (FeatureFlagValuesByName.Contains(Flag.Name))
	{
		// Shipping copies the value (non-const local), so the FString assignment below is the range assign (AssignRange 0x140fd16e0).
		FA2FeatureFlagValue Value = FeatureFlagValuesByName.FindChecked(Flag.Name); // second lookup, no null check
		switch (Flag.Type)
		{
		case EA2FeatureFlagValueType::Bool:
			Flag.BoolVal = Value.BoolVal;
			Flag.Defined = true;
			break;
		case EA2FeatureFlagValueType::String:
			Flag.Defined = true;
			Flag.StringVal = Value.StringVal;
			break;
		case EA2FeatureFlagValueType::Int:
			Flag.IntVal = Value.IntVal;
			Flag.Defined = true;
			break;
		case EA2FeatureFlagValueType::Float:
			Flag.Defined = true;
			Flag.FloatVal = Value.FloatVal;
			break;
		}
	}
	else
	{
		// record 0x148653e40, A2\Source\A2\Private\A2FeatureFlagSubsystem.cpp:108, LogTemp Warning
		UE_LOG(LogTemp, Warning, TEXT("Feature Flag %s wasn't provided a default value. It might still get a value through other means"), *Flag.Name.ToString());
	}
}

// 0x1453c8330 (this is not read)
void UA2FeatureFlagSubsystem::ApplyFeatureFlagCommandLineValue(FA2FeatureFlag& Flag)
{
	FString StringValue; // zeroed at entry, freed at exit
	switch (Flag.Type)
	{
	case EA2FeatureFlagValueType::Bool:
	{
		bool BoolValue;
		if (FParse::Bool(FCommandLine::Get(), *FString::Printf(TEXT("%s="), *Flag.Name.ToString()), BoolValue)) // 0x1410ca630, 0x141110590
		{
			Flag.BoolVal = BoolValue;
			Flag.Defined = true;
		}
		break;
	}
	case EA2FeatureFlagValueType::String:
		if (FParse::Value(FCommandLine::Get(), *FString::Printf(TEXT("%s="), *Flag.Name.ToString()), StringValue, true, nullptr)) // 0x141130f80
		{
			Flag.Defined = true;
			Flag.StringVal = StringValue; // non-const lvalue: range assign 0x140fd16e0
		}
		break;
	case EA2FeatureFlagValueType::Int:
	{
		int32 IntValue;
		if (FParse::Value(FCommandLine::Get(), *FString::Printf(TEXT("%s="), *Flag.Name.ToString()), IntValue)) // 0x141130a50
		{
			Flag.IntVal = IntValue;
			Flag.Defined = true;
		}
		break;
	}
	case EA2FeatureFlagValueType::Float:
	{
		float FloatValue;
		if (FParse::Value(FCommandLine::Get(), *FString::Printf(TEXT("%s="), *Flag.Name.ToString()), FloatValue)) // 0x141130ca0
		{
			Flag.FloatVal = FloatValue;
			Flag.Defined = true;
		}
		break;
	}
	}
}

// 0x1453c81b0
void UA2FeatureFlagSubsystem::ApplyFeatureFlagValue(FA2FeatureFlag& Flag)
{
	ApplyFeatureFlagDefaultValue(Flag);     // 0x1453c85c0
	ApplyFeatureFlagCommandLineValue(Flag); // 0x1453c8330
	if (UWorld* World = GetWorld()) // vtable +0x188
	{
		UNetVarsManager* NetVarsManager = UNetVarsManager::Get(World); // 0x1446e0de0
		// NOTE: shipping also has three more TOptional<FNetVarRef> stack slots (bIsSet cleared at 0x1453725de[22284]..0x1453725e6[22284]) that are
		// never set and only run their (no-op, unset) destructors at 0x145372677[22284]..0x1453726c8[22284]. They read and write nothing, so there is
		// no behaviour to reconstruct (compiler stack slots of unset optionals).
		TOptional<FNetVarRef> ConfigRef = NetVarsManager->netVarSystem->GetRootRef().FindChild(NAME_NetVarConfig, false); // 0x1411a14a0, 0x1446401d0[22284]
		if (ConfigRef.IsSet())
		{
			// Looked up and released at once; no value is read in shipping.
			TOptional<FNetVarRef> FeatureFlagsRef = ConfigRef.GetValue().FindChild(NAME_NetVarFeatureFlags, false); // 0x1446401d0[22284]
		}
	}
}
