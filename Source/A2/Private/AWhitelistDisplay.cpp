// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1453b8c70): cited-game function CHANGED since CL 22284 (0x145361940); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145438160): cited-game function CHANGED since CL 22284 (0x145396360); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Real: ctor 0x14542eb40 (FObjectInitializer forwarded, ictor 0x1453b26b0), UpdateColors 0x14545c0f0, OnDisplayChanged 0x145447990,
// NOTE:   SetDisplayVisible 0x1453c0cd0[22284]; BeginPlay (slot 114, 0x1454372b0) and EndPlay (slot 115, 0x14543dce0) partly.
// NOTE:   Dtor 0x1453b8c70 compiler-generated. I-sides ILuauPlugin (+0x298, 0x1486539d8) and IImGuiDebuggable (+0x2A0): defaults only.
// NOTE: Findings: 0x140fd8380 = FString::ParseIntoArray, 0x143829eb0 = UTextRenderComponent::SetTextRenderColor; the Team1 text shows
// NOTE:   list [0] and Team0 shows list [1] (shipping order). Original source A2\Source\A2\Private\...\WhitelistDisplay.cpp.
#include "AWhitelistDisplay.h"
#include "A2LuauClasses.h"
#include "AModuleSlot.h"
#include "UModuleState.h"
#include "ATicketManager.h"
#include "UAxTextRenderComponent.h"
#include "Components/SceneComponent.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(AWhitelistDisplay, ImGuiRegistration) == 0x2B0, "AWhitelistDisplay IImGuiDebuggable +0x2A0: ImGuiRegistration +0x2B0");
static_assert(STRUCT_OFFSET(AWhitelistDisplay, LuauClassName) == 0x2C8, "AWhitelistDisplay::LuauClassName +0x2C8");
static_assert(STRUCT_OFFSET(AWhitelistDisplay, ModuleStateHandle) == 0x2D0, "AWhitelistDisplay::ModuleStateHandle +0x2D0");
static_assert(STRUCT_OFFSET(AWhitelistDisplay, RootScene) == 0x2E8, "AWhitelistDisplay::RootScene +0x2E8");
static_assert(STRUCT_OFFSET(AWhitelistDisplay, TicketManager) == 0x2F0, "AWhitelistDisplay::TicketManager +0x2F0");
static_assert(STRUCT_OFFSET(AWhitelistDisplay, Team0DisplayText) == 0x2F8, "AWhitelistDisplay::Team0DisplayText +0x2F8");
static_assert(STRUCT_OFFSET(AWhitelistDisplay, Team1DisplayText) == 0x300, "AWhitelistDisplay::Team1DisplayText +0x300");
static_assert(STRUCT_OFFSET(AWhitelistDisplay, WhitelistDisplay) == 0x308, "AWhitelistDisplay::WhitelistDisplay +0x308");
static_assert(STRUCT_OFFSET(AWhitelistDisplay, Unknown310) == 0x318, "AWhitelistDisplay::Unknown310 +0x318");
static_assert(STRUCT_OFFSET(AWhitelistDisplay, Unknown360) == 0x368, "AWhitelistDisplay::Unknown360 +0x368");
static_assert(STRUCT_OFFSET(AWhitelistDisplay, TeamIndex) == 0x370, "AWhitelistDisplay::TeamIndex +0x370");
static_assert(sizeof(AWhitelistDisplay) == 0x378, "AWhitelistDisplay shipping size 0x378");
#endif
// 0x14542eb40
AWhitelistDisplay::AWhitelistDisplay(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootScene->SetMobility(EComponentMobility::Movable);
	SetRootComponent(RootScene);

	Team0DisplayText = CreateDefaultSubobject<UAxTextRenderComponent>(TEXT("displayText"));
	Team0DisplayText->SetMobility(EComponentMobility::Movable);
	Team0DisplayText->SetupAttachment(RootScene);

	Team1DisplayText = CreateDefaultSubobject<UAxTextRenderComponent>(TEXT("display2Text"));
	Team1DisplayText->SetMobility(EComponentMobility::Movable);
	Team1DisplayText->SetupAttachment(RootScene);

	PrimaryActorTick.bCanEverTick = false;
}
// slot 114, 0x1454372b0
void AWhitelistDisplay::BeginPlay()
{
	Super::BeginPlay(); // 0x1434e8890
	AModuleSlot* Slot = Cast<AModuleSlot>(GetOwner()); // shipping uses the result unchecked
	// 0x14475ff20: run now when the slot's module state exists, else when it arrives (lambda 0x145439210 -> HandleModuleStateReady)
	Slot->CallWhenModuleStateReady([this](UModuleState* State)
	{
		HandleModuleStateReady(State);
	});
	if (Slot->TicketManager != nullptr) // slot +0x438
	{
		UpdateColors(); // 0x14545c0f0
		OnDisplayChanged(Slot->TicketManager->bUseTeam0Whitelist, Slot->TicketManager->bUseTeam1Whitelist, Slot->TicketManager->WhitelistStrings); // +0x2EB, +0x2EC, +0x2F0
	}
	else
	{
		SetDisplayVisible(false); // 0x145452310
	}
}
// slot 115, 0x14543dce0
void AWhitelistDisplay::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (AModuleSlot* Slot = Cast<AModuleSlot>(GetOwner()))
	{
		if (Slot->ModuleState && ModuleStateHandle.IsValid())
		{
			Slot->ModuleState->OnWhitelistChanged.Remove(ModuleStateHandle); // +0x820 (0x140ffde10)
			ModuleStateHandle.Reset();
		}
	}
	Super::EndPlay(EndPlayReason);
}
// CL 31419 0x145430620 (module-state-ready callback). Four weak lambdas on the state: whitelist -> OnDisplayChanged (+0x820, handle +0x2D0),
// team colours -> UpdateColors (+0x780, handle dropped), ticket manager spawned -> remember it + UpdateColors (+0x7C0, handle +0x2D8),
// ticket manager removed -> forget it (+0x7D8, handle +0x2E0). Delegate names INFERRED from their 22284 counterparts.
void AWhitelistDisplay::HandleModuleStateReady(UModuleState* State)
{
	ModuleStateHandle = State->OnWhitelistChanged.AddWeakLambda(this, [this](bool bUseTeam0Whitelist, bool bUseTeam1Whitelist, const TArray<FString>& WhitelistStrings)
	{
		OnDisplayChanged(bUseTeam0Whitelist, bUseTeam1Whitelist, WhitelistStrings); // Execute 0x14543dfe0
	});
	State->OnTeamColorsChanged.AddWeakLambda(this, [this](const TArray<FTeamColor>&)
	{
		UpdateColors(); // Execute 0x14543df40
	});
	TicketManagerSpawnedHandle = State->OnTicketManagerSpawned.AddWeakLambda(this, [this](ATicketManager* Manager)
	{
		TicketManager = Manager; // +0x2F0, Execute 0x14543dfa0
		UpdateColors();
	});
	TicketManagerRemovedHandle = State->OnTicketManagerRemoved.AddWeakLambda(this, [this]()
	{
		TicketManager = nullptr; // Execute 0x14543dfc0
	});
}
// 0x145452310
void AWhitelistDisplay::SetDisplayVisible(bool bVisible)
{
	if (RootScene)
	{
		RootScene->SetVisibility(bVisible, true);
		RootScene->SetHiddenInGame(!bVisible, true);
	}
	if (Team0DisplayText && Team1DisplayText)
	{
		Team0DisplayText->SetHiddenInGame(!bVisible, true);
		Team1DisplayText->SetHiddenInGame(!bVisible, true);
	}
}
// native thunk 0x1453d38f0, impl 0x145438160
void AWhitelistDisplay::BindLuauClasses(ULuauVM* luauVM)
{
	// _G.whitelistDisplay with "getWhitelistDisplay" returning the instance (shipping closures over the class table)
	A2LuauClasses::ClassWithInstanceGetter(luauVM, "whitelistDisplay", "getWhitelistDisplay", AWhitelistDisplay::StaticClass());
}

