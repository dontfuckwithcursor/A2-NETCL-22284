// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1446cca10): cited-game function CHANGED since CL 22284 (0x144651ef0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446ebe30): cited-game function CHANGED since CL 22284 (0x1446720f0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446f1700): cited-game function CHANGED since CL 22284 (0x144675a60); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14469e000); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447246a0): owned function CHANGED since CL 22284 (0x14469ef40); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446b2f20); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144747040): owned function CHANGED since CL 22284 (0x1446be8f0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14474c930): cited-game function CHANGED since CL 22284 (0x1446c4be0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446d2a90); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446d2ab0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446d2f00); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446d3c40); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14475bd80): cited-game function CHANGED since CL 22284 (0x1446d9290); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446ee2e0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447d0740): cited-game function CHANGED since CL 22284 (0x144728b00); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: done: ctor 0x144747040 (mc #37), GetLifetimeReplicatedProps, GenerateUniqueSlotID, HandleLoadingGamemode, LuauGetTransform,
// NOTE:   UpdateSlotIDFromPosition.
// NOTE: PushNetVars 0x144773dc0 (CommitRef of the gamemode entry) and the BeginPlay +0x303 term are done.
// NOTE: (mc helper #49) real: BeginPlay 0x144752730 (drains PendingModuleStateCallbacks, binds the three UModuleState native delegates;
// NOTE:   handles at +0x2E0/+0x2E8/+0x2F0 now declared, which also fixes the 0x18-byte gap before bShouldLoadOnStart). Left: the
// NOTE:   USandboxEngine +0x303 term in BeginPlay's load test, EndPlay slot 115 0x144758050 (not declared; presumably removes the handles).
// NOTE: ctor (ictor 0x14471ebf0 tail-jumps to 0x144747040; AActor::AActor() 0x1434e0cc0 = default ctor). Shipping creates ONLY
// NOTE:   "DefaultSceneRoot" (Root, Static, root component) and "Module Bounds" (Bounds, Static, attached to Root, NoCollision,
// NOTE:   FColor::Green, LineThickness 30). GameStateManagerComponent/GameSoundManagerComponent are NOT created in the ctor.
// NOTE:   Subobject names are ANSI literals (FName ctor 0x141149d20). LuauTransform/arrays/TSet are default-constructed only.
// NOTE: finding: GeneratedSlotID = "<Prefix>_<abs(GetTypeHash(floored actor location))>", so slot IDs are stable per placement.
// NOTE: finding: LuauGetTransform returns the actor (root component) transform, not the LuauTransform member.
#include "AModuleSlot.h"
#include "Net/UnrealNetwork.h"
#include "Misc/Crc.h"
#include "Engine/World.h"
#include "UGamemodesManager.h"
#include "ULoadedGameMode.h"
#include "Components/SceneComponent.h"
#include "Components/BoxComponent.h"
#include "UModuleState.h"
#include "ATicketManager.h"
#include "UPrefabComponent.h"
#include "USandboxEngine.h"
#include "UNetVarsManager.h"
#include "UNetVarSystem.h"

// shipping file-static TOptional<FString>: value 0x149691fe8, bIsSet 0x149691ff8 (destroyed by the atexit stub 0x1472B1340[22284] with three
// sibling optionals at 0x149C09A60[22284]..0x149C09AC0[22284]). Only reader: BeginPlay 0x144752730; no writer found in the binary. Name INFERRED.
static TOptional<FString> GModuleSlotNoUnitTestsSlotID;

