// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14468ad20); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1452f6e30); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454ecf90): owned function CHANGED since CL 22284 (0x14545aff0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x14545b161); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454fd180): cited-game function CHANGED since CL 22284 (0x14546f410); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454ff960): cited-game function CHANGED since CL 22284 (0x145470ef0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145471f10); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14548d320); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done: ctor (0x1454e4780), BeginPlay (slot 114, 0x1454ecf90), all 3 UFUNCTIONs (OnButtonPressedLocally 0x1454fd180,
// NOTE:   OnRedCoinTimedQuestEndedLocally 0x1454ff960, OnThrustersStateChanged 0x145471f10[22284]), helpers FailActiveQuest 0x1454f5480
// NOTE:   and RemoveThrusterResponse 0x14548d320[22284] (private, non-reflected).
// NOTE: BeginPlay also binds OnRedCoinTimedQuestEndedLocally to the NON-reflected FA2OnRedCoinTimedQuestEndedLocally member at
// NOTE:   AA2RedCoinTimedQuestActor +0x330 (0x14545b161[22284]).
// NOTE: Findings: FailActiveQuest calls AA2TimedQuestActor vtable slot 230 (+0x730) = FailQuestFromUniqueClient (a virtual UFUNCTION,
// NOTE:   see its exec thunk 0x14349d740). The quest's IA2OwningConnectionInterface I-vtable +0x10 is called with the group's
// NOTE:   progress bit. 0x14468ad20[22284] = UA2QuestProgressComponent::GetProgressOnLocalClient impl.
#include "AA2RedCoinTimedQuestManagerActor.h"
#include "AA2RedCoinTimedQuestActor.h"
#include "AA2ProgressionButtonActor.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"
#include "UBasicBoostComponent.h"
#include "UA2QuestProgressComponent.h"
#include "Components/SceneComponent.h"

// shipping 0x1454e4780 (default ctor: AActor::AActor() fetches the initializer itself)
AA2RedCoinTimedQuestManagerActor::AA2RedCoinTimedQuestManagerActor()
{
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;
	ActiveGroupIndex = -1;
	ActivePairIndex = -1;
	NumberOfGroupCompletionsToComplete = 3;
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): ThrusterResponseType = EA2RedCoinTimedQuestManagerThrusterResponseType::FailOnThrusters;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
}
// slot 114, shipping 0x1454ecf90
void AA2RedCoinTimedQuestManagerActor::BeginPlay()
{
	Super::BeginPlay();

	for (FA2RedCoinTimedQuestArray& Group : Groups)
	{
		for (FA2RedCoinTimedQuestManagerPair& Pair : Group.Pairs)
		{
			if (Pair.Button && Pair.RedCoinTimedQuest)
			{
				Pair.Button->OnButtonPressedLocally.AddDynamic(this, &AA2RedCoinTimedQuestManagerActor::OnButtonPressedLocally);
				// 0x14545b161[22284]: non-reflected delegate at quest +0x330
				Pair.RedCoinTimedQuest->OnRedCoinTimedQuestEndedLocally.AddDynamic(this, &AA2RedCoinTimedQuestManagerActor::OnRedCoinTimedQuestEndedLocally);
				Pair.RedCoinTimedQuest->Button = Pair.Button;
			}
		}
	}
}
// shipping 0x1454f5480
bool AA2RedCoinTimedQuestManagerActor::FailActiveQuest()
{
	if (Groups.IsValidIndex(ActiveGroupIndex) && ActivePairIndex >= 0 && ActivePairIndex < Groups[ActiveGroupIndex].Pairs.Num())
	{
		// vtable slot 230 (+0x730)
		Groups[ActiveGroupIndex].Pairs[ActivePairIndex].RedCoinTimedQuest->FailQuestFromUniqueClient();
		ActiveGroupIndex = -1;
		ActivePairIndex = -1;
		return true;
	}
	return false;
}
// shipping 0x14548d320[22284]
void AA2RedCoinTimedQuestManagerActor::RemoveThrusterResponse(const AVRPawn* Pawn)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}
// native thunk 0x1453350f0, impl 0x1454fd180
void AA2RedCoinTimedQuestManagerActor::OnButtonPressedLocally(AA2ProgressionButtonActor* Button, AVRPawn* VRPawn)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}

