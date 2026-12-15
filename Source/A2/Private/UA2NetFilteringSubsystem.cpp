// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446401d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453703d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14540a3c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145422660); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144782100): cited-game function CHANGED since CL 22284 (0x1454488c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145449020); re-reconstruct from the 31419 binary
// NOTE: Real vtable 0x148550058 (decomp\virtuals entry is a sibling's). Overrides: Initialize 0x1454c4270, Deinitialize 0x1454b8cb0.
// NOTE: Handlers: 0x1454cade0 (arena slot events), 0x1454ca790 / 0x1454ca7d0 (NetVars system created / ready), config lambda 0x145422660[22284]
// NOTE:   (functor vtable 0x148568028[22284]), RefreshFilters 0x1454dc580 (0x145449020[22284]).
#include "UA2NetFilteringSubsystem.h"
#include "UNetVarsManager.h"
#include "UNetVarSystem.h"
#include "A2NetVarUtils.h"
#include "A2ConfigSchema.h"
#include "UA2Config.h" // CL 31419: non-reflected shim over the UAAConfig accessors (deviation D-31419-CONFIG)
#include "AVRPawn.h"
#include "AVRPlayerController.h"
#include "AModuleSlot.h"
#include "UA2PlayerTeamComponent.h"
#include "Engine/GameInstance.h"
#include "Engine/NetConnection.h"
#include "Kismet/GameplayStatics.h"
#include "Subsystems/SubsystemCollection.h"
#if UE_WITH_IRIS
#include "Net/Iris/ReplicationSystem/ReplicationSystemUtil.h"
#include "Net/Iris/ReplicationSystem/ActorReplicationBridge.h"
#include "Iris/ReplicationSystem/ReplicationSystem.h"
#include "Iris/ReplicationSystem/Filtering/NetObjectFilter.h"
#endif

// The manager lookup 0x144794cd0 (global override 0x149d23ab0 first, else the game instance's subsystem).
static UNetVarsManager* A2NetFilteringGetNetVarsManager(const UGameInstanceSubsystem* Subsystem)
{
	return Subsystem->GetGameInstance()->GetSubsystem<UNetVarsManager>();
}

// slot 88, 0x1454c4270
void UA2NetFilteringSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency(UNetVarsManager::StaticClass());
	AVRPawn::OnAnyPlayerEnteredArena.AddUObject(this, &UA2NetFilteringSubsystem::HandleArenaSlotChanged); // 0x1438ee830 on 0x1496fa770
	AVRPawn::OnAnyPlayerLeftArena.AddUObject(this, &UA2NetFilteringSubsystem::HandleArenaSlotChanged);    // 0x1496fa788
	UNetVarsManager* Manager = A2NetFilteringGetNetVarsManager(this);
	if (Manager->netVarSystem) // +0x58
	{
		Manager->netVarSystem->Unknown48.AddUObject(this, &UA2NetFilteringSubsystem::HandleNetVarSystemReady); // system +0x48, 0x143ef03d0[22284]
	}
	else
	{
		Manager->OnNetVarSystemCreated.AddUObject(this, &UA2NetFilteringSubsystem::HandleNetVarSystemCreated); // manager +0x38
	}
}

// slot 89, 0x1454b8cb0
void UA2NetFilteringSubsystem::Deinitialize()
{
	// 0x144782100: the NetVars registry forgets every subscription this subsystem holds (UnregisterAll 0x1446f7fe0 on system +0x80).
	if (UWorld* World = GetWorld())
	{
		if (UNetVarsManager* Manager = UNetVarsManager::Get(World))
		{
			if (Manager->netVarSystem)
			{
				Manager->netVarSystem->SubscriptionRegistry->UnregisterAll(this);
			}
		}
	}
	AVRPawn::OnAnyPlayerEnteredArena.RemoveAll(this); // 0x141101160
	AVRPawn::OnAnyPlayerLeftArena.RemoveAll(this);
}

// 0x1454cade0
void UA2NetFilteringSubsystem::HandleArenaSlotChanged(AVRPawn* Pawn, const FString& SlotID)
{
	if (bNetFilteringEnabled)
	{
		RefreshFilters(); // tail jump 0x1454dc580
	}
}

