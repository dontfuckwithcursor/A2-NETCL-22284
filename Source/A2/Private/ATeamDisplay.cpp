// @wip (CL 31419 delta)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145349920); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14542e720): owned function CHANGED since CL 22284 (0x14538a0d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14538dfd0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14538eac0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145395180); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453979d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x14539eb80); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14539f120); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14539f340); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14545bb10): cited-game function CHANGED since CL 22284 (0x1453caf60); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: (mc #55) NOT complete (see "left"), so no @reconstructed marker (the earlier one was premature).
// NOTE: done: ctor (0x14542e720), BeginPlay (slot 114, 0x145395180[22284]) with its ModuleState-ready lambda (invoker 0x1453979D0[22284] -> body
// NOTE:   0x14538eac0[22284]; the earlier "0x1453ef1f0" was 0x10 low, the old selector-base bug), EndPlay (slot 115, 0x14539eb80[22284]; shipping does NOT
// NOTE:   call AActor::EndPlay), non-reflected layout (asserted below).
// NOTE: ctor FIX: the subobject names are the ANSI literals "objectPrefabComponent" / "displayText" / "teamName" (FName_Ansi; they match the
// NOTE:   cooked BP_TeamDisplay CDO subobjects in cdo_subobjects.json). The old "teamDisplay" / "teamNameText" were wrong ("teamDisplay" is
// NOTE:   the LuauClassName literal stored at +0x2C0).
// NOTE: Lambda Execute bodies: ModuleState +0x760 -> 0x14538dfd0[22284] (instance vtable 0x1485572B0[22284]); +0x6B8 and +0x6E8 share the ICF'd
// NOTE:   instance vtable 0x148557318[22284] whose Execute 0x14539f120[22284] is `UpdateColors impl 0x14545bb10`; +0x700 -> 0x14539f340[22284] (TicketManager = null).
#include "ATeamDisplay.h"
#include "A2LuauClasses.h"
#include "AModuleSlot.h"
#include "AAxGameState.h"
#include "UExclusionVolumeManagerComponent.h"
#include "UModuleState.h"
#include "UPrefabComponent.h"
#include "UAxTextRenderComponent.h"
#include "ATicketManager.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(ATeamDisplay, LuauClassName) == 0x2D0, "ATeamDisplay::LuauClassName +0x2D0");
static_assert(STRUCT_OFFSET(ATeamDisplay, TeamDisplayStringsChangedHandle) == 0x2D8, "ATeamDisplay +0x2D8 (EndPlay 0x14539eb80[22284])");
static_assert(STRUCT_OFFSET(ATeamDisplay, TicketManagerSpawnedHandle) == 0x2E0, "ATeamDisplay +0x2E0 (EndPlay 0x14539eb80[22284])");
static_assert(STRUCT_OFFSET(ATeamDisplay, TicketManagerRemovedHandle) == 0x2E8, "ATeamDisplay +0x2E8 (EndPlay 0x14539eb80[22284])");
static_assert(STRUCT_OFFSET(ATeamDisplay, ObjectPrefabComp) == 0x2F0, "ATeamDisplay::ObjectPrefabComp 0x2F0");
static_assert(STRUCT_OFFSET(ATeamDisplay, Unknown2E8) == 0x2F8, "ATeamDisplay +0x2F8");
static_assert(STRUCT_OFFSET(ATeamDisplay, TicketManager) == 0x308, "ATeamDisplay::TicketManager 0x308");
static_assert(STRUCT_OFFSET(ATeamDisplay, DisplayText) == 0x310, "ATeamDisplay::DisplayText 0x310");
static_assert(STRUCT_OFFSET(ATeamDisplay, TeamNameText) == 0x318, "ATeamDisplay::TeamNameText 0x318");
static_assert(STRUCT_OFFSET(ATeamDisplay, TeamDisplay) == 0x320, "ATeamDisplay::TeamDisplay 0x320");
static_assert(STRUCT_OFFSET(ATeamDisplay, Unknown318) == 0x328, "ATeamDisplay +0x328");
static_assert(STRUCT_OFFSET(ATeamDisplay, Unknown320) == 0x330, "ATeamDisplay +0x330 TSet");
static_assert(STRUCT_OFFSET(ATeamDisplay, Unknown370) == 0x380, "ATeamDisplay +0x380");
static_assert(STRUCT_OFFSET(ATeamDisplay, TeamIndex) == 0x388, "ATeamDisplay::TeamIndex 0x388");
static_assert(sizeof(ATeamDisplay) == 0x390, "ATeamDisplay shipping size 0x390");
#endif
// 0x14542e720 (FObjectInitializer forwarded). Member init: LuauClassName "teamDisplay", +0x2C8..+0x2D8 / +0x2E8 / +0x2F0 / +0x318 zeroed,
// default TSet at +0x320, +0x370 = 0. SetMobility is vtable +0x5A8 with 0 (Static).
ATeamDisplay::ATeamDisplay(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	ObjectPrefabComp = CreateDefaultSubobject<UPrefabComponent>("objectPrefabComponent");
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): SetRootComponent(ObjectPrefabComp);
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): ObjectPrefabComp->SetMobility(EComponentMobility::Static);

	DisplayText = CreateDefaultSubobject<UAxTextRenderComponent>("displayText");
	DisplayText->SetMobility(EComponentMobility::Static);
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): DisplayText->SetupAttachment(ObjectPrefabComp);

	TeamNameText = CreateDefaultSubobject<UAxTextRenderComponent>("teamName");
	TeamNameText->SetMobility(EComponentMobility::Static);
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): TeamNameText->SetupAttachment(ObjectPrefabComp);

	PrimaryActorTick.bCanEverTick = false; // byte +0x3A &= ~2
}
// slot 114, 0x145437130 (CL 31419): Setup runs once the world is ready (AAxGameState::OnGameWorldReady).
void ATeamDisplay::BeginPlay()
{
	Super::BeginPlay(); // 0x1434e8890
	AAxGameState* GameState = Cast<AAxGameState>(GetWorld()->GetGameState()); // +0x160
	if (GameState != nullptr && GameState->ExclusionVolumeManagerComponent != nullptr && !GameState->ExclusionVolumeManagerComponent->bIsWorldReady) // +0x368, +0xB9
	{
		GameState->OnGameWorldReady.AddDynamic(this, &ATeamDisplay::Setup); // +0x300
		return;
	}
	Setup(); // tail jmp 0x145452e70
}
// slot 115, 0x14543da50 (CL 31419). Shipping returns without calling AActor::EndPlay.
void ATeamDisplay::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (AModuleSlot* Slot = Cast<AModuleSlot>(GetAttachParentActor())) // 0x1434f69a0
	{
		if (Slot->ModuleState != nullptr) // +0x318, re-read for every removal
		{
			if (TeamDisplayStringsChangedHandle.IsValid())
			{
				Slot->ModuleState->OnTeamDisplayStringsChanged.Remove(TeamDisplayStringsChangedHandle); // +0x838, 0x140ffde10
				TeamDisplayStringsChangedHandle.Reset();
			}
			if (TicketManagerSpawnedHandle.IsValid())
			{
				Slot->ModuleState->OnTicketManagerSpawned.Remove(TicketManagerSpawnedHandle); // +0x7C0
				TicketManagerSpawnedHandle.Reset();
			}
			if (TicketManagerRemovedHandle.IsValid())
			{
				Slot->ModuleState->OnTicketManagerRemoved.Remove(TicketManagerRemovedHandle); // +0x7D8
				TicketManagerRemovedHandle.Reset();
			}
		}
	}
	if (AAxGameState* GameState = Cast<AAxGameState>(GetWorld()->GetGameState()))
	{
		if (GameState->OnGameWorldReady.IsAlreadyBound(this, &ATeamDisplay::Setup))
		{
			GameState->OnGameWorldReady.RemoveDynamic(this, &ATeamDisplay::Setup);
		}
	}
}
// native thunk 0x1453a73a0
void ATeamDisplay::BindLuauClasses(ULuauVM* luauVM)
{
	// _G.teamDisplay with "getTeamDisplay" returning the instance (shipping closures over the class table)
	A2LuauClasses::ClassWithInstanceGetter(luauVM, "teamDisplay", "getTeamDisplay", ATeamDisplay::StaticClass());
}

