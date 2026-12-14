#include "UArenaSettingsPanel.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "UGamemodesManager.h"
#include "AModuleSlot.h"
#include "UModuleState.h"
#include "UNetVarsManager.h"
#include "UNetVarSystem.h"
#include "NetVarSubscriptionRegistry.h"
#include "NetworkedVariable.h"
#include "NetVarStore.h"
#include "NetVarMapView.h"
#include "UA2Button.h"
#include "Components/CheckBox.h"
#include "Components/TextBlock.h"

// native thunk 0x1453575e0
// impl 0x14556edc0
void UArenaSettingsPanel::GetModuleSlot()
{
	if (ModuleSlot != nullptr) // +0x360
	{
		return;
	}
	UWorld* World = GetWorld(); // vtable +0x188
	if (World == nullptr)
	{
		return;
	}
	UGamemodesManager* Manager = World->GetSubsystem<UGamemodesManager>(); // world +0x838, 0x143f709c0
	if (Manager == nullptr)
	{
		return;
	}
	ModuleSlot = Manager->GetModuleSlotFromID(World, FString(SlotID)); // 0x14475fff0 (copy of +0x368)
	if (ModuleSlot == nullptr || ModuleSlot->ModuleState == nullptr) // +0x318
	{
		return;
	}
	ModuleSlot->ModuleState->OnMulticastConfigChanged.AddDynamic(this, &UArenaSettingsPanel::UpdateSettings); // +0x80, "&UArenaSettingsPanel::UpdateSettings"
	// 0x14555bcf0: bool value subscription on config.allowArenaSettingsPanel (FNames 0x149d70ad8 / 0x149d71118), debug name
	// "UArenaSettingsPanel::ToggleArenaSettings"; the handle is moved into +0x378.
	UNetVarSystem* NetVarSystem = UNetVarsManager::Get(World)->netVarSystem;
	static const FName NAME_Config(TEXT("config"));
	static const FName NAME_AllowArenaSettingsPanel(TEXT("allowArenaSettingsPanel"));
	const FNetVarRef Leaf = FNetVarRef::FindOrAddLeaf<FNetworkedBool>(FNetVarRef::FindOrAddObject(NetVarSystem->GetRootRef(), NAME_Config), NAME_AllowArenaSettingsPanel);
	AllowArenaSettingsPanelSubscription = NetVarSystem->SubscriptionManager->SubscribeValue<FNetworkedBool, bool>(Leaf, this, GNetVarTypeId_Bool,
		[this](const bool& bAllowed) { ToggleArenaSettings(bAllowed); });
}

// 0x1455949c0
void UArenaSettingsPanel::ToggleArenaSettings(const bool& bAllowed)
{
	OnArenaSettingsChanged.Broadcast(bAllowed); // +0x2E0, 0x144723390
}

// native thunk 0x145357d00
void UArenaSettingsPanel::ModifyAwayTeamSize(int32 Change)
{

	// impl 0x145571f20
	AwayTeamSize = ((Change - 1 + AwayTeamSize) % 75 + 75) % 75 + 1; // wraps in [1, 75]
	ScheduleSendChanges(); // 0x14558f360
}

// native thunk 0x145357d90
void UArenaSettingsPanel::ModifyBestOfRounds(int32 Amount)
{

	// impl 0x145571f80
	BestOfRounds = FMath::Max(FMath::Min(Amount, 7), 1); // +0x358
	if (BestOfRounds > 1)
	{
		bUsesBestOf = true; // +0x35F
	}
	ScheduleSendChanges(); // 0x14558f360
}

// native thunk 0x145357e20
// impl 0x140faad80 is the shared empty function (bUseClosedTeamVOIP is not written here)
void UArenaSettingsPanel::ModifyClosedTeamVOIP(bool State)
{
}

// native thunk 0x145357eb0
void UArenaSettingsPanel::ModifyGameTimeMinutes(int32 Minutes)
{

	// impl 0x145571fb0
	GameTimeMinutes = ((Minutes + GameTimeMinutes) % 61 + 61) % 61; // wraps in [0, 60]
	ScheduleSendChanges(); // 0x14558f360
}

// native thunk 0x145357f40
void UArenaSettingsPanel::ModifyGameTimeSeconds(int32 Seconds)
{

	// impl 0x145572010
	GameTimeSeconds = ((Seconds + GameTimeSeconds) % 61 + 61) % 61;
	ScheduleSendChanges(); // 0x14558f360
}

// native thunk 0x145357fd0
void UArenaSettingsPanel::ModifyHomeTeamSize(int32 Change)
{

	// impl 0x145572070
	HomeTeamSize = ((Change - 1 + HomeTeamSize) % 75 + 75) % 75 + 1;
	ScheduleSendChanges(); // 0x14558f360
}

// native thunk 0x145358060
void UArenaSettingsPanel::ModifyLosingTeamEjected(bool State)
{

	// impl 0x1455720d0
	bLosingTeamEjected = State;
	ScheduleSendChanges(); // 0x14558f360
}

// native thunk 0x1453580f0
void UArenaSettingsPanel::ModifyShuffleAfterRound(bool State)
{

	// impl 0x1455720e0
	bTeamsShuffleAfterRound = State;
	ScheduleSendChanges(); // 0x14558f360
}

// native thunk 0x145358cc0
// The leaf value is read straight from the linked node (records table by pool select), without the pending-replacement check of
// NetVarGetNumber / NetVarGetBool.
static FNetworkedVariable* ArenaSettingsLinkedNode(const FNetVarRef& Ref)
{
	const TArray<FNetVarRecord*>& Records = Ref.Id.Local.PoolSelect != 0 ? Ref.Id.StoreData->Records1 : Ref.Id.StoreData->Records0;
	return Records.GetData()[Ref.Id.Local.Index]->Node;
}

