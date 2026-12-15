// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1444c9260): cited-game function CHANGED since CL 22284 (0x144494b20); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14454c160): cited-game function CHANGED since CL 22284 (0x14450c950); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1445510a0): cited-game function CHANGED since CL 22284 (0x144511090); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1445ce630): cited-game function CHANGED since CL 22284 (0x14457f550); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1445d0720): cited-game function CHANGED since CL 22284 (0x144581570); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446b9ff0): cited-game function CHANGED since CL 22284 (0x14463fe20); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446401d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144643740); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446ab9d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446b19a0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14473a600): cited-game function CHANGED since CL 22284 (0x1446b1b40); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144745a90): cited-game function CHANGED since CL 22284 (0x1446bdcc0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446c2950); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14477d6c0): cited-game function CHANGED since CL 22284 (0x1446cb640); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446d8c20); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1446dd010); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446df7d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446fa700); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447dadd0): cited-game function CHANGED since CL 22284 (0x14472bf60); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145430140): owned function CHANGED since CL 22284 (0x14538c7c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145392fc0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14539f410); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454545b0): cited-game function CHANGED since CL 22284 (0x1453a40e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453a5ac0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145444dd0): owned function CHANGED since CL 22284 (0x1453a83c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453ae0c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453b98a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453bbe90); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453c3c80); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453ea580); re-reconstruct from the 31419 binary
// NOTE: done: GetSpawnedTicketManager. KillTicketManager and SpawnTicketManager are virtual in shipping (the exec thunks
// NOTE: dispatch through vtable slot 210 / 209, passing both maps by value); (mc #55) their slot bodies 0x1454545b0 / 0x1453c3c80[22284] are in.
// NOTE: (mc #55) done: ctor 0x145430140 (default form: ULuauBehavior() 0x144748860; ComponentName "ticketManagerSpawner"; binds
// NOTE:   ATicketManager::TicketManagerTestsDelegate) and the test body 0x1453BBE90[22284] (TicketManagerSpawnerComponent.cpp:408..777).
// NOTE:   Primary vtable 0x1486471b0 overrides ULuauBehavior slots
// NOTE:   195 0x1453ae0c0[22284], 199 0x145392fc0[22284], 200 (empty 0x140faad80), 202 0x1453a5ac0[22284], 203 0x145444dd0, 204 0x1454405b0, 206 0x1453b98a0[22284],
// NOTE:   and adds 209 0x1453c3c80[22284] (SpawnTicketManager) / 210 0x1454545b0 (KillTicketManager). All slot overrides are reconstructed
// NOTE:   below (195, 199, 200, 202, 203, 204, 206). +0x450 / +0x4A8 have no reader or writer besides the ctor (checked in every slot body).
// NOTE:   No cooked Blueprint derives from this class (not in cdo_subobjects.json); the ctor creates no default subobjects.
#include "UTicketManagerSpawnerComponent.h"
#include "ATicketManager.h"
#include "AModuleSlot.h"
#include "UTicketHolder.h"
#include "AVRPawn.h"
#include "AVRAIController.h"
#include "AA2GameModeBase.h"
#include "Engine/World.h"
#include "UPrefabComponent.h"
#include "ULoadedGameMode.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "NetVarMapView.h"
#include "NetworkedVariable.h"
#include "imgui.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UTicketManagerSpawnerComponent, Unknown450) == 0x450, "shipping +0x450 (ctor 0x145430140)");
static_assert(STRUCT_OFFSET(UTicketManagerSpawnerComponent, DefaultTeamColor) == 0x458, "shipping 0x458");
static_assert(STRUCT_OFFSET(UTicketManagerSpawnerComponent, TicketManagerClass) == 0x478, "shipping 0x478");
static_assert(STRUCT_OFFSET(UTicketManagerSpawnerComponent, SpawnedTicketManager) == 0x480, "shipping 0x480");
static_assert(STRUCT_OFFSET(UTicketManagerSpawnerComponent, AttachedSlotID) == 0x488, "shipping +0x488 (FString, slot 199)");
static_assert(STRUCT_OFFSET(UTicketManagerSpawnerComponent, TicketManagerSpawned) == 0x498, "shipping 0x498");
static_assert(STRUCT_OFFSET(UTicketManagerSpawnerComponent, Unknown4A8) == 0x4A8, "shipping +0x4A8");
static_assert(sizeof(UTicketManagerSpawnerComponent) == 0x4B0, "shipping size 0x4B0");
#endif