// slot 114, 0x144752730
void AModuleSlot::BeginPlay()
{
	if (SlotID.Contains(FString("Full"))) // ANSI literal; Find 0x140fd5060 (IgnoreCase, FromStart)
	{
		bAllObjectsVisibleAtAllTimes = true; // +0x2FC
	}
	ModuleState = NewObject<UModuleState>(this); // 0x14473d230
	for (TFunction<void(UModuleState*)> Callback : PendingModuleStateCallbacks) // copy, invoke, destroy
	{
		Callback(ModuleState);
	}
	PendingModuleStateCallbacks.Empty();
	if (GModuleSlotNoUnitTestsSlotID.IsSet() && GModuleSlotNoUnitTestsSlotID.GetValue() == SlotID) // Equals(IgnoreCase), 0x141004a60
	{
		bShouldRunUnitTests = false; // +0x2FB
	}
	Super::BeginPlay();
	// 0x1446cbeee[22284]..0x1446cbf2f[22284]: bShouldLoadOnStart (+0x2F8), else (after a discarded GetWorld() call) the engine's +0x303 byte, else its
	// bLocalSpectatorMode (+0x305); each engine read re-fetches GetWorld()->GetSubsystem<USandboxEngine>() (0x1446B2F20[22284]).
	if (bShouldLoadOnStart || (GetWorld(), GetWorld()->GetSubsystem<USandboxEngine>()->bUnknown303)
		|| GetWorld()->GetSubsystem<USandboxEngine>()->bLocalSpectatorMode)
	{
		bHasModuleSlotLoadedYetOnClient = true; // +0x2F9
		GetWorld()->GetSubsystem<UGamemodesManager>()->AddSlot(this); // 0x14473bb80
	}
	// Inlined CallWhenModuleStateReady 0x14475ff20; lambda functor vtable 0x1473e9738, invoker 0x144753160 -> body 0x14474c930.
	CallWhenModuleStateReady([this](UModuleState* State)
	{
		// instance vtable 0x14804F7D0[22284], Execute 0x1446d2a90[22284] -> UHT event caller 0x14469E000[22284]
		TeamColorsChangedHandle = State->OnTeamColorsChanged.AddLambda([this](const TArray<FTeamColor>& Colors) // State +0x6B8[22284] (CL 31419 +0x780, lambda body 0x14474c930)
		{
			OnTeamColorsChangedModuleSlotEvent(Colors);
		});
		// instance vtable 0x14804F838[22284], Execute 0x1446d2ab0[22284]
		TicketManagerSpawnedHandle = State->OnTicketManagerSpawned.AddLambda([this](ATicketManager* Manager) // State +0x6E8
		{
			TicketManager = Manager;
			TicketManager->OnRep_TeamColors(); // 0x1447d0740, re-read from +0x438, no null check
		});
		// instance vtable 0x14804F8A0[22284], Execute 0x1446d2f00[22284]
		TicketManagerRemovedHandle = State->OnTicketManagerRemoved.AddLambda([this]() // State +0x700
		{
			TicketManager = nullptr;
		});
	});
	if (TicketManager != nullptr) // +0x438
	{
		TicketManager->OnRep_TeamColors(); // 0x1447d0740
	}
}

// shipping 0x144747040 (default ctor: AActor::AActor() 0x1434e0cc0 fetches the initializer itself)
AModuleSlot::AModuleSlot()
{
	// member defaults, in store order
	bShouldUpdateBallIndicatorsWhenPlayerJoinsTeam = true; // +0x29C = 1
	bShouldLoadOnStart = true;                             // dword +0x2F8 = 0x01000001
	bHasModuleSlotLoadedYetOnClient = false;
	bUseRollbackNetcode = false;
	bShouldRunUnitTests = true;
	bAllObjectsVisibleAtAllTimes = true;                   // +0x2FC = 1
	SlotID = "";                                           // ANSI "" 0x1473e7c90 via FString(const ANSICHAR*) 0x140fcdf50
	VisibleName = "";                                      // same
	GeneratedSlotID = FName("");                           // FName(const ANSICHAR*) 0x141149d20, FNAME_Add
	IsLiveSubModuleSlot = false;                           // word +0x448 = 0
	IsADependency = false;

	PrimaryActorTick.bCanEverTick = false; // CL 31419 0x144747040: +0x3A &= ~2
	bReplicates = false;                  // +0x63 &= ~0x08

	Root = CreateDefaultSubobject<USceneComponent>("DefaultSceneRoot");
	Root->SetMobility(EComponentMobility::Static); // vslot 181
	SetRootComponent(Root);                        // 0x143510cc0
	RootComponent->SetMobility(EComponentMobility::Static);

	Bounds = CreateDefaultSubobject<UBoxComponent>("Module Bounds");
	Bounds->SetMobility(EComponentMobility::Static);
	Bounds->SetupAttachment(Root);                                // 0x1437e2330, socket NAME_None
	Bounds->SetCollisionEnabled(ECollisionEnabled::NoCollision);  // vslot 230
	Bounds->ShapeColor = FColor::Green;                           // +0x520 = dword 0x147408cfc (FColor statics table)
	Bounds->SetLineThickness(30.0f);                              // 0x1437dd610 (+0x534, then MarkRenderStateDirty)
}

// slot 62, 0x14475ec50. Slot 84 0x1447238a0 is the UHT-generated ValidateGeneratedRepEnums.
void AModuleSlot::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AModuleSlot, SlotID);
	DOREPLIFETIME(AModuleSlot, IsLiveSubModuleSlot);
	DOREPLIFETIME(AModuleSlot, IsADependency);
}

// native thunk 0x144723e40
// impl 0x14475bd80
void AModuleSlot::GenerateUniqueSlotID(FName SlotPrefix)
{
	const FVector Location = GetActorLocation();
	const FVector FlooredLocation(
		(double)FMath::FloorToInt(Location.X),
		(double)FMath::FloorToInt(Location.Y),
		(double)FMath::FloorToInt(Location.Z));
	// 0x1410fa570 = FCrc::MemCrc_DEPRECATED(ptr, 24) = GetTypeHash(FVector) (also used by UGamemodesManager's TMap<FVector,...>)
	const int32 Hash = FMath::Abs((int32)GetTypeHash(FlooredLocation));

	GeneratedSlotID = FName(*(SlotPrefix.ToString() + TEXT("_") + FString::FromInt(Hash)));
	SlotID = GeneratedSlotID.ToString();
}