// native thunk 0x1453351c0
void AA2RedCoinTimedQuestManagerActor::OnCheated()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1453358e0, impl 0x1454ff960
void AA2RedCoinTimedQuestManagerActor::OnRedCoinTimedQuestEndedLocally(AA2RedCoinTimedQuestActor* RedCoinTimedQuestActor, const bool bCompleteNotFail, AVRPawn* Pawn)
{
	if (Groups.IsValidIndex(ActiveGroupIndex) && ActivePairIndex >= 0 && ActivePairIndex < Groups[ActiveGroupIndex].Pairs.Num()
		&& Groups[ActiveGroupIndex].Pairs[ActivePairIndex].RedCoinTimedQuest == RedCoinTimedQuestActor)
	{
		ActiveGroupIndex = -1;
		ActivePairIndex = -1;
	}
	RemoveThrusterResponse(Pawn);
}



#if 0 // CL 31419: the CL 22284 reconstruction below has no 31419 counterpart under the same name
       // (UFUNCTION/type renamed or removed). Kept as reference for the 31419 equivalent; not compiled.
// native thunk 0x1452f6e30[22284], impl 0x145471f10[22284]
void AA2RedCoinTimedQuestManagerActor::OnThrustersStateChanged(const AVRPawn* Pawn, const bool bOn)
{
	if (bOn)
	{
		FailActiveQuest();
		RemoveThrusterResponse(Pawn);
	}
}
#endif // CL 22284 reference


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// shipping 0x14548d320[22284]
void AA2RedCoinTimedQuestManagerActor::RemoveThrusterResponse(const AVRPawn* Pawn)
{
	if (Pawn->bDoDebugMovement)
	{
		return;
	}

	if (ThrusterResponseType == EA2RedCoinTimedQuestManagerThrusterResponseType::FailOnThrusters)
	{
		if (IsValid(Pawn) && Pawn->vrController)
		{
			Pawn->vrController->OnThrustersStateChanged.RemoveDynamic(this, &AA2RedCoinTimedQuestManagerActor::OnThrustersStateChanged);
		}
	}
	else if (ThrusterResponseType == EA2RedCoinTimedQuestManagerThrusterResponseType::PreventThrusters)
	{
		if (IsValid(Pawn) && Pawn->vrController)
		{
			Pawn->BoostComponent->RemoveThrusterDisablingComponent(RootComponent);
		}
	}
}
// native thunk 0x1453350f0, impl 0x1454fd180
void AA2RedCoinTimedQuestManagerActor::OnButtonPressedLocally(AA2ProgressionButtonActor* Button, AVRPawn* VRPawn)
{
	if (FailActiveQuest())
	{
		// Pressing a button while a quest is running cancels it.
		RemoveThrusterResponse(VRPawn);
		return;
	}

	if (!VRPawn->bDoDebugMovement)
	{
		if (ThrusterResponseType == EA2RedCoinTimedQuestManagerThrusterResponseType::FailOnThrusters)
		{
			if (IsValid(VRPawn))
			{
				if (AVRPlayerController* Controller = VRPawn->vrController)
				{
					if (Controller->bThrustersOn)
					{
						return;
					}
					Controller->OnThrustersStateChanged.AddDynamic(this, &AA2RedCoinTimedQuestManagerActor::OnThrustersStateChanged);
				}
			}
		}
		else if (ThrusterResponseType == EA2RedCoinTimedQuestManagerThrusterResponseType::PreventThrusters)
		{
			if (IsValid(VRPawn) && VRPawn->vrController)
			{
				VRPawn->BoostComponent->AddThrusterDisablingComponent(RootComponent);
			}
		}
	}

	for (int32 GroupIndex = 0; GroupIndex < Groups.Num(); ++GroupIndex)
	{
		const TArray<FA2RedCoinTimedQuestManagerPair>& Pairs = Groups[GroupIndex].Pairs;
		for (int32 PairIndex = 0; PairIndex < Pairs.Num(); ++PairIndex)
		{
			if (Pairs[PairIndex].Button == Button)
			{
				AA2RedCoinTimedQuestActor* Quest = Groups[GroupIndex].Pairs[PairIndex].RedCoinTimedQuest;
				const bool bGroupAlreadyCompleted = (Quest->QuestProgressComponent->GetProgressOnLocalClient() & (1 << GroupIndex)) != 0;
				// IA2OwningConnectionInterface I-vtable +0x10
				Quest->OnClientOwningConnectionInteraction(VRPawn, bGroupAlreadyCompleted);
				ActiveGroupIndex = GroupIndex;
				ActivePairIndex = PairIndex;
				return;
			}
		}
	}
}
#endif // CL 22284 reference (stubbed)
