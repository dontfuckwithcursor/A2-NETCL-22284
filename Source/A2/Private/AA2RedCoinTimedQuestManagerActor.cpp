// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// NOTE: CL 31419 (re-derived): ctor 0x1454e4780, BeginPlay 0x1454ecf90 (sets quest->Button at +0x320), OnButtonPressedLocally 0x1454fd180,
// NOTE:   OnCheated (impl 0x1454fd4b0 = jmp FailActiveQuest), OnRedCoinTimedQuestEndedLocally 0x1454ff960, FailActiveQuest 0x1454f5480.
// NOTE: CL 31419 dropped the thruster response (ThrusterResponseType, OnThrustersStateChanged, RemoveThrusterResponse): a started quest
// NOTE:   arms the pawn's UA2PreventQuestCheatingComponent (+0x1950) with PreventQuestCheatingParams and listens to its OnCheated.
// NOTE: FailActiveQuest calls AA2TimedQuestActor vtable +0x728 = FailQuestFromUniqueClient. The quest's IA2OwningConnectionInterface
// NOTE:   I-vtable +0x10 is called with the group's progress bit.
#include "AA2RedCoinTimedQuestManagerActor.h"
#include "AA2RedCoinTimedQuestActor.h"
#include "AA2ProgressionButtonActor.h"
#include "AVRPawn.h"
#include "UA2PreventQuestCheatingComponent.h"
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
		// vtable +0x728
		Groups[ActiveGroupIndex].Pairs[ActivePairIndex].RedCoinTimedQuest->FailQuestFromUniqueClient();
		ActiveGroupIndex = -1;
		ActivePairIndex = -1;
		return true;
	}
	return false;
}
// native thunk 0x1453350f0, impl 0x1454fd180
void AA2RedCoinTimedQuestManagerActor::OnButtonPressedLocally(AA2ProgressionButtonActor* Button, AVRPawn* VRPawn)
{
	if (FailActiveQuest()) // 0x1454f5480
	{
		// Pressing a button while a quest is running cancels it.
		// CL 31419: the anti-cheat component replaced the 22284 thruster response (inlined here and in OnRedCoinTimedQuestEndedLocally).
		VRPawn->PreventQuestCheatingComponent->StopPreventCheating(RootComponent); // pawn +0x1950
		VRPawn->PreventQuestCheatingComponent->OnCheated.RemoveDynamic(this, &AA2RedCoinTimedQuestManagerActor::OnCheated); // +0xA8
		return;
	}

	VRPawn->PreventQuestCheatingComponent->StartPreventCheating(RootComponent, PreventQuestCheatingParams); // +0x2BC
	VRPawn->PreventQuestCheatingComponent->OnCheated.AddDynamic(this, &AA2RedCoinTimedQuestManagerActor::OnCheated);

	for (int32 GroupIndex = 0; GroupIndex < Groups.Num(); ++GroupIndex)
	{
		const TArray<FA2RedCoinTimedQuestManagerPair>& Pairs = Groups[GroupIndex].Pairs;
		for (int32 PairIndex = 0; PairIndex < Pairs.Num(); ++PairIndex)
		{
			if (Pairs[PairIndex].Button == Button)
			{
				AA2RedCoinTimedQuestActor* Quest = Groups[GroupIndex].Pairs[PairIndex].RedCoinTimedQuest;
				const bool bGroupAlreadyCompleted = (Quest->QuestProgressComponent->GetProgressOnLocalClient() & (1 << GroupIndex)) != 0; // quest +0x2D8
				// IA2OwningConnectionInterface I-vtable +0x10 (interface at quest +0x2A0)
				Quest->OnClientOwningConnectionInteraction(VRPawn, bGroupAlreadyCompleted);
				ActiveGroupIndex = GroupIndex;
				ActivePairIndex = PairIndex;
				return;
			}
		}
	}
}

// native thunk 0x1453351c0, impl 0x1454fd4b0 (a jump to FailActiveQuest)
void AA2RedCoinTimedQuestManagerActor::OnCheated()
{
	FailActiveQuest();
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
	Pawn->PreventQuestCheatingComponent->StopPreventCheating(RootComponent); // pawn +0x1950
	Pawn->PreventQuestCheatingComponent->OnCheated.RemoveDynamic(this, &AA2RedCoinTimedQuestManagerActor::OnCheated); // +0xA8
}
