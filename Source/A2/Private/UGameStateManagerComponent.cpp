// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1446b9ff0): cited-game function CHANGED since CL 22284 (0x14463fe20); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446bd840): cited-game function CHANGED since CL 22284 (0x144643f30); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446f1700): cited-game function CHANGED since CL 22284 (0x144675a60); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14467c440); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144745a90): cited-game function CHANGED since CL 22284 (0x1446bdcc0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14477d6c0): cited-game function CHANGED since CL 22284 (0x1446cb640); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453e7ca0): cited-game function CHANGED since CL 22284 (0x1446cd5e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1447236c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145322030); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145381ec0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145383720); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145385960); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145432a10): cited-game function CHANGED since CL 22284 (0x145391040); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145392520); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145438300): cited-game function CHANGED since CL 22284 (0x145396550); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145432b30): owned function CHANGED since CL 22284 (0x1453982d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453a4460); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145444ac0): owned function CHANGED since CL 22284 (0x1453a7290); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453aa9e0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14545c230): cited-game function CHANGED since CL 22284 (0x1453cb6d0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: (mc helper #44) blocker (P) resolved: slot 199 and BallHitEvent_Server now build the event name from the prefab node's Idx
// NOTE:   (FNetworkedObjectPrefab, SandboxEngine NetworkedObjectPrefab.h: GetPrefabNode(RootRef.Id)->GetData() 0x1447236c0[22284], data +0x10).
// NOTE: Done: BallHitEvent_Multicast (0x145432a00), SkipGameStateTimer (0x145453ec0), CallBallHitsStartTrigger (inlined in thunk 0x145375230),
// NOTE:   ctor 0x14542f910 (default form: ictor 0x145374320 -> ULuauBehavior() 0x144748860; ComponentName "gameStateManager"), OnRegister (slot 102,
// NOTE:   0x143696790 = Super thunk, ICF-shared), BeginPlay (slot 118, 0x1453ec3e0 = jmp ULuauBehavior::BeginPlay 0x144752a70), EndPlay (slot 119,
// NOTE:   0x1453f7f40 = jmp ULuauBehavior::EndPlay 0x142f70c10), layout asserts (own members relative to the base; absolute shipping offsets when the
// NOTE:   base is 0x450). (mc helper #38) slot 195 0x1453aa9e0[22284], slot 200 0x145432b30 (UNetEventsManager::RemoveObjectListeners 0x14467c440[22284]),
// NOTE:   slot 203 0x145444ac0, UpdateGameState 0x14545c230 (NetVarSetNumber 0x1446bd840).
// NOTE: (mc helper #44) slot 199 0x145392520[22284] and BallHitEvent_Server 0x145432a10 are real (AddListener<int32> 0x145381ec0[22284] /
// NOTE:   SendEvent<int32> 0x145383720[22284] on <prefab Idx> + suffix).
// NOTE: Findings: CurrentState's shipping default is -1 (ctor), not 0. +0x4C8 is a non-reflected qword zeroed by the ctor (use unknown).
// NOTE:   0x145322030[22284] = FDelegateGameStateChanged wrapper (byte currentState, byte StateNames); 0x14344a570 = int-param dynamic multicast
// NOTE:   wrapper (ICF-shared); 0x141364a70 = ProcessMulticastDelegate.
#include "UGameStateManagerComponent.h"
#include "A2LuauClasses.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"
#include "NetworkedObjectPrefab.h"
#include "UNetEventsManager.h"
#include "Engine/World.h"

