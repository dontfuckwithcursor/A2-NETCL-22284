// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x144694e30): cited-game function CHANGED since CL 22284 (0x144623390); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446f1700): cited-game function CHANGED since CL 22284 (0x144675a60); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446f9fa0): cited-game function CHANGED since CL 22284 (0x14467d010); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144729ef0): owned function CHANGED since CL 22284 (0x1446a4a90); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446b5780); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446bebc0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144748a90): owned function CHANGED since CL 22284 (0x1446c0470); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1446c0632); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144751610): cited-game function CHANGED since CL 22284 (0x1446cad20); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144751750): cited-game function CHANGED since CL 22284 (0x1446cae10); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144751790): cited-game function CHANGED since CL 22284 (0x1446cae50); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447517b0): cited-game function CHANGED since CL 22284 (0x1446cae70); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144751b30): owned function CHANGED since CL 22284 (0x1446cb1c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446cb2c0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144758150): owned function CHANGED since CL 22284 (0x1446d29c0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14476d8e0): cited-game function CHANGED since CL 22284 (0x1446dff80); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446e3340); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446eb6d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446ee2e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446ef420); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446efa50); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446eff30); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14477b0b0): cited-game function CHANGED since CL 22284 (0x1446f8660); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14477b4a0): cited-game function CHANGED since CL 22284 (0x1446f8970); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14472a4a0): cited-game function CHANGED since CL 22284 (0x1446f8bd0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14472a5b0): cited-game function CHANGED since CL 22284 (0x1446f8cf0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14472a570): cited-game function CHANGED since CL 22284 (0x1446f8e10); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14477f6f0): cited-game function CHANGED since CL 22284 (0x1446fced0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14470ec00); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1447138d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144716fe0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1447236c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14472a980); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: done: ctor (subobjects, tick flag), GetLifetimeReplicatedProps, BeginDestroy, BeginPlay/EndPlay/TickComponent, ShutdownPrefab
// NOTE:   0x14477f6f0 (except the Luau type-container release, see there), BeginComponent, the six BP_SetEditor* functions and their helpers
// NOTE:   (absolute 0x14477b0b0 / 0x14477b4a0, relative = ISelectableTransform I-vtable slots 17/19/18, names inferred; the data write-back
// NOTE:   replaces the changed transform leaf instead of rebuilding the node, see WritePrefabTransformLeaf).
// NOTE: finding: GetLifetimeReplicatedProps registers only NetworkGUId in shipping; isLocked is CPF_Net but never registered.
// NOTE: finding: BeginPlay/TickComponent are plain Super tail calls (shared jump thunks with ULuauBehavior).
#include "UPrefabComponent.h"
#include "U_Interface_NetVarSystem.h"
#include "UNetVarSystem.h"
#include "NetVarSubscriptionRegistry.h"
#include "ULuauScriptComponent.h"
#include "ULuauBehavior.h"
#include "NetworkedObjectPrefab.h"
#include "Net/UnrealNetwork.h"
#include "GameFramework/Actor.h"
#include "UA2Object.h"
#include "UObjectPrefabDefinitionSettings.h"
#include "ULE_ComponentGenerator.h"
#include "UNetVarsManager.h"
#include "Engine/World.h"
#include "ULoadedGameMode.h"
#include "AModuleSlot.h"
#include "NetVarStore.h"
#include "UObject/Package.h"

// ctor 0x144748a90 (forwards its FObjectInitializer)
UPrefabComponent::UPrefabComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bShouldTickWhenVisible = false;
	// 0x1446c0632[22284] `and byte ptr [this+0x42], 0FDh`: UActorComponent byte +0x42 is PrimaryComponentTick's flag byte (bit 0 =
	// bTickEvenWhenPaused, per UActorComponent::execSetTickableWhenPaused), so bit 1 is bCanEverTick.
	PrimaryComponentTick.bCanEverTick = false;
	// The rest of the ctor's stores are member defaults here: RootRef (+0x3A0, 0x14471f050) default-constructed, LODIndex (+0x394) = -1,
	// bEditorScaleOverridden (+0x430) = false. NOTE: it also sets +0x398 / +0x39C to -1 and the byte +0x410 to true; their readers were not traced,
	// so those three fields are not declared.
	A2Object = CreateDefaultSubobject<UA2Object>(TEXT("A2Object"));
	Settings = CreateDefaultSubobject<UObjectPrefabDefinitionSettings>(TEXT("Default Settings"));
}