// 0x1453BBE90[22284] (0x1CB0 bytes; reached through the lambda bound below: delegate instance vtable 0x148556C78[22284], Execute 0x14539f410[22284] is
// `jmp 0x1453BBE90[22284]` with the manager). Spawns AI controller + AI pawn pairs on the manager, runs ticket give/check/clear checks and logs
// a summary (LogTemp; original file A2\Private\GameModeComponents\TicketManagerSpawnerComponent.cpp). Name INFERRED.
bool UTicketManagerSpawnerComponent::RunTicketManagerTests(ATicketManager* Manager)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
	return {};
}

// 0x145430140 (default-ctor form: Super is ULuauBehavior() 0x144748860). Member init: +0x450 = 0, DefaultTeamColor via the FTeamColor
// 5-arg ctor 0x14471f210 (0xFF61697F, 0xFF050506, 0, FName("NoPreference"), NAME_None), +0x478..+0x4A0 zeroed.
UTicketManagerSpawnerComponent::UTicketManagerSpawnerComponent()
	: DefaultTeamColor(FColor(0xFF61697F), FColor(0xFF050506), 0, FName("NoPreference"), NAME_None)
{
	PrimaryComponentTick.bCanEverTick = false;            // byte +0x42 &= ~2
	ComponentName = FString("ticketManagerSpawner");      // +0x360: ANSI FString, move-assigned
	// Global 0x149d25c10 rebound by every construction (CDO included): captureless lambda, instance vtable 0x148556C78[22284].
	ATicketManager::TicketManagerTestsDelegate.BindLambda([](ATicketManager* Manager)
	{
		return RunTicketManagerTests(Manager);
	});
}

// native thunk 0x1453a9ec0, impl 0x145440b40
ATicketManager* UTicketManagerSpawnerComponent::GetSpawnedTicketManager()
{
	return SpawnedTicketManager;
}

// native thunk 0x1453aa8c0 -> vtable slot 211 (+0x698) 0x145443610 (virtual in shipping; the UFUNCTION declaration is kept as reflected).
void UTicketManagerSpawnerComponent::KillTicketManager()
{
	if (SpawnedTicketManager != nullptr) // +0x480
	{
		SpawnedTicketManager->Destroy(); // 0x1434eda20 (false, true)
		SpawnedTicketManager = nullptr;
	}
}

// native thunk 0x1453af7d0 -> vtable slot 210 (+0x690) 0x1454545b0 (virtual in shipping, maps passed by value). This class's slot body only
// destroys its two by-value map arguments; there is no other code.
void UTicketManagerSpawnerComponent::SpawnTicketManager(const TMap<FName, float>& NewMaximumTeamSizes, const TMap<FName, float>& NewTeamColors)
{
}

// slot 200, 0x145392fc0[22284]
void UTicketManagerSpawnerComponent::LuauSlot200_BindGameData()
{
	Super::LuauSlot200_BindGameData(); // 0x14477d6c0
	// +0x438 -> +0x440 -> +0x320 -> +0x390 (no null checks), assigned with the range ctor 0x140fd16e0 (Len)
	AttachedSlotID = ObjectPrefabComponent->Gamemode->AttachedSlot->SlotID;

	// serverData (key 0x149C09020[22284]) . "spawnOnStart" leaf (0x1446b9ff0); gameData (0x149C09028[22284]) . "MaxTeamSizes" / "TeamColors" children
	// (0x1446401d0[22284]). Every RootRef lookup is the cached FindChild 0x14473a600.
	TOptional<FNetVarRef> SpawnOnStart;
	if (TOptional<FNetVarRef> ServerData = RootRef.FindChild(FName(TEXT("serverData")), false))
	{
		SpawnOnStart = ServerData.GetValue().FindLeaf(FName("spawnOnStart"), false);
	}
	TOptional<FNetVarRef> MaxTeamSizes;
	if (TOptional<FNetVarRef> GameData = RootRef.FindChild(FName(TEXT("gameData")), false))
	{
		MaxTeamSizes = GameData.GetValue().FindChild(FName("MaxTeamSizes"), false);
	}
	TOptional<FNetVarRef> TeamColors;
	if (TOptional<FNetVarRef> GameData = RootRef.FindChild(FName(TEXT("gameData")), false))
	{
		TeamColors = GameData.GetValue().FindChild(FName("TeamColors"), false);
	}

	if (!SpawnOnStart.IsSet())
	{
		return;
	}
	const FNetVarRef& SpawnRef = SpawnOnStart.GetValue();
	const FNetworkedVariable* SpawnNode = (SpawnRef.Id.Local.PoolSelect == 0 ? SpawnRef.Id.StoreData->Records0 : SpawnRef.Id.StoreData->Records1).GetData()[SpawnRef.Id.Local.Index]->Node;
	if (!static_cast<const FNetworkedBool*>(SpawnNode)->Value || !MaxTeamSizes.IsSet()) // node +0x38, no type check in shipping
	{
		return;
	}
	UWorld* World = GetWorld();
	if (World != nullptr && World->GetNetMode() == NM_Client) // 0x1440a0990[22284] != 3
	{
		return;
	}
	// two float map views (ctor 0x1446fa700[22284], Ref move 0x1446c2950[22284], GetValues 0x1446df7d0[22284]); TeamColors is moved without an IsSet test
	TNetVarMapView<float> SizesView;
	SizesView.Ref = MoveTemp(MaxTeamSizes.GetValue());
	const TMap<FName, float> Sizes = SizesView.GetValues();
	TNetVarMapView<float> ColorsView;
	if (TeamColors.IsSet())
	{
		ColorsView.Ref = MoveTemp(TeamColors.GetValue());
	}
	const TMap<FName, float> Colors = TeamColors.IsSet() ? ColorsView.GetValues() : TMap<FName, float>();
	SpawnTicketManager(Sizes, Colors); // vtable +0x690 (slot 210), maps copied (0x142faf1c0)
}

