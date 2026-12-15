// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14468b0d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144693840); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144716a30): cited-game function CHANGED since CL 22284 (0x144693ad0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144767990): cited-game function CHANGED since CL 22284 (0x1446e56d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x14546d7b0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454ff340): cited-game function CHANGED since CL 22284 (0x145470530); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1454718c0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done: OnPressed (impl 0x1454ff340).
#include "UProgressionButtonComponent.h"

#include "A2PropertyBag.h"
#include "UClientProgression.h"
#include "Engine/World.h"
#include "NetVarRef.h"
#include "NetworkedVariable.h"

// Shared Luau property migration helpers (URedCoinTimedQuestComponent.cpp); shipping inlines the same steps in 0x1454e8c90.
namespace RedCoinTimedQuest
{
	FNetworkedVariable* FindChild(const FNetworkedObjectBase* Parent, const FName& Name);
	FNetVarNodePtr TakeChild(FNetworkedObjectBase* Parent, const FName& Name);
	void WriteLuauProperty(FNetworkedObject* ObjectData, const FName& Name, const TArray<uint8>& ValueBytes);
	TArray<uint8> LuauGuid(const FGuid& Guid);
}

// slot 197, 0x145500080
void UProgressionButtonComponent::LuauSlot197_OnServerDataChanged()
{
	Super::LuauSlot197_OnServerDataChanged(); // 0x1447718a0
	OnServerDataChanged.Broadcast(); // +0x460, 0x14322ca20
}

// native thunk 0x14538e440, impl 0x1454ff340
void UProgressionButtonComponent::OnPressed()
{

	UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>(); // 0x144702b00 (not null-checked in shipping)
	// CL 31419: the quest is the reflected TargetQuest (+0x450), no longer the Luau property bag string.
	const FGuid& QuestID = TargetQuest.Guid;
	if (!QuestID.IsValid())
	{
		return;
	}
	// 0x14470ac90: GetQuestState on the client's QuestInstance (+0x330). Inactive / Active / Completed quests toggle between running and stopped.
	const FAARuntimeQuestState State = ClientProgression->GetQuestState(ClientProgression->QuestInstance, QuestID);
	if ((uint8)State.State - 1 <= 2)
	{
		if (ClientProgression->IsQuestRunning(QuestID)) // RunningQuests (+0x4F0) lookup, inlined
		{
			ClientProgression->StopQuest(QuestID, EQuestDelegateEndReason::Canceled); // 0x144716a30
		}
		else
		{
			ClientProgression->StartQuest(QuestID); // 0x144716110
		}
	}
}

// 0x1454e8c90 (via the TFunction thunk 0x1454ef7b0): version 1 kept TargetQuest as a string node in the object data; it is taken out
// (released) and written as the Luau GUID property. A missing node writes a zero GUID. No node type check in shipping.
static void ProgressionButtonMigrateToV2(FNetworkedObject* ObjectData)
{
	FGuid TargetQuestGuid;
	const FName TargetQuestName("TargetQuest");
	if (FNetworkedVariable* Node = RedCoinTimedQuest::FindChild(ObjectData, TargetQuestName)) // 0x144745a90
	{
		const FString GuidString = static_cast<FNetworkedString*>(Node)->Value; // +0x38
		FGuid::Parse(GuidString, TargetQuestGuid);                              // 0x1410fbde0
		RedCoinTimedQuest::TakeChild(ObjectData, TargetQuestName);              // 0x144776ec0, released 0x1446d8600
	}
	RedCoinTimedQuest::WriteLuauProperty(ObjectData, TargetQuestName, RedCoinTimedQuest::LuauGuid(TargetQuestGuid)); // 0x1447aec90
}

// slot 191, 0x1454f8530
FLuauBehaviorMigrations UProgressionButtonComponent::LuauSlot191_GetMigrations()
{
	FLuauBehaviorMigrations Migrations;
	Migrations.Version = 2;
	Migrations.Migrations.Add(2, [](FNetworkedObject* ObjectData) { ProgressionButtonMigrateToV2(ObjectData); });
	return Migrations;
}

// ctor 0x1454e6410 (shipping; ULuauBehavior() 0x144748860 first)
UProgressionButtonComponent::UProgressionButtonComponent()
{
	PrimaryComponentTick.bCanEverTick = false; // byte +0x42 &= 0xF9
	PrimaryComponentTick.bStartWithTickEnabled = false;
	ComponentName = FString("progressionButton"); // +0x360
	DefaultNetVarNames = { FName("TargetQuest") }; // +0x370
}

// slot 192, 0x1454f8ca0: one 0x1447d5f50 call per property (UProgressionButtonComponent::StaticClass() = Z_Construct_UClass_UProgressionButtonComponent_NoRegister each time).
void UProgressionButtonComponent::LuauSlot192_RegisterNetworkedProperties(FLuauBehaviorNetworkedProperties& Out)
{
	Out.AddNetworkedProperty(UProgressionButtonComponent::StaticClass(), "TargetQuest", "TargetQuest", false);
}
