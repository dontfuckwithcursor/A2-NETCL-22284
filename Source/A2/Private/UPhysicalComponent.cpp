// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1446b5b50): cited-game function CHANGED since CL 22284 (0x14463bd40); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446b9ff0): cited-game function CHANGED since CL 22284 (0x14463fe20); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446bd9e0): cited-game function CHANGED since CL 22284 (0x144644120); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446bdc30): cited-game function CHANGED since CL 22284 (0x1446443b0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14477d6c0): cited-game function CHANGED since CL 22284 (0x1446cb640); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1446dc440); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14475ed70): cited-game function CHANGED since CL 22284 (0x1446dc890); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145371770): cited-game function CHANGED since CL 22284 (0x14531e4f0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145380280); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453828c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145383720); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145392900); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453e9970): owned function CHANGED since CL 22284 (0x145398290); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453a4110); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453a7ef0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453ac180); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454061f0): cited-game function CHANGED since CL 22284 (0x1453afa60); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453b0bb0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14540b020): cited-game function CHANGED since CL 22284 (0x1453b2b20); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14540b330): cited-game function CHANGED since CL 22284 (0x1453b2dc0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453b8d00); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145415b70): cited-game function CHANGED since CL 22284 (0x1453be1f0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145417ec0): cited-game function CHANGED since CL 22284 (0x1453c1580); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: bin0 helper #2 (2026-12-05): all 12 UFUNCTIONs written; no ctor body or virtual overrides in shipping (no virtuals file).
// NOTE: done fully: DisableCollisionLua/SetDefaultCollision/SetTriggerCollision ("NoCollision"/"BlockAll"/"OverlapAll" -> 0x145415b70),
// NOTE: HideLuaClientside, ShowLuaClientside, OnHit, OverlapBegin (except the net-event send), OverlapEnd.
// NOTE: The Luau property bag is the behavior's gameData (+0x288) / serverData (+0x2D0) through the ULuauBehavior helpers.
// NOTE: (3) GetLocalPosition: shared thunk 0x145371770 = ObjectPrefabComponent's ISelectableTransform (+0x230) slot 9 (impl 0x14475ed70), unnamed.
// NOTE: Identified: 0x1437e13f0 = USceneComponent::SetVisibility(bool, EVisibilityPropagation) (2 = Propagate), USceneComponent slot 162 = IsVisible,
// NOTE: APawn slot 251 = IsLocallyControlled, AVRPawn +0x1C22 = PlayerIndex.
#include "UPhysicalComponent.h"
#include "AModuleSlot.h"
#include "UPrefabComponent.h"
#include "ULoadedGameMode.h"
#include "NetVarStore.h"
#include "NetVarRef.h"
#include "NetworkedObjectPrefab.h"
#include "UNetEventsManager.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"
#include "ADiscEntity.h"
#include "AVRPawn.h"
#include "UNetEventsManager.h"
#include "ULoadedGameMode.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"

// native thunk 0x145388310, impl 0x1453f3ed0
void UPhysicalComponent::DisableCollisionLua()
{
	SetCollisionProfileProperty(FString("NoCollision"), false);
}

// native thunk 0x145371770 (shared with UEventComponent)
FVector UPhysicalComponent::GetLocalPosition()
{
	// 0x14475ed70 (ISelectableTransform slot 9 of the prefab): the actor's location in its gamemode slot's space
	if (ObjectPrefabComponent == nullptr || ObjectPrefabComponent->actor == nullptr)
	{
		return FVector::ZeroVector;
	}
	const FVector World = ObjectPrefabComponent->actor->GetActorLocation();
	AActor* Slot = ObjectPrefabComponent->Gamemode != nullptr ? ObjectPrefabComponent->Gamemode->AttachedSlot.Get() : nullptr;
	return Slot != nullptr && Slot->GetRootComponent() != nullptr ? Slot->GetRootComponent()->GetComponentTransform().InverseTransformPosition(World) : World;
}

// native thunk 0x145388490, impl 0x1453fcdf0
void UPhysicalComponent::HideLua()
{
	if (!LoadedGameMode->bUnknown_0x11D) // LoadedGameMode (+0x440) dereferenced unchecked in shipping
	{
		meshComponent->SetVisibility(false, true);
		return;
	}
	SetGameDataBool(FName("isVisible"), false); // +0x288, 0x1446b9ff0 + 0x1446bdc30
}

// native thunk 0x1453884b0, impl 0x1453fceb0
void UPhysicalComponent::HideLuaClientside()
{
	if (meshComponent && meshComponent->IsVisible())
	{
		meshComponent->SetVisibility(false, true);
	}
	bClientsideOverride = false;
}