// slot 201, shared empty body 0x140faad80: shipping overrides ULuauBehavior's unbind with nothing (no Super call).
void UTicketManagerSpawnerComponent::LuauSlot201_UnbindNetVars()
{
}

// slot 205, 0x1454405b0
FLuauBehaviorTypeDefinitions UTicketManagerSpawnerComponent::LuauSlot205_GetLuauTypeDefinitions()
{
	FLuauBehaviorTypeDefinitions Definitions; // four empty FStrings (built from the empty literal), Unknown50 zeroed
	Definitions.Declarations = FString("local SpawnTicketManager: () -> ()\nlocal KillTicketManager: () -> ()\n");
	return Definitions;
}

namespace TicketManagerSpawnerNetVars
{
	// Malloc 0x48, 0x1446c56f0 type 3, vtable 0x1480dfe50 (UNumberNetVar::MakeNumber_Implementation = the allocation tracker)
	static FNetworkedVariable* MakeNumber(FName Name, float Value)
	{
		FNetworkedNumber* Node = new FNetworkedNumber(Name, Value);
		NetVarTrackNumberAllocation(Node);
		return Node;
	}
	// Malloc 0x50, type 4, vtable 0x1480dfe58, +0x48 = 0x200 (tracker 0x14472ccf0)
	static FNetworkedVariable* MakeString(FName Name, const FString& Value)
	{
		FNetworkedString* Node = new FNetworkedString(Name, Value);
		NetVarTrackStringAllocation(Node);
		return Node;
	}
	static void AddChild(FNetworkedObject* Parent, FNetworkedVariable* Child)
	{
		const int32 Index = Parent->Children.Add(FNetVarNodePtr(Child)); // +0x88
		Parent->ChildIndices.Add(Child->Name, Index);                    // +0x38 (TMap add 0x14431c..., replaces)
	}
	// Malloc 0xA0 + 0x1446ab9d0[22284] (name, moved child array), tracker 0x1447300f0
	static FNetworkedObject* MakeObject(FName Name, std::initializer_list<FNetworkedVariable*> Children)
	{
		FNetworkedObject* Object = new FNetworkedObject(Name);
		NetVarTrackObjectAllocation(Object);
		for (FNetworkedVariable* Child : Children)
		{
			AddChild(Object, Child);
		}
		return Object;
	}
	// FNetworkedObject child lookup by name (0x144745a90)
	static const FNetworkedVariable* FindChild(const FNetworkedObject* Object, FName Name)
	{
		const int32* Index = Object->ChildIndices.Find(Name);
		return Index != nullptr && Object->Children.IsValidIndex(*Index) ? Object->Children[*Index].Get() : nullptr;
	}
}

