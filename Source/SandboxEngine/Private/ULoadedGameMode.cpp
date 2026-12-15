// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1446cca10): cited-game function CHANGED since CL 22284 (0x144651ef0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446e24b0): cited-game function CHANGED since CL 22284 (0x1446666e0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446ebe30): cited-game function CHANGED since CL 22284 (0x1446720f0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14473c360): owned function CHANGED since CL 22284 (0x1446a9880); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1446aa0d0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144786310): owned function CHANGED since CL 22284 (0x1446acb90); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144786380): owned function CHANGED since CL 22284 (0x1446acbb0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447864c0): owned function CHANGED since CL 22284 (0x1446ad350); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14473aa40): cited-game function CHANGED since CL 22284 (0x1446b1ee0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1446cb180); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446cb2c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446de820); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446e32a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446e6a00); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446e89b0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446ec3b0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446ee2e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446eea54); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446ef420); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446efa50); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446efce0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446eff30); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446f01f0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446f0660); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446f1500); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144777950): cited-game function CHANGED since CL 22284 (0x1446f5980); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446ff2f0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1447190a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1447193d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14472a980); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145417ec0): cited-game function CHANGED since CL 22284 (0x1453c1580); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: done: EnterImportanceVolume, ExitImportanceVolume, GetSlotID (all inlined into their exec thunks).
// NOTE: runtime: Init 0x1446e6a00[22284], AttachToSlot 0x1446ee2e0[22284], the objects child handlers 0x1446ef420[22284] / 0x1446efa50[22284], PushNetVars (CommitRef 0x1446ebe30).
// NOTE: finding: importance volume toggles a per-prefab flag in USandboxEngine::LODSystem's native LOD table (entry +0x19).
// NOTE: finding: the NetVarsManager lookup has a global override (byte_149C08590 / qword_149C08598) used before GetSubsystem.
#include "ULoadedGameMode.h"
#include "AModuleSlot.h"
#include "USandboxEngine.h"
#include "UPrefabLODSystem.h"
#include "UPrefabComponent.h"
#include "ULuauBehavior.h"
#include "UNetVarsManager.h"
#include "Engine/World.h"
#include "Engine/GameInstance.h"
#include "NetworkedObjectPrefab.h"
#include "NetVarStore.h"
#include "NetVarSubscriptionRegistry.h"
#include "UNetVarSystem.h"
#include "UModuleState.h"
#include "UModuleStateLuaAPI.h"
#include "GameFramework/Actor.h"
#include "ATicketManager.h"
#include "NetVarMapView.h"
#include "Net/Core/PushModel/PushModel.h"

// native thunk 0x144786310
void ULoadedGameMode::EnterImportanceVolume()
{
	UPrefabLODSystem* LODSystem = ObjectPrefabManagerSystem->LODSystem;
	for (UPrefabComponent* Prefab : loadedPrefabs)
	{
		if (Prefab->LODIndex != INDEX_NONE)
		{
			LODSystem->LODEntries[Prefab->LODIndex].bInImportanceVolume = true;
		}
	}
}

// native thunk 0x144786380
void ULoadedGameMode::ExitImportanceVolume()
{
	UPrefabLODSystem* LODSystem = ObjectPrefabManagerSystem->LODSystem;
	for (UPrefabComponent* Prefab : loadedPrefabs)
	{
		if (Prefab->LODIndex != INDEX_NONE)
		{
			LODSystem->LODEntries[Prefab->LODIndex].bInImportanceVolume = false;
		}
	}
}

// native thunk 0x1447863f0
FString ULoadedGameMode::GetSlotID()
{
	return AttachedSlot->SlotID;
}

// native thunk 0x1447864c0
void ULoadedGameMode::PushNetVars()
{
	// Binary: GetWorld() (vtable +0x188), then a global override instance if set (byte_149C08590 / qword_149C08598),
	// otherwise World->OwningGameInstance->GetSubsystem<UNetVarsManager>().
	UNetVarsManager* NetVarsManager = GetWorld()->GetGameInstance()->GetSubsystem<UNetVarsManager>();
	UNetVarSystem* NetVarSystem = NetVarsManager->netVarSystem;
	if (NetVarSystem != nullptr && RootRef.Holder != nullptr)
	{
		NetVarSystem->CommitRef(RootRef); // 0x1446ebe30 with the gamemode entry (+0x218)
	}
}