// The node behind a FindLeaf result, read straight through its id as shipping does (PoolSelect 0 -> Records0 +0x1B0, else Records1 +0x198;
// record +0x08 = node), without an IsSet check.
static FORCEINLINE FNetworkedVariable* GameStateLeafNode(const TOptional<FNetVarRef>& Ref)
{
	const FNetVarId& Id = Ref.GetValue().Id;
	return (Id.Local.PoolSelect == 0 ? Id.StoreData->Records0 : Id.StoreData->Records1).GetData()[Id.Local.Index]->Node;
}
// Own members laid out after ULuauBehavior + the ILuauPlugin vptr (shipping: ULuauBehavior 0x450, vptr +0x450, SkipGameState +0x458).
// ULuauBehavior's model is not shipping-sized yet, so the own layout is asserted relative to the base, and the absolute shipping offsets
// are asserted whenever the base has its shipping size.
#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
#define A2_GSM_REL(Member, Shipping) static_assert(STRUCT_OFFSET(UGameStateManagerComponent, Member) - sizeof(ULuauBehavior) == (Shipping) - 0x450, \
	"UGameStateManagerComponent::" #Member " shipping +" #Shipping " (relative to ULuauBehavior 0x450)"); \
	static_assert(sizeof(ULuauBehavior) != 0x450 || STRUCT_OFFSET(UGameStateManagerComponent, Member) == (Shipping), \
	"UGameStateManagerComponent::" #Member " shipping +" #Shipping);
A2_GSM_REL(SkipGameState, 0x458)
A2_GSM_REL(ForceBallHitStartTrigger, 0x468)
A2_GSM_REL(OnGameStateChanged, 0x478)
A2_GSM_REL(GetArenaWalls, 0x488)
A2_GSM_REL(BallHitEvent, 0x498)
A2_GSM_REL(GetScoreboards, 0x4A8)
A2_GSM_REL(bClientGotScoreboards, 0x4B8)
A2_GSM_REL(CurrentState, 0x4BC)
A2_GSM_REL(GameStateManager, 0x4C0)
A2_GSM_REL(Unknown4C8, 0x4C8)
#undef A2_GSM_REL
static_assert(sizeof(UGameStateManagerComponent) - sizeof(ULuauBehavior) == 0x4D0 - 0x450, "UGameStateManagerComponent shipping size 0x4D0");
static_assert(sizeof(ULuauBehavior) != 0x450 || sizeof(UGameStateManagerComponent) == 0x4D0, "UGameStateManagerComponent shipping size 0x4D0");
#endif
// 0x14542f910 (ictor 0x145374320 passes only the object: default-ctor form; Super is ULuauBehavior() 0x144748860)
UGameStateManagerComponent::UGameStateManagerComponent()
{
	// Member init in shipping: delegates +0x458..+0x4B0 and bClientGotScoreboards / GameStateManager / +0x4C8 zeroed, CurrentState = -1.
	CurrentState = -1; // the UPROPERTY's in-class initializer (0) is generated; shipping's member init stores -1
	ComponentName = FString("gameStateManager"); // +0x360: ANSI ctor 0x140fcdf50 (string 0x148556758[22284]), move-assigned (old buffer freed 0x141025c90)
}
// slot 102, 0x143696790 (jmp USceneComponent::OnRegister 0x1437d5690; ICF-shared with e.g. UCameraComponent / UGameTimeComponent)
void UGameStateManagerComponent::OnRegister()
{
	Super::OnRegister();
}
// slot 118, 0x1453ec3e0 (jmp ULuauBehavior::BeginPlay 0x144752a70; ICF-shared)
void UGameStateManagerComponent::BeginPlay()
{
	Super::BeginPlay();
}
// slot 119, 0x1453f7f40 (jmp ULuauBehavior::EndPlay 0x142f70c10; ICF-shared)
void UGameStateManagerComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}
// slot 196, 0x1453aa9e0[22284] (base: empty). The leaf is read without an IsSet check (cvttss2si on the number node's +0x38).
void UGameStateManagerComponent::LuauSlot196_OnGameDataChanged()
{
	TOptional<FNetVarRef> StateRef = GameDataRef.FindLeaf(FName("currentState"), false); // 0x1446b9ff0
	const int32 NewState = (int32)static_cast<FNetworkedNumber*>(GameStateLeafNode(StateRef))->Value;
	StateRef.Reset(); // 0x1446f1700 if set
	if (!bClientGotScoreboards)
	{
		GetScoreboards.Broadcast(); // 0x14322ca20
	}
	if (NewState != CurrentState)
	{
		CurrentState = NewState;
		OnGameStateChanged.Broadcast((uint8)NewState, (EStateNames)0); // 0x145322030[22284]
	}
}
// slot 200, 0x145432b30 (0x145392520[22284]); CL 31419 also listens for the scraprun event
void UGameStateManagerComponent::LuauSlot200_BindGameData()
{
	Super::LuauSlot200_BindGameData(); // 0x144751f70
	GetArenaWalls.Broadcast();          // 0x14322ca20
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>(); // 0x14473bc00
	const FString EventSuffix = FString("_GameStateManager_BallHitEvent_Server");
	// <prefab Idx> (GetData 0x1447236c0[22284], data +0x10) + suffix (operator+ 0x140fd30a0), passed by value to AddListener<int32> 0x145381ec0[22284].
	NetEventsManager->AddListener<int32>(this, &UGameStateManagerComponent::BallHitEvent_Multicast, GetPrefabNode(RootRef.Id)->GetData()->Idx.ToString(EGuidFormats::DigitsWithHyphens) + EventSuffix);
	const FString ScraprunSuffix = FString("_GameStateManager_ScraprunEvent_Server"); // 0x14865ad30
	NetEventsManager->AddListener<int32>(this, &UGameStateManagerComponent::ScraprunEvent_Multicast, GetPrefabNode(RootRef.Id)->GetData()->Idx.ToString(EGuidFormats::DigitsWithHyphens) + ScraprunSuffix); // 0x1453d9600
}
// slot 201, 0x14543acd0. The manager is fetched first; the listeners are removed unless the world is a client (no world counts as not a client).
void UGameStateManagerComponent::LuauSlot201_UnbindNetVars()
{
	Super::LuauSlot201_UnbindNetVars(); // 0x1453e7ca0
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>();
	UWorld* World = GetWorld();
	if (World == nullptr || World->GetNetMode() != NM_Client) // UWorld::InternalGetNetMode 0x14402cf90, cmp 3
	{
		NetEventsManager->RemoveObjectListeners(this); // 0x14467c440[22284] (tail call)
	}
}
// slot 203, 0x1453a4460[22284] (no Super call): only "currentState", from "default__currentState" (child lookup 0x144745a90)
void UGameStateManagerComponent::LuauSlot203_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties)
{
	const int32* DefaultIndex = Defaults->ChildIndices.Find(FName("default__currentState"));
	const FNetworkedVariable* Default = DefaultIndex != nullptr && Defaults->Children.IsValidIndex(*DefaultIndex) ? Defaults->Children[*DefaultIndex].Get() : nullptr;
	if (Default == nullptr || Default->Type != GNetVarTypeId_Number || Properties->ChildIndices.Contains(FName("currentState")))
	{
		return; // shipping reads the default unchecked
	}
	FNetworkedNumber* Node = new FNetworkedNumber(FName("currentState"), static_cast<const FNetworkedNumber*>(Default)->Value); // Malloc 0x48
	NetVarTrackNumberAllocation(Node);
	const int32 Index = Properties->Children.Add(FNetVarNodePtr(Node));
	Properties->ChildIndices.Add(Node->Name, Index); // 0x141042150
}
// slot 204, 0x145444ac0 (no Super call).
void UGameStateManagerComponent::LuauSlot204_BuildDefaults(FNetworkedObject* Defaults)
{
	// Malloc 0x48: 0x1446c56f0 type 3, vtable 0x1480dfe50, +0x38 = 0.0f, +0x3C = 0.
	FNetworkedNumber* Node = new FNetworkedNumber(FName("default__currentState"), 0.0f);
	NetVarTrackNumberAllocation(Node); // 0x1446c1980
	const int32 Index = Defaults->Children.Add(FNetVarNodePtr(Node)); // +0x88
	Defaults->ChildIndices.Add(Node->Name, Index);                    // +0x38, 0x141042150
}
// native thunk 0x145374f90, impl 0x145432a00
void UGameStateManagerComponent::BallHitEvent_Multicast(int32 I)
{
	BallHitEvent.Broadcast(I); // 0x14344a570
}

