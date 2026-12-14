#include "AA2UniversalQuestKioskActor.h"
#include "UClientProgression.h"
#include "Engine/World.h"

// slot 114, shipping 0x145435480: refresh on quest progress, and on approach (OnApproach, +0x2A0).
void AA2UniversalQuestKioskActor::BeginPlay()
{
	Super::BeginPlay(); // AA2SharedKioskActor::BeginPlay 0x145434900
	if (UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>()) // 0x144702b00
	{
		ClientProgression->OnQuestProgressionUpdated.AddDynamic(this, &AA2UniversalQuestKioskActor::OnQuestProgressionUpdated); // +0x300
		OnApproach.AddDynamic(this, &AA2UniversalQuestKioskActor::UpdateQuestLineData); // +0x2A0
	}
}

// native thunk 0x145353870
void AA2UniversalQuestKioskActor::OnQuestProgressionUpdated(const FAAPlayerQuestInstance& QuestProgression)
{

	// impl 0x145449a60 (thunk)
	UpdateQuestLineData();
}

// native thunk 0x145354140
void AA2UniversalQuestKioskActor::UpdateQuestLineData()
{
	// TODO: reconstruct from IDA
}