// slot 62, 0x144729ef0. Slot 84 0x14472a710 is the UHT-generated ValidateGeneratedRepEnums (NetworkGUId, isLocked).
void UPrefabComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UPrefabComponent, NetworkGUId);
}

// slot 22, 0x144751b30
void UPrefabComponent::BeginDestroy()
{
	for (AActor* SubActor : subActors)
	{
		SubActor->Destroy(false);
	}
	Super::BeginDestroy();
}

// slot 118 (0x144752a70, shared jump thunk)
void UPrefabComponent::BeginPlay()
{
	Super::BeginPlay();
}

// slot 119, 0x144758150
void UPrefabComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	ShutdownPrefab(); // 0x14477f6f0
}

// 0x14477f6f0
void UPrefabComponent::ShutdownPrefab()
{
	if (PrefabState == 4)
	{
		return;
	}
	if (PrefabState == 2 || PrefabState == 3)
	{
		OnUnbindNetVars.Broadcast(); // +0x2C0 (slot 200)
		PrefabState = 1;
	}
	// NOTE: shipping then hands every behavior of CComponentsIDTable to the Luau bridge's type container
	// (GEngine->GetEngineSubsystem<UUnrealLuaBridge>()->TypeContainer, 0x144695260): its Luau object entry (UTypeContainer +0x1A0 map) is
	// detached (0x144680ea0) and queued for release (+0x1F0). That map is not modelled by the Luau module (UTypeContainer::Unknown1A0),
	// so this step is not performed here.
	if (scriptComponent != nullptr) // +0x280
	{
		scriptComponent->UnloadScripts(); // ULuauScriptRunner 0x144694e30
	}
	if (bSpawned) // +0x390
	{
		if (UWorld* World = GetWorld()) // vslot 49
		{
			if (UNetVarSystem* NetVarSystem = UNetVarsManager::Get(World)->netVarSystem) // 0x1446e0de0, +0x58
			{
				NetVarSystem->SubscriptionRegistry->UnregisterAll(this); // registry +0x80, 0x1446f7fe0
			}
		}
		bSpawned = false;
		for (const TPair<FString, TObjectPtr<ULuauBehavior>>& Pair : CComponentsIDTable)
		{
			ULuauBehavior* Behavior = Pair.Value;
			if (Behavior == nullptr)
			{
				continue; // guard (shipping dereferences unchecked)
			}
			for (FNetVarRef* Ref : { &Behavior->GameDataRef, &Behavior->ServerDataRef }) // +0x288 (holder +0x2C0), +0x2D0 (holder +0x308)
			{
				if (Ref->Holder != nullptr)
				{
					Ref->Holder->ReleaseRef(Ref->ParentId, *Ref); // 0x1446f1700
					Ref->Holder = nullptr;
				}
			}
		}
	}
	PrefabState = 4;
}

// slot 121 (0x142f405a0, jump thunk)
void UPrefabComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

// native thunk 0x14472ac10
// impl 0x1447517f0: NewObject 0x14473d110 in the transient package (0x1412e75f0), PrefabComponent (+0x28) / ComponentName (+0x50) set,
// appended to ComponentGenerators (+0x448).
ULE_ComponentGenerator* UPrefabComponent::BeginComponent(FName ComponentName)
{
	ULE_ComponentGenerator* Generator = NewObject<ULE_ComponentGenerator>(GetTransientPackage());
	Generator->PrefabComponent = this;
	Generator->ComponentName = ComponentName;
	ComponentGenerators.Add(Generator);
	return Generator;
}

