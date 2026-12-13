// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1453b8c70): cited-game function CHANGED since CL 22284 (0x145361940); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453d3d30): owned function CHANGED since CL 22284 (0x14537e8f0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14538ef60); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454372b0): owned function CHANGED since CL 22284 (0x145395210); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145438160): cited-game function CHANGED since CL 22284 (0x145396360); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453979e0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14543dce0): owned function CHANGED since CL 22284 (0x14539ec60); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453af090); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453c0cd0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14545c0f0): cited-game function CHANGED since CL 22284 (0x1453cb5b0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Real: ctor 0x14542eb40 (FObjectInitializer forwarded, ictor 0x1453b26b0), UpdateColors 0x14545c0f0, OnDisplayChanged 0x1453af090[22284],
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
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
	Super::BeginPlay();
}
// slot 115, 0x14543dce0
void AWhitelistDisplay::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (AModuleSlot* Slot = Cast<AModuleSlot>(GetOwner()))
	{
		if (Slot->ModuleState && ModuleStateHandle.IsValid())
		{
			Slot->ModuleState->OnWhitelistChanged.Remove(ModuleStateHandle); // +0x748 (0x140ffde10)
			ModuleStateHandle.Reset();
		}
	}
	Super::EndPlay(EndPlayReason);
}
// 0x1453c0cd0[22284]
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

// native thunk 0x1453d3d30, impl 0x1453af090[22284]
void AWhitelistDisplay::OnDisplayChanged(bool bUseTeam0Whitelist, bool bUseTeam1Whitelist, const TArray<FString>& WhitelistStrings)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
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



#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// slot 114, 0x1454372b0
void AWhitelistDisplay::BeginPlay()
{
	Super::BeginPlay();
	AModuleSlot* Slot = Cast<AModuleSlot>(GetOwner());
	if (Slot == nullptr)
	{
		return; // shipping passes Slot without a null check
	}
	// 0x14475ff20: run now when the slot's module state exists, else when it arrives (lambda 0x1453979e0[22284] -> 0x14538ef60[22284])
	Slot->CallWhenModuleStateReady([this, Slot](UModuleState* State)
	{
		if (State == nullptr)
		{
			return;
		}
		ModuleStateHandle = State->OnWhitelistChanged.AddUObject(this, &AWhitelistDisplay::OnDisplayChanged); // +0x748
		UpdateColors();
		if (ATicketManager* Manager = Slot->TicketManager) // the whitelist state (manager +0x2D2 / +0x2D8)
		{
			OnDisplayChanged(Manager->bUseWhitelist, Manager->WhitelistStrings);
		}
		else
		{
			SetDisplayVisible(false);
		}
	});
}
// native thunk 0x1453d3d30, impl 0x1453af090[22284]
void AWhitelistDisplay::OnDisplayChanged(bool bUseTeam0Whitelist, bool bUseTeam1Whitelist, const TArray<FString>& WhitelistStrings)
{
	if (!bUseWhitelist)
	{
		SetDisplayVisible(false);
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

	if (Team1DisplayText)
	{
		if (Text0.IsEmpty())
		{
			Team1DisplayText->SetText(FText::FromString(FString("empty")));
		}
		else
		{
			Team1DisplayText->SetText(FText::FromString(Text0));
		}
	}
	if (Team0DisplayText)
	{
		if (Text1.IsEmpty())
		{
			Team0DisplayText->SetText(FText::FromString(FString("empty")));
		}
		else
		{
			Team0DisplayText->SetText(FText::FromString(Text1));
		}
	}
}
#endif // CL 22284 reference (stubbed)