// native thunk 0x145388c50, impl 0x1454061f0
void UPhysicalComponent::OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, const FVector& NormalImpulse, const FHitResult& Hit)
{
	if (ADiscEntity* Disc = Cast<ADiscEntity>(OtherActor))
	{
		OnHitByDisc.Broadcast(Disc);
	}
}

// native thunk 0x145389650, impl 0x14540b020
void UPhysicalComponent::OverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool FromSweep, const FHitResult& SweepResult)
{
	ADiscEntity* Disc = Cast<ADiscEntity>(OtherActor);
	if (!LuauComp)
	{
		return;
	}

	if (Disc)
	{
		OnOverlapByDisc.Broadcast(Disc);
		OnTwoWayOverlapByDisc.Broadcast(Disc);
		OnOverlapByDiscSimple.Broadcast();
	}

	if (AVRPawn* Pawn = Cast<AVRPawn>(OtherActor))
	{
		OnOverlapByPlayerSimple.Broadcast();

		AActor* Owner = GetOwner();
		if (Owner && Owner->GetLocalRole() == ROLE_Authority)
		{
			if (Pawn->IsLocallyControlled())
			{
				UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>();
				// 0x145380280[22284](RootRef) = GetPrefabNode(RootRef.Id)->GetData() (data +0x10 Idx); SendEvent<int32> 0x145383720[22284]
				// Clone safety (deviation): shipping has no check; its prefab refs are always bound. Unbound level-placed components skip the send.
				if (IsNetworkReady())
				{
					NetEventsManager->SendEvent(GetPrefabNode(RootRef.Id)->GetData()->Idx.ToString(EGuidFormats::DigitsWithHyphens) + FString("_PhysicalComponent_OnServer"), (int32)Pawn->PlayerIndex);
				}
			}
		}

		if (Pawn->IsLocallyControlled())
		{
			OnOverlapByPlayerClientside.Broadcast();
		}
		OnOverlapByPlayer.Broadcast(Pawn->PlayerIndex);
	}
}

// native thunk 0x145389a10, impl 0x14540b330
void UPhysicalComponent::OverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (ADiscEntity* Disc = Cast<ADiscEntity>(OtherActor))
	{
		OnTwoWayOverlapByDisc.Broadcast(Disc);
		OnOverlapEndByDiscSimple.Broadcast();
	}
}

// native thunk 0x14538a3f0, impl 0x145416190
void UPhysicalComponent::SetDefaultCollision()
{
	SetCollisionProfileProperty(FString("BlockAll"), false);
}

// native thunk 0x14538a7d0, impl 0x145417530
void UPhysicalComponent::SetTriggerCollision()
{
	SetCollisionProfileProperty(FString("OverlapAll"), false);
}

// native thunk 0x14538aa40, impl 0x145417ec0
void UPhysicalComponent::ShowLua()
{
	if (!LoadedGameMode->bUnknown_0x11D) // LoadedGameMode (+0x440) dereferenced unchecked in shipping
	{
		meshComponent->SetVisibility(true, true);
		return;
	}
	SetGameDataBool(FName("isVisible"), true); // +0x288, 0x1446b9ff0 + 0x1446bdc30
}

// native thunk 0x14538aa60, impl 0x145417f90
void UPhysicalComponent::ShowLuaClientside()
{
	bClientsideOverride = true;
	if (meshComponent && !meshComponent->IsVisible())
	{
		meshComponent->SetVisibility(true, true);
	}
}

// 0x145415b70
void UPhysicalComponent::SetCollisionProfileProperty(FString ProfileName, bool bAlsoSetDefault)
{
	if (GameDataRef.Holder != nullptr) // +0x2C0
	{
		SetGameDataString(FName("collisionProfile"), ProfileName); // +0x288, 0x1446b9ff0 + 0x1446bd9e0
	}
	if (bAlsoSetDefault && ServerDataRef.Holder != nullptr) // +0x2D0
	{
		const FName DefaultKey("default__collisionProfile");
		if (TOptional<FNetVarRef> Leaf = ServerDataRef.FindLeaf(DefaultKey, false))
		{
			NetVarSetString(Leaf.GetValue(), ProfileName);
		}
		else
		{
			// added as a new string property (0x1446b5b50), then set
			const FNetVarRef Added = FNetVarRef::AddChild(ServerDataRef, NetVarMakeStringNode(DefaultKey));
			NetVarSetString(Added, ProfileName);
		}
	}
}

// 0x1453b0bb0[22284]
void UPhysicalComponent::HandleOverlapOnServer(int32 PlayerIndex)
{
	OnOverlapByPlayerServer.Broadcast(PlayerIndex); // +0x4E0
}