static FName ArenaSettingsTeamKey(int32 Team)
{
	const FString Text = FString::FromInt(Team); // 0x140fd14e0
	return FName(Text.Len(), *Text); // 0x141149ae0 (FNAME_Add)
}

// impl 0x145597cc0
void UArenaSettingsPanel::UpdateSettings()
{
	if (ModuleSlot == nullptr) // +0x360
	{
		GetModuleSlot(); // 0x14556edc0
		if (ModuleSlot == nullptr)
		{
			return;
		}
	}
	UModuleState* State = ModuleSlot->ModuleState; // +0x318
	if (State == nullptr)
	{
		return;
	}
	const FNetVarRef& Config = State->ConfigRef; // +0xE8
	TOptional<FNetVarRef> Settings = Config.FindLeaf(FName(TEXT("TicketManagerSettings"))); // 0x1446b9ff0
	if (Settings.IsSet())
	{
		TOptional<FNetVarRef> MaxTeamSizes = Settings.GetValue().FindLeaf(FName(TEXT("MaxTeamSizes")));
		if (MaxTeamSizes.IsSet())
		{
			TNetVarMapView<float> View; // 0x14471f050
			View.Ref = MoveTemp(MaxTeamSizes.GetValue()); // 0x145560550
			TMap<FName, float> Values = View.GetValues(); // 0x14475fd80
			HomeTeamSize = (int32)Values.FindChecked(ArenaSettingsTeamKey(0)); // +0x348 (shipping does not check the lookup)
			HomeTeamSizeVal->SetText(FText::FromString(FString::FromInt((int32)Values.FindChecked(ArenaSettingsTeamKey(0))))); // +0x2F8, vtable +0x360
			AwayTeamSize = (int32)Values.FindChecked(ArenaSettingsTeamKey(1)); // +0x34C
			AwayTeamSizeVal->SetText(FText::FromString(FString::FromInt((int32)Values.FindChecked(ArenaSettingsTeamKey(1))))); // +0x300
		}
	}
	TOptional<FNetVarRef> MatchLength = Config.FindChild(FName(TEXT("matchLengthSeconds"))); // 0x1446b9b90
	if (MatchLength.IsSet())
	{
		const int32 TotalSeconds = (int32)static_cast<FNetworkedNumber*>(ArenaSettingsLinkedNode(MatchLength.GetValue()))->Value;
		GameTimeMinutes = TotalSeconds / 60;                      // +0x350
		GameTimeSeconds = TotalSeconds - GameTimeMinutes * 60;    // +0x354
		MinutesText->SetText(FText::FromString(FString::FromInt(GameTimeMinutes))); // +0x308
		SecondsText->SetText(FText::FromString(FString::FromInt(GameTimeSeconds))); // +0x310
	}
	TOptional<FNetVarRef> Rounds = Config.FindChild(FName(TEXT("RoundsPerMatch")));
	if (Rounds.IsSet())
	{
		BestOfRounds = (int32)static_cast<FNetworkedNumber*>(ArenaSettingsLinkedNode(Rounds.GetValue()))->Value; // +0x358
		ButtonOneRound->SetIsSelected(false);   // 0x145583010
		ButtonThreeRound->SetIsSelected(false);
		ButtonFiveRound->SetIsSelected(false);
		if (BestOfRounds == 1)
		{
			ButtonOneRound->SetIsSelected(true);
			bUsesBestOf = false; // +0x35F
		}
		else if (BestOfRounds == 3)
		{
			ButtonThreeRound->SetIsSelected(true);
			bUsesBestOf = true;
		}
		else if (BestOfRounds == 5)
		{
			ButtonFiveRound->SetIsSelected(true);
			bUsesBestOf = true;
		}
	}
	TOptional<FNetVarRef> KickLosingTeam = Config.FindLeaf(FName(TEXT("bKickLosingTeam")));
	if (KickLosingTeam.IsSet())
	{
		LosingTeamEjectedCheckbox->SetIsChecked(static_cast<FNetworkedBool*>(ArenaSettingsLinkedNode(KickLosingTeam.GetValue()))->Value); // +0x330, 0x1432592c0
	}
	TOptional<FNetVarRef> ShuffleTeams = Config.FindLeaf(FName(TEXT("bShuffleTeamsAfterMatch")));
	if (ShuffleTeams.IsSet())
	{
		ShuffleTeamsCheckbox->SetIsChecked(static_cast<FNetworkedBool*>(ArenaSettingsLinkedNode(ShuffleTeams.GetValue()))->Value); // +0x338
	}
}

// 0x14558f360 (non-reflected): batches setting edits into one send, 10 s after the first change
void UArenaSettingsPanel::ScheduleSendChanges()
{
	UWorld* World = GetWorld(); // vtable +0x188
	if (World == nullptr)
	{
		return;
	}
	FTimerManager& TimerManager = GetWorld()->GetTimerManager(); // 0x144029540
	if (TimerManager.TimerExists(SendChangesTimer) && !TimerManager.IsTimerPaused(SendChangesTimer)) // +0x2F0, FindTimer 0x143fada60 (status != Paused)
	{
		return;
	}
	World->GetTimerManager().SetTimer(SendChangesTimer, FTimerDelegate::CreateUObject(this, &UArenaSettingsPanel::SendChanges), 10.0f, false, -1.0f); // 0x143fb9430
}

// 0x14557e7a0 (non-reflected)
void UArenaSettingsPanel::SendChanges()
{
	// TODO(ida31419 0x14557e7a0): reconstruct from the 31419 binary (sends the edited settings).
}