// slot 196, 0x1453ae0c0[22284] (no Super call). Reads gameData's TeamSizes / MaxTeamSizes / TeamColors (number maps) and TeamDisplayStrings
// (string map) through four map views (0x1446fa700[22284] / 0x1446c2950[22284]; GetValues 0x1446df7d0[22284], or the cached-node path 0x144aeef40 +
// 0x14473f8c0[22284] when the record has a pending replacement), builds the key and value arrays of each (0x1434c5310 / 0x1446b19a0[22284] /
// 0x1434c5650) and copies the display strings into a TArray<FString>, then destroys everything: the body has no lasting effect beyond
// the views' record reads (debug code whose consumer was compiled out).
void UTicketManagerSpawnerComponent::LuauSlot196_OnGameDataChanged()
{
	TOptional<FNetVarRef> GameData = RootRef.FindChild(FName(TEXT("gameData")), false); // 0x14473a600 per lookup in shipping
	if (!GameData.IsSet())
	{
		return;
	}
	TOptional<FNetVarRef> TeamSizesRef = GameData.GetValue().FindChild(FName("TeamSizes"), false);
	TOptional<FNetVarRef> MaxTeamSizesRef = GameData.GetValue().FindChild(FName("MaxTeamSizes"), false);
	TOptional<FNetVarRef> TeamColorsRef = GameData.GetValue().FindChild(FName("TeamColors"), false);
	TOptional<FNetVarRef> DisplayStringsRef = GameData.GetValue().FindChild(FName("TeamDisplayStrings"), false);
	if (!TeamSizesRef.IsSet() || !MaxTeamSizesRef.IsSet() || !TeamColorsRef.IsSet() || !DisplayStringsRef.IsSet())
	{
		return; // shipping moves the optionals into the views without IsSet checks
	}
	TNetVarMapView<float> MaxTeamSizesView;
	MaxTeamSizesView.Ref = MoveTemp(MaxTeamSizesRef.GetValue());
	TNetVarMapView<float> TeamColorsView;
	TeamColorsView.Ref = MoveTemp(TeamColorsRef.GetValue());
	TNetVarMapView<float> TeamSizesView;
	TeamSizesView.Ref = MoveTemp(TeamSizesRef.GetValue());
	TNetVarMapView<FString> DisplayStringsView;
	DisplayStringsView.Ref = MoveTemp(DisplayStringsRef.GetValue());
	const TMap<FName, float> MaxTeamSizes = MaxTeamSizesView.GetValues();
	const TMap<FName, float> TeamSizes = TeamSizesView.GetValues();
	const TMap<FName, float> TeamColors = TeamColorsView.GetValues();
	const TMap<FName, FString> DisplayStrings = DisplayStringsView.GetValues();
	TArray<FName> Keys;
	TArray<float> Values;
	MaxTeamSizes.GenerateKeyArray(Keys);
	MaxTeamSizes.GenerateValueArray(Values);
	TeamSizes.GenerateKeyArray(Keys);
	TeamSizes.GenerateValueArray(Values);
	TeamColors.GenerateKeyArray(Keys);
	TeamColors.GenerateValueArray(Values);
	TArray<FString> Strings;
	DisplayStrings.GenerateValueArray(Strings);
}

// slot 203, 0x1453a5ac0[22284] (no Super call)
void UTicketManagerSpawnerComponent::LuauSlot203_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties)
{
	using namespace TicketManagerSpawnerNetVars;
	AddChild(Properties, MakeObject(FName("TeamSizes"), { MakeNumber(FName(TEXT("0")), -1.0f), MakeNumber(FName(TEXT("1")), -1.0f) }));
	AddChild(Properties, MakeObject(FName("TeamDisplayStrings"),
		{ MakeString(FName(TEXT("0")), FString("empty")), MakeString(FName(TEXT("1")), FString("empty")) }));
	// MaxTeamSizes / TeamColors: a deep copy of the Defaults child (clone 0x1446b68e0, flag byte +0x1A copied) when present, otherwise
	// the built-in {3, 3} / {4, 0} object (0x144643740[22284] + child add 0x144736f70).
	const FNetworkedVariable* DefaultMaxTeamSizes = FindChild(Defaults, FName("MaxTeamSizes"));
	const FNetworkedVariable* DefaultTeamColors = FindChild(Defaults, FName("TeamColors"));
	if (DefaultMaxTeamSizes != nullptr)
	{
		FNetVarNodePtr Copy = NetVarCloneNode(DefaultMaxTeamSizes);
		Copy->bFlag1A = DefaultMaxTeamSizes->bFlag1A;
		AddChild(Properties, Copy.Release());
	}
	else
	{
		AddChild(Properties, MakeObject(FName("MaxTeamSizes"), { MakeNumber(FName(TEXT("0")), 3.0f), MakeNumber(FName(TEXT("1")), 3.0f) }));
	}
	if (DefaultTeamColors != nullptr)
	{
		FNetVarNodePtr Copy = NetVarCloneNode(DefaultTeamColors);
		Copy->bFlag1A = DefaultTeamColors->bFlag1A;
		AddChild(Properties, Copy.Release());
	}
	else
	{
		AddChild(Properties, MakeObject(FName("TeamColors"), { MakeNumber(FName(TEXT("0")), 4.0f), MakeNumber(FName(TEXT("1")), 0.0f) }));
	}
}