// ---- runtime ----
namespace
{
	FNetworkedVariable* LoadedGameModeNodeOf(const FNetVarRef& Ref)
	{
		if (Ref.Id.Store == nullptr)
		{
			return nullptr;
		}
		FNetVarRecord* Record = (Ref.Id.Local.PoolSelect != 0 ? Ref.Id.StoreData->Records1 : Ref.Id.StoreData->Records0).GetData()[Ref.Id.Local.Index];
		return Record != nullptr ? Record->Node : nullptr;
	}

	FString ChildString(const FNetVarRef& Parent, const TCHAR* Key)
	{
		TOptional<FNetVarRef> Child = Parent.FindLeaf(FName(Key));
		FNetworkedVariable* Node = Child.IsSet() ? LoadedGameModeNodeOf(Child.GetValue()) : nullptr;
		return Node != nullptr && Node->Type == GNetVarTypeId_String ? static_cast<FNetworkedString*>(Node)->Value : FString();
	}

	bool ChildBool(const FNetVarRef& Parent, const TCHAR* Key)
	{
		TOptional<FNetVarRef> Child = Parent.FindLeaf(FName(Key));
		FNetworkedVariable* Node = Child.IsSet() ? LoadedGameModeNodeOf(Child.GetValue()) : nullptr;
		return Node != nullptr && Node->Type == GNetVarTypeId_Bool && static_cast<FNetworkedBool*>(Node)->Value;
	}

	void AssignRef(FNetVarRef& Target, const FNetVarRef& Source)
	{
		Target = FNetVarRef(Source);
	}
}

// 0x1446e6a00[22284]
void ULoadedGameMode::Init(const FNetVarRef& Entry)
{
	AssignRef(RootRef, Entry);
	bRunning = ChildBool(RootRef, TEXT("running")); // +0x70
	if (TOptional<FNetVarRef> Settings = RootRef.FindChild(FName(TEXT("settings"))))
	{
		AssignRef(SettingsRef, Settings.GetValue());
	}
	GamemodeId = FCString::Atoi(*ChildString(SettingsRef, TEXT("id"))); // +0x118
	GamemodeName = ChildString(SettingsRef, TEXT("name"));             // +0x78
	if (TOptional<FNetVarRef> Scripts = RootRef.FindChild(FName(TEXT("scripts"))))
	{
		AssignRef(ScriptsRef, Scripts.GetValue());
	}
}

