// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446bc830); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144745a90): cited-game function CHANGED since CL 22284 (0x1446bdcc0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453e7ca0): cited-game function CHANGED since CL 22284 (0x1446cd5e0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454478a0): cited-game function CHANGED since CL 22284 (0x1446f05e0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144781440): cited-game function CHANGED since CL 22284 (0x1446fe400); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144719cf0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14471e560); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14471fd50); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454e6870): owned function CHANGED since CL 22284 (0x145456120); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145458c10); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14545e090); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144751f70): owned function CHANGED since CL 22284 (0x14545e530); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454f87e0): owned function CHANGED since CL 22284 (0x145467bb0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454f9000): cited-game function CHANGED since CL 22284 (0x1454684e0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145500800): owned function CHANGED since CL 22284 (0x14546ffe0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145470990); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145470ee0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145471ba0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145471e70); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done: ctor (0x1454e6870, default ctor; ULuauBehavior() 0x144748860 without an initializer) and the five ULuauBehavior slot
// NOTE:   overrides: 191 0x1454f87e0, 196 0x145471ba0[22284], 200 0x144751f70, 207 0x145471e70[22284], 208 0x145500800, plus the two quest delegate
// NOTE:   targets 0x145470ee0[22284] / 0x145470990[22284].
// NOTE: Slots 196/200 use ISharedProgression::RegisterQuestListener 0x1454f9000 / UnregisterQuestListener 0x145518ad0 (listener and count
// NOTE:   maps at interface +0xC0 / +0x1E0).
// NOTE: Slot 191: Version 2 with one migration (key 2 -> thunk 0x14545e090[22284] -> 0x145458c10[22284]), reconstructed as RockWallMigrateToV2.
#include "URockWallQuestComponent.h"
#include "UClientProgression.h"
#include "Engine/World.h"
#include "NetworkedVariable.h"

// 0x1454e6870. The UPROPERTY arrays/struct/delegates are zeroed (+0x450..+0x4F8); ThrusterResponseType byte +0x490 = 0.
// ComponentName is move-assigned from an ANSI-built temporary (0x140fcdf50, "rockWallQuest" 0x14856a550[22284]); DefaultNetVarNames = {} is
// TSet's initializer_list operator= (inlined Reset, then Append 0x1453e79a0 with an empty list). Each registration calls
// URockWallQuestComponent::StaticClass (0x145390c30) again; property name == net var name for all five (ANSI 0x1485162c0[22284], 0x1485162a8[22284],
// 0x148516290[22284], 0x14851abc8[22284], 0x14849adc8[22284]).
URockWallQuestComponent::URockWallQuestComponent()
{
	ThrusterResponseType = EA2RockWallThrusterResponseType::FailOnThrusters; // +0x490 = 0
	ComponentName = FString("rockWallQuest");
	DefaultNetVarNames = {};
}

// 0x145458c10[22284] (via the TFunction thunk 0x14545e090[22284]): ObjectData.Properties["ThrusterResponseType"] = the serialized Luau enum value
// (vtable 0x148050468[22284]: name "ThrusterResponseType", enum type id 3, value 0) through 0x144719cf0[22284]. The serialized bytes, from the
// FMemoryWriter in 0x144719cf0[22284]: the Luau value format version (byte 0x149692c58, constant 2: no writer), 1, the type descriptor
// (0x14471fd50[22284]: FBitWriter 1 bit 1, 3 bits tag 7, 12 bits type id 3 -> 0x3F 0x00; 2 bytes since its +2 flag is set), then the value
// (slot 1 0x14471e560[22284] without the name: the byte at +0x28 = 0). An existing Properties child gets its byte array replaced (0x143d3eca0),
// otherwise a type-6 node is added (Malloc 0x50, tracker 0x1446bc830[22284]); "Properties" itself is created when missing.
static void RockWallMigrateToV2(FNetworkedObject* ObjectData)
{
	const FName PropertiesName("Properties");
	FNetworkedObject* Properties = nullptr;
	if (const int32* Index = ObjectData->ChildIndices.Find(PropertiesName)) // 0x144745a90
	{
		Properties = static_cast<FNetworkedObject*>(ObjectData->Children[*Index].Get());
	}
	if (Properties == nullptr)
	{
		Properties = new FNetworkedObject(PropertiesName); // Malloc 0xA0 + 0x144733110
		NetVarTrackObjectAllocation(Properties);           // 0x1447300f0
		const int32 NewIndex = ObjectData->Children.Add(FNetVarNodePtr(Properties));
		ObjectData->ChildIndices.Add(PropertiesName, NewIndex);
	}
	TArray<uint8> Bytes;
	Bytes.Add(2);    // Luau value format version (0x149692c58)
	Bytes.Add(1);
	Bytes.Add(0x3F); // type descriptor: 1 | (7 << 1) | (3 << 4)
	Bytes.Add(0x00);
	Bytes.Add(0);    // EA2RockWallThrusterResponseType value 0
	const FName Name("ThrusterResponseType");
	if (Properties->ChildIndices.Find(Name) != nullptr)
	{
		if (FNetworkedVariable* Existing = Properties->FindChildByName(Name)) // 0x144781440
		{
			static_cast<FNetworkedBytes*>(Existing)->Value = MoveTemp(Bytes); // node +0x38, no type check in shipping
			return;
		}
	}
	FNetworkedBytes* Node = new FNetworkedBytes(Name, Bytes);
	NetVarTrackBytesAllocation(Node);
	const int32 NewIndex = Properties->Children.Add(FNetVarNodePtr(Node));
	Properties->ChildIndices.Add(Name, NewIndex);
}

