#include "UA2MassMinimapProcessor.h"
#include "MassExecutionContext.h"
#include "MassEntityManager.h"
#include "UA2MassLocalPlayerProcessor.h"
#include "UA2MinimapSubsystem.h"
#include "UA2FriendsSubsystem.h"
#include "UA2GameInstance.h"
#include "UA2PlayerEntity.h"
#include "AVRPawn.h"
#include "MassEntityView.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"

// 0x14542f680
UA2MassMinimapProcessor::UA2MassMinimapProcessor()
	: EntityQuery(*this)
{
	ExecutionOrder.ExecuteInGroup = GetClass()->GetFName();
	ExecutionOrder.ExecuteAfter.Add(UA2MassLocalPlayerProcessor::StaticClass()->GetFName());
	bRequiresGameThreadExecution = true;
	bAutoRegisterWithProcessingPhases = false;
}

// slot 95, 0x14543b760
void UA2MassMinimapProcessor::ConfigureQueries()
{
	EntityQuery.AddRequirement<FA2PlayerTransformsFragment>(EMassFragmentAccess::ReadOnly); // 0x1454247c0
	EntityQuery.AddRequirement<FA2PlayerCosmeticsFragment>(EMassFragmentAccess::ReadOnly);  // 0x145424600
	EntityQuery.AddRequirement<FA2PlayerStateFragment>(EMassFragmentAccess::ReadOnly);      // inlined, RequiredAllFragments 0x145425990
}

// slot 96, 0x14543e4e0
void UA2MassMinimapProcessor::Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context)
{
	UWorld* World = GetWorld();
	UA2MinimapSubsystem* Minimap = World != nullptr ? World->GetSubsystem<UA2MinimapSubsystem>() : nullptr; // 0x145425750
	if (Minimap == nullptr || Minimap->ActiveMinimaps <= 0) // +0x40
	{
		return;
	}
	Minimap->Entries.Empty(); // +0x30
	// chunk lambda 0x145439250 -> 0x145430d30 (fragment views) -> body 0x145431ea0
	EntityQuery.ForEachEntityChunk(EntityManager, Context, [this, Minimap](FMassExecutionContext& ChunkContext)
	{
		const TConstArrayView<FA2PlayerTransformsFragment> Transforms = ChunkContext.GetFragmentView<FA2PlayerTransformsFragment>();
		const TConstArrayView<FA2PlayerCosmeticsFragment> Cosmetics = ChunkContext.GetFragmentView<FA2PlayerCosmeticsFragment>();
		const TConstArrayView<FA2PlayerStateFragment> States = ChunkContext.GetFragmentView<FA2PlayerStateFragment>();
		for (int32 Index = 0; Index < Transforms.Num(); ++Index)
		{
			const FString PlayerName = States[Index].PlayerName; // +0x8
			bool bParty = false;
			bool bFriend = false;
			APlayerController* PC = GetWorld()->GetFirstPlayerController(); // 0x143f71200, 0x144027dc0
			APawn* Pawn = (PC != nullptr && PC->IsLocalController()) ? PC->GetPawn() : nullptr; // vslot 245, +0x2E0
			if (Pawn != nullptr)
			{
				if (const AVRPawn* VRPawn = Cast<AVRPawn>(Pawn))
				{
					// 0x1455b22e0: the local pawn's entity cosmetics fragment PartyId, -1 without one
					int32 LocalPartyId = -1;
					if (VRPawn->entity != nullptr) // +0x1A30
					{
						FMassEntityView View;
						const FA2PlayerCosmeticsFragment* Local = VRPawn->entity->TryGetEntityView(View) ? View.GetFragmentDataPtr<FA2PlayerCosmeticsFragment>() : nullptr;
						LocalPartyId = Local != nullptr ? Local->PartyId : -1;
					}
					bParty = LocalPartyId != -1 && LocalPartyId == Cosmetics[Index].PartyId; // +0xC
				}
				UA2GameInstance* GameInstance = Cast<UA2GameInstance>(Pawn->GetGameInstance()); // 0x1434f8f10
				if (IsValid(GameInstance))
				{
					UA2FriendsSubsystem* Friends = GameInstance->GetSubsystem<UA2FriendsSubsystem>(); // +0x100, 0x143f709c0
					if (IsValid(Friends))
					{
						bFriend = Friends->Friends.ContainsByPredicate([&PlayerName](const FA2Friend& Friend) // 0x1453c8020
						{
							return Friend.ID == PlayerName;
						});
					}
				}
			}
			FA2MinimapEntry& Entry = Minimap->Entries.AddDefaulted_GetRef();
			Entry.PlayerName = PlayerName;
			Entry.Transform = Transforms[Index].CurrentHeadTransWorld; // +0x1B0
			Entry.RoleColor = Cosmetics[Index].RoleColor;              // +0xEC
			Entry.bParty = bParty;                                     // +0x74
			Entry.bFriend = bFriend;                                   // +0x75
			Entry.bLocalPlayer = States[Index].bIsLocalPlayer;         // +0x18 -> +0x76
		}
	});
}