// The prefab data write-back of the editor setters. Shipping copies the node's decoded data (GetData 0x1447236C0[22284], copy 0x1446BEBC0[22284]),
// changes the one transform field, and 0x1446B5780[22284] rebuilds the whole prefab node from that copy (Malloc 0x278 + FNetworkedObjectPrefab
// ctor 0x144716FE0[22284]) and lays it over the linked node (store ReplaceNode 0x1446f9fa0, bRemoveMissing true, an exclude-name set global
// 0x149d248a0). Every other child of the rebuilt node equals the current one, so the replace only changes that transform leaf.
// NOTE: the node builder 0x144716FE0[22284] and the data copy are not reconstructed (NetworkedObjectPrefab.h), so the changed leaf is replaced
// directly; the resulting store change (one queued value replacement) is the same.
void UPrefabComponent::WritePrefabTransformLeaf(const TCHAR* ChildName, FNetVarNodePtr NewLeaf)
{
	if (RootRef.Holder == nullptr)
	{
		return;
	}
	TOptional<FNetVarRef> Leaf = RootRef.FindLeaf(FName(ChildName), false);
	if (!Leaf.IsSet())
	{
		return;
	}
	FNetVarId& Id = Leaf.GetValue().Id;
	if (Id.Local.PoolSelect != 0)
	{
		Id.StoreData->ReplaceNode(MoveTemp(NewLeaf), Id.Local.Index, false, TSet<FName>());
	}
	else
	{
		Id.StoreData->ReplacePendingNode(MoveTemp(NewLeaf), Id.Local.Index, false, TSet<FName>());
	}
}

// The attached slot's world transform (Gamemode +0x440 -> AttachedSlot +0x320 -> root component (+0x1A8) ComponentToWorld (+0x1D0);
// identity without a root component).
static FTransform PrefabSlotTransform(const ULoadedGameMode* Gamemode)
{
	const USceneComponent* SlotRoot = Gamemode->AttachedSlot->GetRootComponent();
	return SlotRoot != nullptr ? SlotRoot->GetComponentTransform() : FTransform::Identity;
}

static FNetVarNodePtr MakePrefabVectorLeaf(const TCHAR* Name, const FVector& Value)
{
	FNetworkedVector3* Node = new FNetworkedVector3(FName(Name), Value);
	NetVarTrackVector3Allocation(Node); // 0x1446c1cb0
	return FNetVarNodePtr(Node);
}

static FNetVarNodePtr MakePrefabRotationLeaf(const TCHAR* Name, const FRotator& Value)
{
	FNetworkedRotation* Node = new FNetworkedRotation(FName(Name), Value);
	NetVarTrackRotationAllocation(Node); // 0x1447138d0[22284]
	return FNetVarNodePtr(Node);
}

// 0x14477b0b0: only with an attached slot; the position goes into slot space (InverseTransformPosition of the slot transform).
void UPrefabComponent::SetEditorAbsolutePosition(FVector Position)
{
	bEditorScaleOverridden = true; // +0x430
	if (Gamemode == nullptr || Gamemode->AttachedSlot == nullptr)
	{
		return;
	}
	const FVector Local = PrefabSlotTransform(Gamemode).InverseTransformPosition(Position);
	WritePrefabTransformLeaf(TEXT("position"), MakePrefabVectorLeaf(TEXT("position"), Local)); // data +0x30
	actor->SetActorRelativeLocation(Local); // +0x3E8
}

// 0x14477b4a0: Local = SlotRotation.Inverse() * Rotation; the data takes Local.Rotator() (0x1410D95C0[22284]), the actor the quaternion (0x14351B0D0[22284]).
void UPrefabComponent::SetEditorAbsoluteRotation(const FQuat& Rotation)
{
	bEditorScaleOverridden = true;
	if (Gamemode == nullptr || Gamemode->AttachedSlot == nullptr)
	{
		return;
	}
	const FQuat Local = PrefabSlotTransform(Gamemode).GetRotation().Inverse() * Rotation;
	WritePrefabTransformLeaf(TEXT("rotation"), MakePrefabRotationLeaf(TEXT("rotation"), Local.Rotator())); // data +0x48
	actor->SetActorRelativeRotation(Local);
}