// native thunk 0x144724650
// impl 0x144762530
void AModuleSlot::HandleLoadingGamemode()
{
	if (bHasModuleSlotLoadedYetOnClient)
	{
		return;
	}
	bHasModuleSlotLoadedYetOnClient = true;
	if (HasActorBegunPlay())
	{
		// sub_1446B2DA0(World) = GetSubsystem<UGamemodesManager> (confirmed with whichclass.py)
		GetWorld()->GetSubsystem<UGamemodesManager>()->AddSlot(this);
	}
	else
	{
		bShouldLoadOnStart = true;
	}
}

// native thunk 0x1447246a0 (impl inlined into thunk)
FTransform AModuleSlot::LuauGetTransform()
{
	return GetActorTransform();
}

// native thunk 0x1447247b0
// impl 0x144773dc0
void AModuleSlot::PushNetVars()
{
	// LoadedGameMode (+0x440) with a live entry ref (ULoadedGameMode::RootRef +0x218, holder +0x250): UNetVarsManager::Get(GetWorld())
	// (0x1446e0de0)->netVarSystem (+0x58, no null check)->CommitRef(copy of that ref) (0x1446ebe30; the copy registers 0x1446cca10 and is
	// released 0x1446f1700 afterwards). The same body as ULoadedGameMode::PushNetVars, but on the slot's world.
	if (LoadedGameMode != nullptr && LoadedGameMode->RootRef.Holder != nullptr)
	{
		UNetVarsManager::Get(GetWorld())->netVarSystem->CommitRef(FNetVarRef(LoadedGameMode->RootRef));
	}
}

// slot 115, 0x144758050
void AModuleSlot::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason); // 0x1434f09d0
	if (LoadedGameMode != nullptr) // +0x440
	{
		for (UPrefabComponent* Prefab : LoadedGameMode->loadedPrefabs) // +0x2E0
		{
			Prefab->ShutdownPrefab(); // 0x14477f6f0 (its state test and unbind step are inlined here)
		}
	}
	if (bHasModuleSlotLoadedYetOnClient) // +0x311
	{
		GetWorld()->GetSubsystem<UGamemodesManager>()->RemoveSlot(this); // 0x14473bb80, 0x144777950
	}
	TeamColorsChangedHandle.Reset();    // +0x308
	TicketManagerRemovedHandle.Reset(); // +0x300
	TicketManagerSpawnedHandle.Reset(); // +0x2F8
}

// (mc helper #45) 0x14475ff20 (callers: ATicketManager 0x1447c7530 and others). Name INFERRED. The queue is drained by BeginPlay
// 0x144752730 (BeginPlay above).
void AModuleSlot::CallWhenModuleStateReady(TFunction<void(UModuleState*)> Callback)
{
	if (ModuleState != nullptr)
	{
		Callback(ModuleState);
	}
	else
	{
		PendingModuleStateCallbacks.Add(Callback); // copy (CloneToEmptyStorage), not a move
	}
}

// native thunk 0x1447252f0
// impl 0x1447823d0
void AModuleSlot::UpdateSlotIDFromPosition()
{
	GenerateUniqueSlotID(FName(*SlotIDPrefix));
}

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
// CL 31419 values: reflection (OnBallSettingsChanged 0x2E8, bShouldLoadOnStart 0x310, ModuleState 0x318, LuauTransform 0x330, size 0x450),
// handles from 0x14474c930 / EndPlay 0x144758050, the queue from 0x14475ff20 (between ModuleState and LuauTransform).
static_assert(STRUCT_OFFSET(AModuleSlot, PendingModuleStateCallbacks) == 0x320, "AModuleSlot +0x320 queue (0x14475ff20)");
static_assert(STRUCT_OFFSET(AModuleSlot, TicketManagerSpawnedHandle) == 0x2F8 && STRUCT_OFFSET(AModuleSlot, TicketManagerRemovedHandle) == 0x300
	&& STRUCT_OFFSET(AModuleSlot, TeamColorsChangedHandle) == 0x308 && STRUCT_OFFSET(AModuleSlot, bShouldLoadOnStart) == 0x310
	&& STRUCT_OFFSET(AModuleSlot, ModuleState) == 0x318 && STRUCT_OFFSET(AModuleSlot, TicketManager) == 0x438 && sizeof(AModuleSlot) == 0x450,
	"AModuleSlot BeginPlay handles (0x14474c930)");
#endif

// CL 31419 0x144782150
void AModuleSlot::BroadcastBallSettings()
{
	if (ModuleState)
	{
		ModuleState->BroadcastBallSettings(); // 0x1447787b0 (tail jump)
	}
}