// slot 204, 0x145444dd0 (no Super call)
void UTicketManagerSpawnerComponent::LuauSlot204_BuildDefaults(FNetworkedObject* Defaults)
{
	using namespace TicketManagerSpawnerNetVars;
	// Malloc 0x40, type 2, vtable 0x1480dfe48, +0x38 = true (UBoolNetVar::MakeBool_Implementation = tracker)
	FNetworkedBool* SpawnOnStart = new FNetworkedBool(FName("spawnOnStart"), true);
	NetVarTrackBoolAllocation(SpawnOnStart);
	AddChild(Defaults, SpawnOnStart);
	AddChild(Defaults, MakeObject(FName("MaxTeamSizes"), { MakeNumber(FName(TEXT("0")), 3.0f), MakeNumber(FName(TEXT("1")), 3.0f) }));
	AddChild(Defaults, MakeObject(FName("TeamColors"), { MakeNumber(FName(TEXT("0")), 4.0f), MakeNumber(FName(TEXT("1")), 0.0f) }));
}

// slot 207, 0x1453b98a0[22284]: editable "Max Team Sizes" table of serverData.MaxTeamSizes; an edit writes the whole map to gameData (when
// bound) and to serverData (SetValues: record node, Values copy 0x144fb3590[22284], MakeNode 0x1446d8c20[22284], ReplaceNode 0x1446dd010[22284]).
void UTicketManagerSpawnerComponent::LuauSlot207_DrawImGuiDebug()
{
	ImGui::SeparatorText("Max Team Sizes"); // 0x14456b430
	if (!ImGui::BeginTable("Teams", 3, 0, ImVec2(0.0f, 0.0f))) // 0x1444654b0
	{
		return;
	}
	ImGui::TableSetupColumn("Name");    // 0x1445d0720
	ImGui::TableSetupColumn("MaxSize");
	ImGui::TableSetupColumn("Delete");
	TOptional<FNetVarRef> ServerSizes = ServerDataRef.FindChild(FName("MaxTeamSizes"), false); // 0x1446401d0[22284] on +0x2D0
	TMap<FName, float> Sizes;
	if (ServerSizes.IsSet())
	{
		TNetVarMapView<float> View;
		View.Ref = MoveTemp(ServerSizes.GetValue());
		Sizes = View.GetValues();
	}
	int32 Row = 0;
	for (TPair<FName, float>& Entry : Sizes)
	{
		ImGui::PushID(Row++);          // 0x1445510a0
		ImGui::TableNextColumn();      // 0x1445ce630
		ImGui::Text("%s", TCHAR_TO_UTF8(*Entry.Key.ToString())); // 0x1445d63e0
		ImGui::TableNextColumn();
		if (ImGui::InputFloat("", &Entry.Value, 0.0f, 0.0f, "%.3f")) // 0x144522280
		{
			if (GameDataRef.Holder != nullptr) // +0x2C0
			{
				if (TOptional<FNetVarRef> GameSizes = GameDataRef.FindChild(FName("MaxTeamSizes"), false))
				{
					TNetVarMapView<float> View;
					View.Ref = MoveTemp(GameSizes.GetValue());
					View.SetValues(Sizes);
				}
			}
			if (TOptional<FNetVarRef> ServerSizesAgain = ServerDataRef.FindChild(FName("MaxTeamSizes"), false))
			{
				TNetVarMapView<float> View;
				View.Ref = MoveTemp(ServerSizesAgain.GetValue());
				View.SetValues(Sizes);
			}
		}
		ImGui::TableNextColumn(); // the "Delete" column stays empty
		ImGui::PopID();           // 0x14454c160
	}
	ImGui::EndTable(); // 0x1444c9260
}