// 0x1454ca790
void UA2NetFilteringSubsystem::HandleNetVarSystemCreated()
{
	A2NetFilteringGetNetVarsManager(this)->netVarSystem->Unknown48.AddUObject(this, &UA2NetFilteringSubsystem::HandleNetVarSystemReady);
}

// 0x1454ca7d0
void UA2NetFilteringSubsystem::HandleNetVarSystemReady()
{
	UNetVarSystem* System = A2NetFilteringGetNetVarsManager(this)->netVarSystem;
	TOptional<FNetVarRef> Config = System->GetRootRef().FindChild(FName(TEXT("config")), false); // 0x1446b9ff0; result unused
	bNetFilteringEnabled = *UA2Config::GetConfigValuePtr(this, A2ConfigKeys::enableNetFiltering) != 0; // 0x14543f970, key 0x149d718f0
	// 0x14549c3a0: config.networkingSettings.enableNetFiltering (FNames 0x149d70ad8 / 0x149d710d8 / 0x149d710e0), bool value subscription;
	// CL 31419 passes a debug name "OnNetFilteringToggled" that A2SubscribeConfigValue does not take. The returned handle is dropped.
	A2SubscribeConfigValue<FNetworkedBool, bool>(this, FName(TEXT("networkingSettings")), FName(TEXT("enableNetFiltering")), GNetVarTypeId_Bool,
		[this](const bool& bValue)
		{
			bNetFilteringEnabled = bValue; // +0x30
			RefreshFilters();             // 0x145449020[22284]
		});
}