// 0x1446ee2e0[22284]
void ULoadedGameMode::AttachToSlot(USandboxEngine* Engine, AModuleSlot* Slot)
{
	ObjectPrefabManagerSystem = Engine; // +0x120
	parentActor = Slot;                 // +0x128
	AttachedSlot = Slot;                // +0x320
	World = GetWorld() != nullptr ? GetWorld() : (Slot != nullptr ? Slot->GetWorld() : nullptr);
	if (Slot == nullptr || RootRef.Holder == nullptr)
	{
		return;
	}
	Slot->LoadingState = 6; // slot +0x298

	FNetVarSubscriptionManager* Subscriptions = RootRef.Holder->SubscriptionManager;
	if (SettingsRef.Holder != nullptr)
	{
		Subscriptions->Subscribe(SettingsRef, this, &ULoadedGameMode::OnSettingsChanged); // 0x1447190a0[22284] + immediate call
	}
	OnSettingsChanged();
	if (TOptional<FNetVarRef> Project = RootRef.FindChild(FName(TEXT("project"))))
	{
		Subscriptions->Subscribe(Project.GetValue(), this, &ULoadedGameMode::OnProjectChanged);
	}
	OnProjectChanged();
	if (TOptional<FNetVarRef> Running = RootRef.FindLeaf(FName(TEXT("running"))))
	{
		Subscriptions->Subscribe(Running.GetValue(), this, &ULoadedGameMode::OnRunningChanged); // 0x1447193d0[22284]
	}

	SlotIDString = Slot->SlotID; // +0x88
	ModuleState = Slot->ModuleState; // +0x28C (weak)
	ModuleStateLuaAPI = NewObject<UModuleStateLuaAPI>(this); // +0x298, API +0x28 = this
	ModuleStateLuaAPI->TargetGamemode = this;
	if (UModuleState* State = ModuleState.Get())
	{
		State->SlotID = FName(*SlotIDString); // module state +0x208
		State->Slot = Slot;                   // module state +0x210
		if (TOptional<FNetVarRef> ModuleStateRef = RootRef.FindChild(FName(TEXT("moduleState"))))
		{
			State->InitNetVars(FNetVarRef(ModuleStateRef.GetValue())); // 0x1446e89b0[22284]
		}
		State->LuaAPI = ModuleStateLuaAPI; // module state +0x90
	}

	if (ScriptsRef.Holder != nullptr)
	{
		Subscriptions->Subscribe(ScriptsRef, this, &ULoadedGameMode::OnScriptsChanged);
	}
	OnScriptsChanged();

	IsLoaded = true; // +0x11C: prefabs spawned from now on are activated right away
	// "objects": every ObjectPrefab child is a prefab of this gamemode (added 0x1446ef420[22284] / removed 0x1446efa50[22284]; existing children spawned now)
	if (TOptional<FNetVarRef> Objects = RootRef.FindChild(FName(TEXT("objects"))))
	{
		AssignRef(ObjectsRef, Objects.GetValue());
		TWeakObjectPtr<ULoadedGameMode> WeakThis(this);
		Subscriptions->SubscribeChildren(ObjectsRef, this,
			[WeakThis](const FNetVarRef& Child) { if (ULoadedGameMode* Self = WeakThis.Get()) { Self->OnObjectAdded(Child); } },
			[WeakThis](const FNetVarRef& Child) { if (ULoadedGameMode* Self = WeakThis.Get()) { Self->OnObjectRemoved(Child); } },
			GNetVarTypeId_ObjectPrefab, false);
	}
	// every existing object is spawned: slot 201 on each behavior, then the server-data bind (state 1 -> 2)
	const TArray<TObjectPtr<UPrefabComponent>> Spawned = loadedPrefabs;
	for (UPrefabComponent* Prefab : Spawned)
	{
		if (Prefab != nullptr)
		{
			Prefab->Gamemode = this; // +0x440
			Prefab->ForEachBehavior([](ULuauBehavior* Behavior) { Behavior->LuauSlot202_OnGamemodeObjectsBound(); });
		}
	}
	for (UPrefabComponent* Prefab : Spawned)
	{
		if (Prefab != nullptr)
		{
			Prefab->ActivatePrefab();
		}
	}
	// the "running" subscription fires with the current value: a running gamemode starts its prefabs now (0x1446cb2c0[22284])
	bUnknown_0x11D = false;
	OnRunningChanged();
	bAttachedToSlot = true; // +0x328 (0x1446eea54[22284])
	UE_LOG(LogTemp, Log, TEXT("Gamemode %s attached to slot %s: %d prefabs"), *GamemodeName, *SlotIDString, loadedPrefabs.Num());
	Slot->LoadingState = 7;
}

// 0x1446f0660[22284]
void ULoadedGameMode::OnSettingsChanged()
{
	GamemodeId = FCString::Atoi(*ChildString(SettingsRef, TEXT("id")));
	GamemodeName = ChildString(SettingsRef, TEXT("name"));
}

// 0x1446efce0[22284]
void ULoadedGameMode::OnProjectChanged()
{
	if (TOptional<FNetVarRef> Project = RootRef.FindChild(FName(TEXT("project"))))
	{
		ProjectID = ChildString(Project.GetValue(), TEXT("projectID")); // +0x98 (Guid parse 0x14314b9a0[22284] into +0x98)
	}
}