// native thunk 0x1453d3d30, impl 0x145447990
void AWhitelistDisplay::OnDisplayChanged(bool bUseTeam0Whitelist, bool bUseTeam1Whitelist, const TArray<FString>& WhitelistStrings)
{
	// CL 31419 (impl 0x145447990): per-team whitelist flags; hidden only when neither team uses one
	if (!bUseTeam0Whitelist && !bUseTeam1Whitelist)
	{
		SetDisplayVisible(false); // 0x145452310
		return;
	}
	if (!RootScene->IsVisible())
	{
		SetDisplayVisible(true);
	}

	TArray<FString> List0;
	TArray<FString> List1;
	FString Text0;
	FString Text1;
	WhitelistStrings[0].ParseIntoArray(List0, TEXT(","), true);
	WhitelistStrings[1].ParseIntoArray(List1, TEXT(","), true);
	for (const FString& Entry : List0)
	{
		FString Name = Entry;
		if (Name.Len() > 14)
		{
			Name = Name.Left(12) + FString("...");
		}
		Text0 += Name + FString(TEXT("\n"));
	}
	for (const FString& Entry : List1)
	{
		FString Name = Entry;
		if (Name.Len() > 14)
		{
			Name = Name.Left(12) + FString("...");
		}
		Text1 += Name + FString(TEXT("\n"));
	}

	if (Team1DisplayText) // +0x300
	{
		if (!bUseTeam0Whitelist)
		{
			Team1DisplayText->SetText(FText::FromString(FString("Anybody!"))); // 0x14865a928
		}
		else if (Text0.IsEmpty())
		{
			Team1DisplayText->SetText(FText::FromString(FString("empty")));
		}
		else
		{
			Team1DisplayText->SetText(FText::FromString(Text0));
		}
	}
	if (Team0DisplayText) // +0x2F8
	{
		if (!bUseTeam1Whitelist)
		{
			Team0DisplayText->SetText(FText::FromString(FString("Anybody!")));
		}
		else if (Text1.IsEmpty())
		{
			Team0DisplayText->SetText(FText::FromString(FString("empty")));
		}
		else
		{
			Team0DisplayText->SetText(FText::FromString(Text1));
		}
	}
}

// native thunk 0x1453d4520, impl 0x14545c0f0
void AWhitelistDisplay::UpdateColors() const
{
	if (TicketManager)
	{
		if (Team1DisplayText)
		{
			Team1DisplayText->SetTextRenderColor(TicketManager->TeamColors[0].Primary); // 0x143829eb0
		}
		if (Team0DisplayText)
		{
			Team0DisplayText->SetTextRenderColor(TicketManager->TeamColors[1].Primary);
		}
	}
}