// slot 196, 0x1453ac180[22284] (no Super call). Unless the client-side override is active, the mesh follows "isVisible"; a non-empty
// "collisionProfile" is applied to the collider. Both leaves are IsSet-checked here.
void UPhysicalComponent::LuauSlot196_OnGameDataChanged()
{
	auto LeafNode = [](const TOptional<FNetVarRef>& Ref) -> FNetworkedVariable*
	{
		const FNetVarId& Id = Ref.GetValue().Id;
		return (Id.Local.PoolSelect == 0 ? Id.StoreData->Records0 : Id.StoreData->Records1).GetData()[Id.Local.Index]->Node;
	};
	if (!bClientsideOverride) // +0x501
	{
		TOptional<FNetVarRef> VisibleRef = GameDataRef.FindLeaf(FName("isVisible"), false); // +0x288
		if (meshComponent != nullptr) // +0x4F8
		{
			if (VisibleRef.IsSet())
			{
				const bool bShouldBeVisible = static_cast<FNetworkedBool*>(LeafNode(VisibleRef))->Value;
				if (meshComponent->IsVisible() != bShouldBeVisible) // USceneComponent slot 162
				{
					meshComponent->SetVisibility(bShouldBeVisible); // 0x1437e13f0
				}
			}
		}
	}
	TOptional<FNetVarRef> ProfileRef = GameDataRef.FindLeaf(FName("collisionProfile"), false);
	if (collider != nullptr && ProfileRef.IsSet()) // +0x4F0
	{
		const FString& Profile = static_cast<FNetworkedString*>(LeafNode(ProfileRef))->Value;
		if (Profile.Len() > 0) // Num > 1
		{
			collider->SetCollisionProfileName(FName(*Profile), true); // vtable +0x738
		}
	}
}

// slot 200, 0x145392900[22284]: Super, then the server listener for "<prefab Idx>_PhysicalComponent_OnServer".
void UPhysicalComponent::LuauSlot200_BindGameData()
{
	Super::LuauSlot200_BindGameData(); // 0x14477d6c0
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>();
	NetEventsManager->AddServerListener<int32>(this, &UPhysicalComponent::HandleOverlapOnServer,
		GetPrefabNode(RootRef.Id)->GetData()->Idx.ToString(EGuidFormats::DigitsWithHyphens) + FString("_PhysicalComponent_OnServer")); // 0x1453828c0[22284]
}

// slot 201, 0x1453e9970: drop this object's net-event listeners, then Super.
void UPhysicalComponent::LuauSlot201_UnbindNetVars()
{
	GetWorld()->GetSubsystem<UNetEventsManager>()->RemoveObjectListeners(this); // 0x1446dc440[22284]
	Super::LuauSlot201_UnbindNetVars();
}

// slot 204, 0x1453a7ef0[22284]: Super, then "default__isVisible" = true and "default__collisionProfile" = "".
void UPhysicalComponent::LuauSlot204_BuildDefaults(FNetworkedObject* Defaults)
{
	Super::LuauSlot204_BuildDefaults(Defaults);
	FNetworkedBool* VisibleNode = new FNetworkedBool(FName("default__isVisible"), true); // Malloc 0x40, type 2
	NetVarTrackBoolAllocation(VisibleNode);
	int32 Index = Defaults->Children.Add(FNetVarNodePtr(VisibleNode));
	Defaults->ChildIndices.Add(VisibleNode->Name, Index);
	FNetworkedString* ProfileNode = new FNetworkedString(FName("default__collisionProfile"), FString()); // Malloc 0x50, type 4, +0x48 = 0x200
	NetVarTrackStringAllocation(ProfileNode); // 0x14472ccf0
	Index = Defaults->Children.Add(FNetVarNodePtr(ProfileNode));
	Defaults->ChildIndices.Add(ProfileNode->Name, Index);
}

// slot 118, 0x1453ed2a0: the base BeginPlay (0x144752a70), then the collider's hit / overlap events are bound to this component.
void UPhysicalComponent::BeginPlay()
{
	Super::BeginPlay();
	if (collider != nullptr) // +0x4F0
	{
		// sparse "OnComponentHit" add by name (OnHit takes the impulse as const FVector&, so AddDynamic's signature check is bypassed)
		FScriptDelegate HitDelegate;
		HitDelegate.BindUFunction(this, FName(TEXT("OnHit")));
		collider->OnComponentHit.Add(HitDelegate);
		collider->OnComponentBeginOverlap.AddDynamic(this, &UPhysicalComponent::OverlapBegin);  // 0x1453e7240
		collider->OnComponentEndOverlap.AddDynamic(this, &UPhysicalComponent::OverlapEnd);      // 0x1453e72e0
	}
}

// ctor 0x1453e3ca0 (shipping; ULuauBehavior() 0x144748860 first)
UPhysicalComponent::UPhysicalComponent()
{
	PrimaryComponentTick.bCanEverTick = false; // byte +0x42 &= ~2
	ComponentName = FString("physical"); // +0x360
}