// 0x14477df70. Name INFERRED.
void ULoadedGameMode::SpawnTicketManager(const TMap<FName, float>& MaxTeamSizesConfig)
{
	if (SpawnedTicketManager != nullptr) // +0x70
	{
		return;
	}
	// shipping also builds an FActorSpawnParameters (Owner = slot, AlwaysSpawn) that is never used
	UWorld* CurrentWorld = GetWorld(); // vtable +0x188
	USceneComponent* SlotRoot = AttachedSlot->GetRootComponent(); // +0x390 -> +0x1B0
	ATicketManager* Manager = CurrentWorld->SpawnActorDeferred<ATicketManager>(ATicketManager::StaticClass(),
		SlotRoot != nullptr ? SlotRoot->GetComponentTransform() : FTransform::Identity, AttachedSlot, nullptr,
		ESpawnActorCollisionHandlingMethod::AlwaysSpawn); // 0x143aaa9a0, deferred
	if (Manager == nullptr)
	{
		return;
	}
	Manager->AttachToActor(AttachedSlot, FAttachmentTransformRules::KeepWorldTransform); // 0x1434e8360, rules 0x149653b00
	SpawnedTicketManager = Manager;
	SpawnedTicketManager->ModuleSlot = AttachedSlot; // +0x340
	MARK_PROPERTY_DIRTY_FROM_NAME(ATicketManager, ModuleSlot, SpawnedTicketManager); // 0x141e31d10, rep index 14
	SlotRoot = AttachedSlot->GetRootComponent();
	Manager->FinishSpawning(SlotRoot != nullptr ? SlotRoot->GetComponentTransform() : FTransform::Identity); // 0x1434f2b00

	TArray<float> Values;
	MaxTeamSizesConfig.GenerateValueArray(Values); // 0x14473a450
	TArray<int32> Sizes;
	for (float Value : Values)
	{
		Sizes.Add((int32)Value);
	}
	AttachedSlot->ModuleState->OnTicketManagerSpawned.Broadcast(SpawnedTicketManager); // slot +0x318, State +0x7C0 (inline broadcast)
	SpawnedTicketManager->MaxTeamSizes.Empty(); // +0x3D8
	SpawnedTicketManager->InitializeTeamSizes(Sizes); // 0x1447c76e0
	GetWorld(); // shipping calls GetWorld here and discards the result
	AttachedSlot->TicketManager = SpawnedTicketManager; // +0x438
}