// native thunk 0x145375020, impl 0x145432a10
void UGameStateManagerComponent::BallHitEvent_Server(int32 I)
{
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>();
	const FString EventSuffix = FString("_GameStateManager_BallHitEvent_Server"); // FString_Ansi
	// <prefab Idx> (GetData 0x1447236c0[22284], data +0x10) + suffix (operator+ 0x140fd30a0); SendEvent<int32> 0x145383720[22284].
	NetEventsManager->SendEvent(GetPrefabNode(RootRef.Id)->GetData()->Idx.ToString(EGuidFormats::DigitsWithHyphens) + EventSuffix, I);
}

// native thunk 0x1453750b0, impl 0x145438300
void UGameStateManagerComponent::BindLuauClasses(ULuauVM* luauVM)
{
	// _G.gameStateManager with "getGameStateManager" returning this (closure 0x145385960[22284] over a registry ref to the component)
	A2LuauClasses::ClassWithInstanceGetter(luauVM, "gameStateManager", "getGameStateManager", UGameStateManagerComponent::StaticClass());
}

// native thunk 0x145375230 (impl inlined in the thunk)
void UGameStateManagerComponent::CallBallHitsStartTrigger()
{
	ForceBallHitStartTrigger.Broadcast(); // 0x14322ca20
}

// native thunk 0x145376780
void UGameStateManagerComponent::ScraprunEvent_Multicast(int32 I)
{

	// impl 0x14544f270
	ScraprunEvent.Broadcast(I); // +0x4A8, 0x14344a570
}

// native thunk 0x145376810
// impl 0x14544f280: as BallHitEvent_Server with the scraprun suffix
void UGameStateManagerComponent::ScraprunEvent_Server(int32 I)
{
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>(); // 0x14473bc00
	const FString EventSuffix = FString("_GameStateManager_ScraprunEvent_Server");
	NetEventsManager->SendEvent(GetPrefabNode(RootRef.Id)->GetData()->Idx.ToString(EGuidFormats::DigitsWithHyphens) + EventSuffix, I); // 0x1453dafe0
}

// native thunk 0x145376dc0, impl 0x145453ec0
void UGameStateManagerComponent::SkipGameStateTimer()
{
	SkipGameState.Broadcast(); // 0x14322ca20
}

// native thunk 0x145376fd0, impl 0x14545c230
void UGameStateManagerComponent::UpdateGameState(uint8 NewState)
{
	// The temporary optional is destroyed right after the set (no IsSet check in shipping).
	NetVarSetNumber(GameDataRef.FindLeaf(FName("currentState"), false).GetValue(), (float)NewState); // 0x1446b9ff0 + 0x1446bd840
}