// native thunk 0x1453af790
void ATeamDisplay::Setup()
{
	// impl 0x145452e70 (CL 31419)
	if (!bIsSetUp) // +0x2D0
	{
		bIsSetUp = true;
		AModuleSlot* Slot = Cast<AModuleSlot>(GetAttachParentActor()); // 0x1434f69a0
		// TFunction functor vtable 0x1473e9738, invoker 0x145439230 -> body 0x1454309a0 (captures this). No slot null check.
		Slot->CallWhenModuleStateReady([this](UModuleState* State) // 0x14475ff20
		{
			// State +0x838; handle -> +0x2D8
			TeamDisplayStringsChangedHandle = State->OnTeamDisplayStringsChanged.AddLambda([this](const TArray<FString>& TeamDisplayStrings)
			{
				GetWorld(); // result unused in shipping
				if (TeamIndex >= 0 && TeamIndex < TeamDisplayStrings.Num()) // TeamIndex +0x388
				{
					const FString DisplayString = TeamDisplayStrings[TeamIndex];
					if (DisplayText != nullptr) // +0x310
					{
						DisplayText->SetText(FText::FromString(DisplayString));
					}
				}
				UpdateColors();
			});
			// the strings the state already holds (+0x270)
			if (State != nullptr && TeamIndex >= 0 && TeamIndex < State->TeamDisplayStringValues.Num())
			{
				if (DisplayText != nullptr)
				{
					DisplayText->SetText(FText::FromString(State->TeamDisplayStringValues[TeamIndex])); // 0x141060460, 0x14381d5f0
				}
			}
			// State +0x780: the returned handle is discarded in shipping (never removed)
			State->OnTeamColorsChanged.AddLambda([this](const TArray<FTeamColor>& TeamColors)
			{
				UpdateColors();
			});
			// State +0x7C0; handle -> +0x2E0
			TicketManagerSpawnedHandle = State->OnTicketManagerSpawned.AddLambda([this](ATicketManager* Manager)
			{
				UpdateColors();
			});
			// State +0x7D8; handle -> +0x2E8
			TicketManagerRemovedHandle = State->OnTicketManagerRemoved.AddLambda([this]()
			{
				TicketManager = nullptr;
			});
		});
	}
	UpdateColors(); // 0x14545bb10
}