// 0x1446eff30[22284]
void ULoadedGameMode::OnRunningChanged()
{
	bRunning = ChildBool(RootRef, TEXT("running"));
	if (!IsLoaded || bUnknown_0x11D == bRunning) // +0x11D is the running state the prefabs were last moved to
	{
		return;
	}
	const TArray<TObjectPtr<UPrefabComponent>> Prefabs = loadedPrefabs;
	if (bRunning)
	{
		// CL 31419 gamemode start 0x144751be0, first block (the rest of that function is not transcribed, CODE_DEVIATIONS
		// D-31419-GAMEMODE-START): with config TicketManagerSettings.MaxTeamSizes set, a server spawns the ticket manager.
		if (ModuleState.IsValid()) // +0x2AC, 0x1413a27e0
		{
			UModuleState* State = ModuleState.Get();
			TOptional<FNetVarRef> Settings = State->ConfigRef.FindLeaf(FName(TEXT("TicketManagerSettings"))); // +0xE8, 0x1446b9ff0
			if (Settings.IsSet())
			{
				TOptional<FNetVarRef> MaxSizes = Settings.GetValue().FindLeaf(FName(TEXT("MaxTeamSizes")));
				if (MaxSizes.IsSet())
				{
					UWorld* CurrentWorld = GetWorld(); // vtable +0x188
					if (CurrentWorld == nullptr || CurrentWorld->GetNetMode() != NM_Client)
					{
						TNetVarMapView<float> View; // 0x14471f050
						View.Ref = MoveTemp(MaxSizes.GetValue()); // 0x1446c8270
						SpawnTicketManager(View.GetValues()); // 0x144761e60, 0x14477df70
					}
				}
			}
		}
		// 0x144751be0: the +0x290 pass over every active prefab (31419 +0x108), then the +0x2A8 pass (31419 +0x120, state 3), then
		// every script's BeginPlay (shipping: under a "Gamemode Begin Play" scope, 0x144684b10 / 0x14464fde0), then the slot's event.
		for (UPrefabComponent* Prefab : Prefabs)
		{
			if (Prefab != nullptr && Prefab->PrefabState == 2) // +0x104
			{
				Prefab->OnPrefabEvent.Broadcast();
			}
		}
		for (UPrefabComponent* Prefab : Prefabs)
		{
			if (Prefab != nullptr && Prefab->PrefabState == 2)
			{
				Prefab->OnBindGameData.Broadcast();
				Prefab->PrefabState = 3;
			}
		}
		bUnknown_0x11D = true; // +0x13E
		for (UPrefabComponent* Prefab : Prefabs)
		{
			if (Prefab != nullptr)
			{
				Prefab->RunPrefabScripts();
			}
		}
		if (AttachedSlot != nullptr) // +0x390 (no check in shipping)
		{
			AttachedSlot->OnBeginGamemode(); // 0x1447235c0 (ProcessEvent of the FName 0x149d24868)
		}
	}
	else
	{
		bUnknown_0x11D = false;
		for (UPrefabComponent* Prefab : Prefabs)
		{
			if (Prefab != nullptr)
			{
				Prefab->StopPrefabPlay();
			}
		}
		for (UPrefabComponent* Prefab : Prefabs)
		{
			if (Prefab != nullptr)
			{
				Prefab->ActivatePrefab();
			}
		}
	}
}

// 0x1446f01f0[22284]
void ULoadedGameMode::OnScriptsChanged()
{
	// The scripts object only signals a reload of the gamemode's script components (live editing); nothing to do until one is attached.
}

// 0x1446ef420[22284]
void ULoadedGameMode::OnObjectAdded(const FNetVarRef& Child)
{
	FNetworkedVariable* Node = LoadedGameModeNodeOf(Child);
	if (Node == nullptr || Node->Type != GNetVarTypeId_ObjectPrefab || ObjectPrefabManagerSystem == nullptr)
	{
		return;
	}
	const FNetworkedObjectPrefabData Data = *static_cast<FNetworkedObjectPrefab*>(Node)->GetData(); // copy 0x1447b7d20
	AActor* Actor = ObjectPrefabManagerSystem->SpawnPrefab(Data, Child, this); // 0x14472a980[22284]
	UWorld* MyWorld = GetWorld();
	if (Actor == nullptr || (MyWorld != nullptr && MyWorld->bIsTearingDown))
	{
		return;
	}
	if (parentActor != nullptr)
	{
		Actor->AttachToActor(parentActor, FAttachmentTransformRules::KeepRelativeTransform); // rules 0x14BA672B4[22284]
	}
	UPrefabComponent* Prefab = Actor->FindComponentByClass<UPrefabComponent>(); // vtable +0x6F0
	if (Prefab == nullptr)
	{
		return;
	}
	if (IsLoaded) // +0x11C
	{
		Prefab->Gamemode = this; // +0x440
		Prefab->ActivatePrefab(); // state 1 -> 2 (+0x28C), LOD +0xCA = 1, 0x144b0b170 / 0x1446e32a0[22284]
	}
	if (bUnknown_0x11D) // +0x11D
	{
		Prefab->BeginPrefabPlay(); // state 2 -> 3 (+0x290 / +0x2A8 broadcasts), then "BeginPlay" on the script component
	}
}