// I-vtable slot 17, 0x14472a4a0
void UPrefabComponent::SetEditorRelativePosition(const FVector& Position)
{
	bEditorScaleOverridden = true;
	if (Gamemode == nullptr || Gamemode->AttachedSlot == nullptr)
	{
		return;
	}
	WritePrefabTransformLeaf(TEXT("position"), MakePrefabVectorLeaf(TEXT("position"), Position));
	actor->SetActorRelativeLocation(Position);
}

// I-vtable slot 19, 0x14472a5b0
void UPrefabComponent::SetEditorRelativeRotation(const FQuat& Rotation)
{
	bEditorScaleOverridden = true;
	if (Gamemode == nullptr || Gamemode->AttachedSlot == nullptr)
	{
		return;
	}
	WritePrefabTransformLeaf(TEXT("rotation"), MakePrefabRotationLeaf(TEXT("rotation"), Rotation.Rotator()));
	actor->SetActorRelativeRotation(Rotation);
}

// I-vtable slot 18, 0x14472a570 (no slot check in shipping)
void UPrefabComponent::SetEditorRelativeScale(const FVector& Scale)
{
	bEditorScaleOverridden = true;
	WritePrefabTransformLeaf(TEXT("scale"), MakePrefabVectorLeaf(TEXT("scale"), Scale)); // data +0x60
	actor->SetActorRelativeScale3D(Scale);
}

// native thunk 0x14472a8b0
// impl 0x1447515d0 (FVector copy, then 0x14477b0b0)
void UPrefabComponent::BP_SetEditorAbsolutePosition(const FVector& position)
{
	SetEditorAbsolutePosition(position);
}

// native thunk 0x14472a940
// impl 0x144751600 (tail jump to 0x14477b4a0)
void UPrefabComponent::BP_SetEditorAbsoluteRotation(const FQuat& rotator)
{
	SetEditorAbsoluteRotation(rotator);
}

// native thunk 0x14472a9d0
// impl 0x144751610: the flag, the data's Scale (+0x60) written back (0x1446B5780[22284], see WritePrefabTransformLeaf), then the actor's world scale.
void UPrefabComponent::BP_SetEditorAbsoluteScale(const FVector& scale)
{
	bEditorScaleOverridden = true;
	WritePrefabTransformLeaf(TEXT("scale"), MakePrefabVectorLeaf(TEXT("scale"), scale));
	actor->SetActorScale3D(scale); // sub_14351B380
}

// native thunk 0x14472aa60
// impl 0x144751750 (I-vtable +0x88 on this+0x230)
void UPrefabComponent::BP_SetEditorRelativePosition(const FVector& position)
{
	SetEditorRelativePosition(position);
}

// native thunk 0x14472aaf0
// impl 0x144751790 (I-vtable +0x98)
void UPrefabComponent::BP_SetEditorRelativeRotation(const FQuat& rotator)
{
	SetEditorRelativeRotation(rotator);
}

// native thunk 0x14472ab80
// impl 0x1447517b0 (I-vtable +0x90)
void UPrefabComponent::BP_SetEditorRelativeScale(const FVector& scale)
{
	SetEditorRelativeScale(scale);
}

// ---- spawn runtime ----

// 0x144763430
void UPrefabComponent::SetupBehaviors(USandboxEngine* Engine)
{
	if (bComponentsSetUp) // +0x270
	{
		return;
	}
	bComponentsSetUp = true;
	SetupComponents(); // vtable +0x3D8: the blueprint event that builds the editor components
	PrefabState = 1;   // +0x28C
}

