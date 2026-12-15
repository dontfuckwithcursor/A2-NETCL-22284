#include "UProgressionBallSpawner.h"
#include "UClientProgression.h"
#include "USharedProgression.h"
#include "Engine/World.h"

// ctor 0x1454e6320 (Super = ULuauBehavior 0x144748860)
UProgressionBallSpawner::UProgressionBallSpawner()
{
	ComponentName = FString("progressionBallSpawner"); // +0x368
}


// slot 192, 0x1454f8c60: one 0x1447d5f50 call per property (UProgressionBallSpawner::StaticClass() = Z_Construct_UClass_UProgressionBallSpawner_NoRegister each time).
void UProgressionBallSpawner::LuauSlot192_RegisterNetworkedProperties(FLuauBehaviorNetworkedProperties& Out)
{
	Out.AddNetworkedProperty(UProgressionBallSpawner::StaticClass(), "TargetQuests", "TargetQuests", false);
}

void UProgressionBallSpawner::UpdateBallState()
{
	if (ActiveQuests.Num() == 0)
	{
		if (bBallSpawned)
		{
			FDespawnBall.Broadcast(); // +0x460, 0x14322ca20
			bBallSpawned = false;
		}
	}
	else if (!bBallSpawned)
	{
		FSpawnBall.Broadcast(); // +0x450
		bBallSpawned = true;
	}
}

// slot 197, 0x1454ffbc0. ActiveQuests is not cleared first (shipping).
void UProgressionBallSpawner::LuauSlot197_OnServerDataChanged()
{
	Super::LuauSlot197_OnServerDataChanged(); // 0x1447718a0
	UClientProgression* Progression = GetWorld()->GetSubsystem<UClientProgression>(); // 0x144702b00
	if (Progression == nullptr)
	{
		return;
	}
	Progression->UnregisterQuestListener(this); // 0x145518ad0(subobject +0x30, this)
	for (const FProgressionQuestReference& Quest : TargetQuests) // +0x470
	{
		if (!Quest.Guid.IsValid())
		{
			continue;
		}
		const FGuid QuestID = Quest.Guid;
		FA2QuestDelegateSet& Delegates = Progression->RegisterQuestListener(QuestID, this); // 0x1454f9000
		if (Progression->IsQuestRunning(QuestID)) // RunningQuests (+0x4F0) lookup, inlined
		{
			ActiveQuests.Add(QuestID); // +0x488
		}
		// weak lambdas {this, QuestID} (vtables 0x14867ad88 / 0x14867adf0)
		Delegates.OnQuestStarted.AddWeakLambda(this, [this, QuestID]() // 0x1454e9c60
		{
			ActiveQuests.Add(QuestID);
			UpdateBallState();
		});
		Delegates.OnQuestEnded.AddWeakLambda(this, [this, QuestID](EQuestDelegateEndReason) // 0x1454ea020
		{
			ActiveQuests.Remove(QuestID);
			UpdateBallState();
		});
	}
	UpdateBallState();
}