// 0x1446efa50[22284]
void ULoadedGameMode::OnObjectRemoved(const FNetVarRef& Child)
{
	FNetworkedVariable* Node = LoadedGameModeNodeOf(Child);
	if (Node == nullptr || Node->Type != GNetVarTypeId_ObjectPrefab || ObjectPrefabManagerSystem == nullptr)
	{
		return;
	}
	const FString Idx = static_cast<FNetworkedObjectPrefab*>(Node)->GetData()->Idx.ToString(EGuidFormats::DigitsWithHyphens);
	ObjectPrefabManagerSystem->DespawnPrefab(Idx, this);
}

void ULoadedGameMode::Unload()
{
	// TODO(ida31419 unverified): CL 22284 behaviour; the prefab id is the NetworkGUId string the sandbox engine keys objectMap with.
	if (RootRef.Holder != nullptr && RootRef.Holder->SubscriptionManager != nullptr)
	{
		RootRef.Holder->SubscriptionManager->Context->SubscriptionRegistry->UnregisterAll(this); // 0x1446f7fe0
	}
	if (ObjectPrefabManagerSystem != nullptr)
	{
		const TArray<TObjectPtr<UPrefabComponent>> Prefabs = loadedPrefabs;
		for (UPrefabComponent* Prefab : Prefabs)
		{
			if (Prefab != nullptr)
			{
				ObjectPrefabManagerSystem->DespawnPrefab(Prefab->NetworkGUId.ID.ToString(EGuidFormats::DigitsWithHyphens), this);
			}
		}
	}
	loadedPrefabs.Empty();
	IsLoaded = false;
}

// slot 22, 0x1446cb180[22284]
void ULoadedGameMode::BeginDestroy()
{
	if (IsLoaded) // +0x11C
	{
		UnloadGamemode(); // 0x1446f1500[22284]
	}
	if (ModuleStateLuaAPI != nullptr) // +0x298
	{
		ModuleStateLuaAPI->ConditionalBeginDestroy(); // 0x1412e30d0
	}
	Super::BeginDestroy(); // UObject::BeginDestroy 0x1412e2940
}

// 0x1446f1500[22284]
void ULoadedGameMode::UnloadGamemode()
{
	if (AttachedSlot != nullptr) // +0x320
	{
		AttachedSlot->LoadingState = 6; // slot +0x2A0 (CL 31419 0x144772950 stores 6; 22284 0x1446f1500 stored 8)
	}
	// (shipping also builds an FActorSpawnParameters named after GamemodeName (0x144016810) that is never used)
	IsLoaded = false;        // word +0x11C = 0
	bUnknown_0x11D = false;
	// Deviation: shipping first runs the module state's own teardown 0x1446ff2f0[22284] (UModuleState: unregisters its subscriptions, releases
	// its four handles +0x240..+0x258 and its two delegate holders +0x6D8 / +0x6E0); that UModuleState function is not reconstructed,
	// only the LuaAPI clear that follows it. Shipping does not null-check the weak pointer.
	if (UModuleState* State = ModuleState.Get()) // +0x28C
	{
		State->LuaAPI = nullptr; // +0x90
	}

	UNetVarsManager* Manager = UNetVarsManager::Get(GetWorld()); // 0x1446e0de0
	if (Manager == nullptr || Manager->netVarSystem == nullptr)  // +0x58
	{
		return;
	}
	if (TOptional<FNetVarRef> Objects = RootRef.FindLeaf(FName(TEXT("objects")), false)) // +0x218, 0x14473aa40
	{
		for (const FNetVarId& ChildId : Objects->Id.GetChildIds()) // 0x1446de820[22284]
		{
			FNetVarRef Child(ChildId.GetParentId(false), ChildId, Objects->Holder, false); // 0x1446e24b0 / 0x1446cca10
			OnObjectRemoved(Child); // 0x1446efa50[22284]
		}
	}
	if (bAttachedToSlot && GetWorld() != nullptr) // +0x328
	{
		if (UNetVarSystem* System = UNetVarsManager::Get(GetWorld())->netVarSystem)
		{
			System->SubscriptionRegistry->UnregisterAll(this); // +0x80, 0x1446f7fe0
		}
	}
	if (AttachedSlot != nullptr)
	{
		AttachedSlot->LoadingState = 1;
	}
}