// slot 119, 0x14543de80: the base EndPlay (ULuauBehavior 0x142f70c10 -> 0x1437c2a30), then KillTicketManager (vtable +0x690, slot 210).
void UTicketManagerSpawnerComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	KillTicketManager();
}


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// 0x1453BBE90[22284] (0x1CB0 bytes; reached through the lambda bound below: delegate instance vtable 0x148556C78[22284], Execute 0x14539f410[22284] is
// `jmp 0x1453BBE90[22284]` with the manager). Spawns AI controller + AI pawn pairs on the manager, runs ticket give/check/clear checks and logs
// a summary (LogTemp; original file A2\Private\GameModeComponents\TicketManagerSpawnerComponent.cpp). Name INFERRED.
bool UTicketManagerSpawnerComponent::RunTicketManagerTests(ATicketManager* Manager)
{
	int32 TestsPassed = 0;
	int32 TestsFailed = 0;
	const float StartTime = Manager->GetWorld()->TimeSeconds; // UWorld +0x6D0 (double), narrowed to float
	FActorSpawnParameters SpawnParams; // built and destroyed, never passed on (the spawns below use SpawnActorDeferred)
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	bool bAllPassed = true;

	int32 NumPlayers = 0;
	for (int32 MaxTeamSize : Manager->MaxTeamSizes)
	{
		NumPlayers += MaxTeamSize;
	}

	TArray<AVRAIController*> AIControllers;
	TArray<AVRPawn*> AIPawns;
	// MSVC evaluates the arguments right to left: the first GetActorRotation() call feeds Roll, the last one Pitch.
	const FTransform SpawnTransform(
		FRotator(Manager->GetActorRotation().Pitch + 180.0, Manager->GetActorRotation().Yaw, Manager->GetActorRotation().Roll + 180.0),
		Manager->GetActorLocation() + Manager->GetActorForwardVector() * 1000.0);

	for (int32 Index = 1; Index <= NumPlayers; ++Index)
	{
		AA2GameModeBase* GameMode = Manager->GetWorld()->GetAuthGameMode<AA2GameModeBase>(); // 0x1453EA580[22284]
		AVRAIController* Controller = Manager->GetWorld()->SpawnActorDeferred<AVRAIController>(GameMode->AIControllerClass, SpawnTransform, Manager,
			nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn); // 0x143aaa9a0
		AVRPawn* Pawn = Manager->GetWorld()->SpawnActorDeferred<AVRPawn>(GameMode->AIPlayerClass, SpawnTransform, Manager,
			nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
		// No null checks in shipping on Pawn or (for FinishSpawning) Controller.
		Pawn->bSkipNetVarsSubscriptions = true;                   // +0x1280
		Pawn->AutoPossessPlayer = EAutoReceiveInput::Disabled;   // word store +0x2A8 = 0
		Pawn->AutoPossessAI = EAutoPossessAI::Disabled;
		Pawn->PlayerIndex = GameMode->GetNextFreePlayerIndex(); // 0x145440ea0
		Pawn->OwningController = Controller;
		Controller->FinishSpawning(SpawnTransform);
		Pawn->FinishSpawning(SpawnTransform);
		if (Controller != nullptr)
		{
			AIControllers.Add(Controller);
			AIPawns.Add(Pawn);
			Controller->bRandomMovement = false; // word store +0x860 = 0
			Controller->bPatrolMovement = false;
			Controller->HomePos = Manager->GetActorLocation() + Manager->GetActorForwardVector() * 1000.0;
			Controller->Possess(Pawn); // 0x14381f5b0
			const bool bFirstHalf = (double)Index <= (double)NumPlayers * 0.5 || NumPlayers == 1;
			if (Manager->bUsingArenaSignUp)
			{
				if (bFirstHalf)
				{
					if (Manager->GiveTicket(Pawn, false))
					{
						Manager->CheckTicket(Pawn, 0, false, false);
					}
				}
				else
				{
					if (Manager->GiveTicket(Pawn, false))
					{
						Manager->CheckTicket(Pawn, 1, false, false);
					}
				}
			}
			else
			{
				Manager->GiveAndCheckTicket(Pawn, bFirstHalf ? 0 : 1, true, false);
			}
		}
	}

	if (AIPawns.Num() < NumPlayers)
	{
		UE_LOG(LogTemp, Warning, TEXT("- TicketManager Test Failed: Wrong # of Pawns in AIPawns"));
		++TestsFailed;
		bAllPassed = false;
	}
	int32 NumWithTicketAndTeam = 0;
	for (AVRPawn* AIPawn : AIPawns)
	{
		ITicketHolder* Holder = AIPawn; // null-checked upcast (+0x348)
		if (Holder->I_GetPawnCurrentTicket() != -1 && Holder->I_GetPawnTeamIndex() != -1) // interface slots 13 / 11
		{
			++NumWithTicketAndTeam;
		}
	}
	if (NumWithTicketAndTeam == NumPlayers)
	{
		++TestsPassed;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("- TicketManager Test Failed: PawnCurrentTicket == -1 or PawnTeamIndex == -1"));
		++TestsFailed;
		bAllPassed = false;
	}
	if (Manager->VerifiedTicketHolders.Num() >= NumPlayers)
	{
		++TestsPassed;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("- TicketManager Test Failed: Wrong # of Pawns in TicketHolders"));
		++TestsFailed;
		bAllPassed = false;
	}
	// Shipping walks TicketHolders copying each element (only the GC reachability barrier survives); no other effect.
	for (TScriptInterface<ITicketHolder> TicketHolder : Manager->TicketHolders)
	{
	}

	int32 NumOverflow = 0;
	for (int32 MaxTeamSize : Manager->MaxTeamSizes)
	{
		NumOverflow += MaxTeamSize;
	}
	TArray<AVRAIController*> OverflowAIControllers;
	TArray<ITicketHolder*> OverflowTicketHolders; // filled, never read
	int32 NumOverflowVerified = 0;
	for (int32 Index = 1; Index <= NumOverflow; ++Index)
	{
		AA2GameModeBase* GameMode = Manager->GetWorld()->GetAuthGameMode<AA2GameModeBase>();
		AVRAIController* Controller = Manager->GetWorld()->SpawnActorDeferred<AVRAIController>(GameMode->AIControllerClass, SpawnTransform, Manager,
			nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
		AVRPawn* Pawn = Manager->GetWorld()->SpawnActorDeferred<AVRPawn>(GameMode->AIPlayerClass, SpawnTransform, Manager,
			nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
		Pawn->bSkipNetVarsSubscriptions = true;
		Pawn->AutoPossessPlayer = EAutoReceiveInput::Disabled;
		Pawn->AutoPossessAI = EAutoPossessAI::Disabled;
		Pawn->PlayerIndex = GameMode->GetNextFreePlayerIndex();
		Pawn->OwningController = Controller;
		Controller->FinishSpawning(SpawnTransform);
		Pawn->FinishSpawning(SpawnTransform);
		if (Controller != nullptr)
		{
			OverflowAIControllers.Add(Controller);
			OverflowTicketHolders.Add(Pawn);
			Controller->bRandomMovement = false;
			Controller->bPatrolMovement = false;
			Controller->HomePos = Manager->GetActorLocation() + Manager->GetActorForwardVector() * 1000.0;
			Controller->Possess(Pawn);
			const bool bFirstHalf = (double)Index <= (double)NumOverflow * 0.5 || NumOverflow == 1;
			if (!Manager->bUsingArenaSignUp)
			{
				if (Manager->GiveAndCheckTicket(Pawn, bFirstHalf ? 0 : 1, true, false))
				{
					++NumOverflowVerified;
				}
			}
			else if (bFirstHalf)
			{
				if (Manager->GiveTicket(Pawn, false))
				{
					if (Manager->CheckTicket(Pawn, 0, false, false))
					{
						++NumOverflowVerified;
					}
				}
				else
				{
					UE_LOG(LogTemp, Warning, TEXT("- TicketManager Test Failed: This AIPlayer couldn't be added to TicketHolders"));
					++TestsFailed; // bAllPassed is left as is here
				}
			}
			else
			{
				if (Manager->GiveTicket(Pawn, false))
				{
					if (Manager->CheckTicket(Pawn, 1, false, false))
					{
						++NumOverflowVerified;
					}
				}
				else
				{
					UE_LOG(LogTemp, Warning, TEXT("- TicketManager Test Failed: This AIPlayer couldn't be added to TicketHolders"));
					++TestsFailed;
				}
			}
		}
	}
	if (NumOverflowVerified > 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("- TicketManager Test Failed: 1 or more OverflowAIControllers were Verified"));
		++TestsFailed;
	}

	if (Manager->TicketHolders.Num() == NumPlayers + NumOverflow)
	{
		++TestsPassed;
	}
	else if (!Manager->bUsingArenaSignUp)
	{
		if (Manager->TicketHolders.Num() == NumPlayers)
		{
			++TestsPassed;
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("- TicketManager Test Failed: Overflow AIs were able to enter queue in non-queueable arena"));
			++TestsFailed;
		}
	}

	for (AVRAIController* Controller : AIControllers)
	{
		Manager->HandleClearTeam(Cast<AVRPawn>(Controller->GetPawn()), true, false, false, true); // Pawn +0x2D8
	}

	if (Manager->bUsingArenaSignUp)
	{
		int32 NumNotVerified = 0;
		for (int32 Index = 1; Index <= OverflowAIControllers.Num(); ++Index)
		{
			AVRPawn* Pawn = Cast<AVRPawn>(OverflowAIControllers[Index - 1]->GetPawn());
			const int32 TeamIndex = ((double)Index <= (double)OverflowAIControllers.Num() * 0.5 || OverflowAIControllers.Num() == 1) ? 0 : 1;
			if (!Manager->CheckTicket(Pawn, TeamIndex, false, false))
			{
				++NumNotVerified;
			}
		}
		if (NumNotVerified > 0)
		{
			UE_LOG(LogTemp, Warning, TEXT("- Ticket Manager Test Failed: Overflow AIs did not get verified after arena was emptied"));
			++TestsFailed;
		}
		else
		{
			++TestsPassed;
		}
	}
	else
	{
		int32 NumNotGiven = 0;
		if (Manager->VerifiedTicketHolders.Num() > 0)
		{
			UE_LOG(LogTemp, Warning, TEXT("- Ticket Manager Test Failed: VerifiedTicketHolders is not empty after removing all AIControllers"));
			++TestsFailed;
		}
		for (int32 Index = 1; Index <= OverflowAIControllers.Num(); ++Index)
		{
			AVRPawn* Pawn = Cast<AVRPawn>(OverflowAIControllers[Index - 1]->GetPawn());
			// Shipping splits by NumOverflow here (not by OverflowAIControllers.Num() as in the arena branch).
			const int32 TeamIndex = ((double)Index <= (double)NumOverflow * 0.5 || NumOverflow == 1) ? 0 : 1;
			if (!Manager->GiveAndCheckTicket(Pawn, TeamIndex, true, false))
			{
				++NumNotGiven;
			}
		}
		if (NumNotGiven > 0)
		{
			UE_LOG(LogTemp, Warning, TEXT("- Ticket Manager Test Failed: Overflow AIs were not able to GiveAndCheck after arena was emptied"));
			++TestsFailed;
		}
		else
		{
			++TestsPassed;
		}
	}

	// Inlined twice in shipping: once here and once more at the start of the arena branch below (on the now empty arrays).
	auto DestroyTestActors = [&]()
	{
		for (AVRAIController* Controller : AIControllers)
		{
			AVRPawn* Pawn = Cast<AVRPawn>(Controller->GetPawn());
			Manager->HandleClearTeam(Pawn, true, false, false, true);
			Pawn->Destroy();       // no null check in shipping
			Controller->Destroy();
		}
		for (AVRAIController* Controller : OverflowAIControllers)
		{
			AVRPawn* Pawn = Cast<AVRPawn>(Controller->GetPawn());
			Manager->HandleClearTeam(Pawn, true, false, false, true);
			Pawn->Destroy();
			Controller->Destroy();
		}
		AIControllers.Empty();
		OverflowAIControllers.Empty();
		AIPawns.Empty();
		OverflowTicketHolders.Empty();
		Manager->UpdateTeamSizes(); // impl 0x1447dadd0
	};
	DestroyTestActors();

	if (Manager->bUsingArenaSignUp)
	{
		DestroyTestActors();
		const float Elapsed = (float)Manager->GetWorld()->TimeSeconds - StartTime;
		AModuleSlot* Slot = Cast<AModuleSlot>(Manager->GetOwner()); // dereferenced below without a null check
		if (bAllPassed)
		{
			UE_LOG(LogTemp, Warning, TEXT("- Ticket Manager Test Success! GamemodeSlotPath=%s | %d tests took %f seconds."), *Slot->DefaultGamemodePath, TestsPassed, Elapsed);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("- Ticket Manager Test Failed! GamemodeSlotPath=%s | %d tests took %f seconds."), *Slot->DefaultGamemodePath, TestsFailed + TestsPassed, Elapsed);
		}
	}
	else
	{
		const float Elapsed = (float)Manager->GetWorld()->TimeSeconds - StartTime;
		AModuleSlot* Slot = Cast<AModuleSlot>(Manager->GetOwner());
		if (bAllPassed)
		{
			UE_LOG(LogTemp, Display, TEXT(" Ticket Manager Test Success! GamemodeSlotPath=%s | %d tests took %f seconds."), *Slot->DefaultGamemodePath, TestsPassed, Elapsed);
		}
		else
		{
			UE_LOG(LogTemp, Display, TEXT(" Ticket Manager Test Failed! GamemodeSlotPath=%s | %d tests took %f seconds."), *Slot->DefaultGamemodePath, TestsFailed + TestsPassed, Elapsed);
		}
	}
	return bAllPassed;
}
#endif // CL 22284 reference (stubbed)