// slot 191, 0x1454f87e0: {Version 2, { 2 -> RockWallMigrateToV2 }}
FLuauBehaviorMigrations URockWallQuestComponent::LuauSlot191_GetMigrations()
{
	FLuauBehaviorMigrations Migrations;
	Migrations.Version = 2;
	Migrations.Migrations.Add(2, [](FNetworkedObject* ObjectData) { RockWallMigrateToV2(ObjectData); });
	return Migrations;
}

// slot 197, 0x145471ba0[22284]
void URockWallQuestComponent::LuauSlot197_OnServerDataChanged()
{
	Super::LuauSlot197_OnServerDataChanged(); // 0x1454478a0
	if (!TargetQuest.Guid.IsValid()) // the four dwords of +0x480 OR-ed
	{
		return;
	}
	UClientProgression* Progression = GetWorld()->GetSubsystem<UClientProgression>(); // 0x144702b00
	if (Progression == nullptr)
	{
		return;
	}
	Progression->UnregisterQuestListener(this); // 0x145518ad0(subobject +0x30, this)
	FA2QuestDelegateSet& Delegates = Progression->RegisterQuestListener(TargetQuest.Guid, this); // 0x1454f9000(+0x30, &TargetQuest, this)
	Delegates.OnQuestStarted.AddUObject(this, &URockWallQuestComponent::HandleQuestStarted); // 0x143fad730
	Delegates.OnQuestEnded.AddUObject(this, &URockWallQuestComponent::HandleQuestEnded);    // 0x14327a240 on +0x20
	OnServerDataChangedEvent.Broadcast(); // +0x4D8
}

// slot 201, 0x144751f70
void URockWallQuestComponent::LuauSlot201_UnbindNetVars()
{
	Super::LuauSlot201_UnbindNetVars(); // 0x1453e7ca0
	if (UClientProgression* Progression = GetWorld()->GetSubsystem<UClientProgression>())
	{
		Progression->UnregisterQuestListener(this);
	}
	OnCleanupEvent.Broadcast(); // +0x498
}

// slot 208, 0x145471e70[22284]
void URockWallQuestComponent::LuauSlot208_ShowQuestObjects()
{
	OnStartInspectionEvent.Broadcast(); // +0x4E8
}

// slot 209, 0x145500800
void URockWallQuestComponent::LuauSlot209_HideQuestObjects()
{
	OnEndInspectionEvent.Broadcast(); // +0x4A8
}

// 0x145470ee0[22284]
void URockWallQuestComponent::HandleQuestStarted()
{
	OnQuestStartEvent.Broadcast(); // +0x4C8
}

// 0x145470990[22284]
void URockWallQuestComponent::HandleQuestEnded(EQuestDelegateEndReason EndReason)
{
	OnQuestEndEvent.Broadcast(EndReason); // +0x4B8
}

// slot 192, 0x1454f8eb0: one 0x1447d5f50 call per property (URockWallQuestComponent::StaticClass() = Z_Construct_UClass_URockWallQuestComponent_NoRegister each time).
void URockWallQuestComponent::LuauSlot192_RegisterNetworkedProperties(FLuauBehaviorNetworkedProperties& Out)
{
	Out.AddNetworkedProperty(URockWallQuestComponent::StaticClass(), "DisabledHandholds", "DisabledHandholds", false);
	Out.AddNetworkedProperty(URockWallQuestComponent::StaticClass(), "FailureHandholds", "FailureHandholds", false);
	Out.AddNetworkedProperty(URockWallQuestComponent::StaticClass(), "RequiredHandholds", "RequiredHandholds", false);
	Out.AddNetworkedProperty(URockWallQuestComponent::StaticClass(), "TargetQuest", "TargetQuest", false);
	Out.AddNetworkedProperty(URockWallQuestComponent::StaticClass(), "ThrusterResponseType", "ThrusterResponseType", false);
	Out.AddNetworkedProperty(URockWallQuestComponent::StaticClass(), "QuestParams", "QuestParams", false);
}
