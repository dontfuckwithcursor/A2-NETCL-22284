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

// native thunk 0x14538e440, impl 0x1454ff340
void UProgressionButtonComponent::OnPressed()
{
	UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>(); // 0x144702b00 (not null-checked in shipping)
	// 0x144726fa0: the "TargetQuest" leaf of the Luau property bag (+0x2D0); its string is parsed as a GUID (FGuid::Parse 0x1410fbde0).
	TOptional<FNetVarRef> Field = A2PropertyBag::Field(this, FName(TEXT("TargetQuest")));
	if (!Field.IsSet())
	{
		return;
	}
	const FString QuestString = A2PropertyBag::GetString(this, FName(TEXT("TargetQuest")));
	FGuid QuestID;
	if (!FGuid::Parse(QuestString, QuestID))
	{
		return;
	}
	// 0x14468b0d0[22284]: the client's GetQuestState on its QuestInstance. Inactive / Active / Completed quests toggle between running and stopped.
	const FAARuntimeQuestState State = ClientProgression->GetQuestState(ClientProgression->QuestInstance, QuestID);
	if ((uint8)State.State - 1 <= 2)
	{
		if (ClientProgression->IsQuestRunning(QuestID)) // RunningQuests (+0x3E0) scan, inlined
		{
			ClientProgression->StopQuest(QuestID, EQuestDelegateEndReason::Canceled); // 0x144716a30
		}
		else
		{
			ClientProgression->StartQuest(QuestID); // 0x144693840[22284]
		}
	}
}

// slot 204, 0x14546d7b0[22284]: the string default "TargetQuest" = "", then the base defaults (0x144767990).
void UProgressionButtonComponent::LuauSlot204_BuildDefaults(FNetworkedObject* Defaults)
{
	FNetworkedString* Node = new FNetworkedString(FName("TargetQuest"), FString(TEXT(""))); // Malloc 0x50, type 4
	NetVarTrackStringAllocation(Node);
	const int32 Index = Defaults->Children.Add(FNetVarNodePtr(Node));
	Defaults->ChildIndices.Add(Node->Name, Index);
	Super::LuauSlot204_BuildDefaults(Defaults);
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