// native thunk 0x1453b0a00, impl 0x14545bb10
void ATeamDisplay::UpdateColors()
{
	AModuleSlot* Slot = Cast<AModuleSlot>(GetOwner()); // 0x1455645b0[22284]
	if (Slot == nullptr || Slot->TicketManager == nullptr || Slot->ModuleState == nullptr || Slot->ModuleState->ConfigRef.Holder == nullptr)
	{
		return;
	}
	TicketManager = Slot->TicketManager; // +0x2F8 = slot +0x438
	if (TeamIndex < 0 || TeamIndex >= TicketManager->TeamColors.Num()) // +0x378
	{
		return;
	}
	if (DisplayText != nullptr && TeamNameText != nullptr)
	{
		const FTeamColor Color = TicketManager->TeamColors[TeamIndex]; // 28-byte element
		DisplayText->SetTextRenderColor(Color.Primary);
		TeamNameText->SetTextRenderColor(Color.Primary);
		const TCHAR* Suffix = TeamIndex != 0 ? TEXT(" (Away)") : TEXT(" (Home)");
		// the gamemode config's "Team0Name" / "Team1Name" (module state +0xE8)
		FString ConfigName;
		if (TOptional<FNetVarRef> NameRef = Slot->ModuleState->ConfigRef.FindLeaf(FName(TeamIndex == 1 ? TEXT("Team1Name") : TEXT("Team0Name")), false))
		{
			const FNetVarRef& Ref = NameRef.GetValue();
			const FNetworkedVariable* Node = (Ref.Id.Local.PoolSelect == 0 ? Ref.Id.StoreData->Records0 : Ref.Id.StoreData->Records1).GetData()[Ref.Id.Local.Index]->Node;
			if (Node != nullptr && Node->Type == GNetVarTypeId_String)
			{
				ConfigName = static_cast<const FNetworkedString*>(Node)->Value;
			}
		}
		if (!ConfigName.IsEmpty())
		{
			TeamNameText->SetText(FText::FromString(ConfigName + Suffix)); // 0x145923cb0
		}
		else if (Color.TeamName == FName("NoPreference"))
		{
			TeamNameText->SetText(FText::FromString(TeamIndex != 0 ? TEXT("Away Team") : TEXT("Home Team")));
		}
		else
		{
			TeamNameText->SetText(FText::FromString(Color.TeamName.ToString() + Suffix));
		}
	}
	TicketManager->TeamDisplays.AddUnique(this); // manager +0x3B0
}