// CL 31419 0x1454dc580 (0x145449020[22284]). Each player's pawn is hidden from the connections of players whose game-mode slot (now on
// the team component, pawn +0x1A28 -> +0x138) has a different SlotID. One bit array is reused for every player (Init(false, 256)).
void UA2NetFilteringSubsystem::RefreshFilters()
{
	TArray<AActor*> Controllers;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AVRPlayerController::StaticClass(), Controllers); // vtable +0x188, 0x143909fa0
	TBitArray<> Connections;
	for (int32 Index = 0; Index < Controllers.Num(); ++Index)
	{
		APlayerController* Controller = Cast<AVRPlayerController>(Controllers[Index]);
		if (!Controller || !Controller->GetNetConnection()) // vtable +0x540
		{
			continue;
		}
		AVRPawn* Pawn = Cast<AVRPawn>(Controller->GetPawn()); // +0x2E0
		if (!Pawn)
		{
			continue;
		}
		const uint32 ConnectionId = Controller->GetNetConnection()->GetConnectionId(); // +0x1D54
		Connections.Init(false, 256);
#if UE_WITH_IRIS
		UReplicationSystem* ReplicationSystem = UE::Net::FReplicationSystemUtil::GetReplicationSystem(Controller); // 0x143b77b10
		UActorReplicationBridge* Bridge = UE::Net::FReplicationSystemUtil::GetActorReplicationBridge(Controller); // 0x143b76710
		if (!Bridge)
		{
			continue;
		}
		Bridge->GetReplicatedRefHandle(Controller); // 0x141e79e60 on the controller, result unused
#endif
		for (int32 Other = 0; Other < Controllers.Num(); ++Other)
		{
			if (Other == Index)
			{
				continue;
			}
			APlayerController* OtherController = Cast<AVRPlayerController>(Controllers[Other]);
			if (!OtherController || !OtherController->GetNetConnection())
			{
				continue;
			}
			const uint32 OtherConnectionId = OtherController->GetNetConnection()->GetConnectionId();
			if (OtherConnectionId == ConnectionId)
			{
				continue;
			}
			AVRPawn* OtherPawn = Cast<AVRPawn>(OtherController->GetPawn());
			if (!OtherPawn)
			{
				continue;
			}
			const AModuleSlot* Slot = Pawn->TeamComponent->GameModeSlot; // unchecked team component, as shipping
			const AModuleSlot* OtherSlot = OtherPawn->TeamComponent->GameModeSlot;
			if (!Slot || !OtherSlot)
			{
				continue;
			}
			if (!Slot->SlotID.Equals(OtherSlot->SlotID, ESearchCase::IgnoreCase)) // +0x3A0, 0x141004a60
			{
				// Shipping inserts a set bit at the other connection's id (TBitArray::Insert, the array grows by one), as written here.
				Connections.Insert(true, (int32)OtherConnectionId);
			}
		}
#if UE_WITH_IRIS
		const UE::Net::FNetRefHandle PawnHandle = Bridge->GetReplicatedRefHandle(Pawn); // 0x141e79e60
		if (bNetFilteringEnabled) // +0x30
		{
			ReplicationSystem->SetConnectionFilter(PawnHandle, Connections, UE::Net::ENetFilterStatus::Disallow); // 0x141ea5810
		}
		else
		{
			ReplicationSystem->SetConnectionFilter(PawnHandle, TBitArray<>(), UE::Net::ENetFilterStatus::Disallow);
		}
#endif
	}
}


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// 0x145449020[22284]
void UA2NetFilteringSubsystem::RefreshFilters()
{
	TArray<AActor*> Controllers;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AVRPlayerController::StaticClass(), Controllers); // 0x143909fa0
	for (int32 Index = 0; Index < Controllers.Num(); ++Index)
	{
		APlayerController* Controller = Cast<AVRPlayerController>(Controllers[Index]);
		if (!Controller || !Controller->GetNetConnection()) // vtable +0x540
		{
			continue;
		}
		AVRPawn* Pawn = Cast<AVRPawn>(Controller->GetPawn()); // +0x2D8
		if (!Pawn)
		{
			continue;
		}
		const uint32 ConnectionId = Controller->GetNetConnection()->GetConnectionId(); // +0x1D54
		TBitArray<> Connections(false, 256);
#if UE_WITH_IRIS
		UReplicationSystem* ReplicationSystem = UE::Net::FReplicationSystemUtil::GetReplicationSystem(Controller); // 0x143b77b10
		UActorReplicationBridge* Bridge = UE::Net::FReplicationSystemUtil::GetActorReplicationBridge(Controller); // 0x143b86880[22284]
		if (!Bridge)
		{
			continue;
		}
		Bridge->GetReplicatedRefHandle(Controller); // 0x143e7dfc0[22284] on the controller, result unused
#endif
		for (int32 Other = 0; Other < Controllers.Num(); ++Other)
		{
			if (Other == Index)
			{
				continue;
			}
			APlayerController* OtherController = Cast<AVRPlayerController>(Controllers[Other]);
			if (!OtherController || !OtherController->GetNetConnection())
			{
				continue;
			}
			const uint32 OtherConnectionId = OtherController->GetNetConnection()->GetConnectionId();
			if (OtherConnectionId == ConnectionId)
			{
				continue;
			}
			AVRPawn* OtherPawn = Cast<AVRPawn>(OtherController->GetPawn());
			if (!OtherPawn || !Pawn->GameModeSlot || !OtherPawn->GameModeSlot) // +0x1D18
			{
				continue;
			}
			if (!Pawn->GameModeSlot->SlotID.Equals(OtherPawn->GameModeSlot->SlotID, ESearchCase::IgnoreCase)) // +0x390
			{
				// Shipping inserts a set bit at the other connection's id (TBitArray::Insert, the array grows by one), as written here.
				Connections.Insert(true, (int32)OtherConnectionId);
			}
		}
#if UE_WITH_IRIS
		const UE::Net::FNetRefHandle PawnHandle = Bridge->GetReplicatedRefHandle(Pawn); // 0x143e7dfc0[22284]
		if (bNetFilteringEnabled) // +0x30
		{
			ReplicationSystem->SetConnectionFilter(PawnHandle, Connections, UE::Net::ENetFilterStatus::Disallow); // 0x143ead2a0[22284]
		}
		else
		{
			ReplicationSystem->SetConnectionFilter(PawnHandle, TBitArray<>(), UE::Net::ENetFilterStatus::Disallow);
		}
#endif
	}
}
#endif // CL 22284 reference (stubbed)