// 0x1446e3340[22284]
void UPrefabComponent::ApplyData(const FNetworkedObjectPrefabData& Data)
{
	if (actor != nullptr)
	{
		if (!bIgnoreDataTransform) // +0x273
		{
			actor->SetActorRelativeLocation(Data.Position);
			actor->SetActorRelativeRotation(Data.Rotation);
			actor->SetActorRelativeScale3D(Data.Scale);
		}
		PrefabName = Data.Name; // +0x3F0
	}
}

// 0x1446eb6d0[22284]
void UPrefabComponent::OnPrefabDataChanged()
{
	if (RootRef.Id.Store == nullptr)
	{
		return;
	}
	const FNetworkedObjectPrefabData Data = *GetPrefabNode(RootRef.Id)->GetData();
	ApplyData(Data);
}

// Calls Function on every behavior of the prefab (CComponentsIDTable order). The four prefab events go through the native delegates
// (OnPrefabEvent ... OnBindServerData) instead; this helper serves ULoadedGameMode (slot 201).
void UPrefabComponent::ForEachBehavior(TFunctionRef<void(ULuauBehavior*)> Function)
{
	TArray<ULuauBehavior*> Behaviors;
	for (const TPair<FString, TObjectPtr<ULuauBehavior>>& Pair : CComponentsIDTable)
	{
		if (Pair.Value != nullptr)
		{
			Behaviors.Add(Pair.Value);
		}
	}
	for (ULuauBehavior* Behavior : Behaviors)
	{
		Function(Behavior);
	}
}

// the gamemode bound the prefab (0x1446ee2e0[22284] / 0x1446ef420[22284]): state 1 -> 2 after the +0x2D8 broadcast (slot 197, server data)
void UPrefabComponent::ActivatePrefab()
{
	if (PrefabState == 1)
	{
		OnBindServerData.Broadcast(); // +0x2D8 (slot 197 of every behavior)
		PrefabState = 2;
	}
}

// the gamemode runs (0x1446cb2c0[22284] / 0x1446ef420[22284]): +0x290 (slot 198) then +0x2A8 (slot 199, game data) -> state 3, then the script's BeginPlay
void UPrefabComponent::BeginPrefabPlay()
{
	StartPrefabData();
	RunPrefabScripts();
}

// 0x1446cb2c0[22284] runs this over every prefab of the gamemode before any script starts
void UPrefabComponent::StartPrefabData()
{
	if (PrefabState == 2)
	{
		OnPrefabEvent.Broadcast(); // +0x290 (slot 198)
	}
	if (PrefabState == 2)
	{
		OnBindGameData.Broadcast(); // +0x2A8 (slot 199)
		PrefabState = 3;
	}
}

void UPrefabComponent::RunPrefabScripts()
{
	if (scriptComponent != nullptr)
	{
		scriptComponent->BindExternalReferences(this);
		scriptComponent->CallScriptFunction("BeginPlay"); // 0x14470ec00[22284]
	}
}

// the gamemode stopped running (0x1446eff30[22284]): states 2/3 -> +0x2C0 (slot 200) -> 1, then +0x2D8 again -> 2
void UPrefabComponent::StopPrefabPlay()
{
	if (PrefabState == 2 || PrefabState == 3)
	{
		OnUnbindNetVars.Broadcast(); // +0x2C0 (slot 200)
		PrefabState = 1;
	}
}

void UPrefabComponent::DespawnPrefab()
{
	if (RootRef.Holder != nullptr && RootRef.Holder->SubscriptionManager != nullptr)
	{
		RootRef.Holder->SubscriptionManager->Context->SubscriptionRegistry->UnregisterAll(this); // 0x1446f7fe0
	}
	for (AActor* SubActor : subActors) // +0x400
	{
		if (SubActor != nullptr)
		{
			SubActor->Destroy();
		}
	}
	subActors.Empty();
	if (actor != nullptr)
	{
		actor->Destroy(); // 0x14355b6e0[22284]
	}
	bSpawned = false;
}
