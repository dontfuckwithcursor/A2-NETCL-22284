#include "AA2CTFManager.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "AA2CTFBase.h"
#include "AA2CTFInclusionVolume.h"
#include "ACTFBall.h"
#include "AModuleSlot.h"
#include "AVRPawn.h"
#include "GameFramework/PlayerState.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"
#include "UA2CTFParticipantComponent.h"
#include "UA2ReplicatedTimerComponent.h"
#include "UModuleState.h"

// LogA2CTF: category 0x149d7b808, registered by 0x140f16110 (default Log (5), compile-time All (7)).
DEFINE_LOG_CATEGORY_STATIC(LogA2CTF, Log, All);

// Constructor (CL 31419, decoded from the shipping ctor): every delegate zeroed; MatchConfig defaults; bReplicates (+0x67 |= 8);
// the three UA2ReplicatedTimerComponent subobjects; +0x408 / +0x410 zeroed; StaleSetupWarning cleared when it does not fit in SetupLength.
AA2CTFManager::AA2CTFManager()
{
	MatchConfig.PointsToWin = 3;
	MatchConfig.BaseActor = AA2CTFBase::StaticClass();
	MatchConfig.MinimumDistanceBetweenBases = 1200.0f;
	MatchConfig.SetupLength = 300.0f;
	MatchConfig.StaleSetupWarning = 20.0f;
	MatchConfig.BoostRefillOnBaseEnterAmount = 1.0f;
	MatchConfig.bRequireFlagAtBaseToScore = true;
	MatchConfig.FlagOutOfPlayDuration = 3.0f;
	MatchConfig.FlagGrabInvulnOnPickup = 0.5f;
	MatchConfig.bRequireSocketToPlant = false;
	MatchConfig.FlagThrusterDisableTime = 0.75f;
	MatchConfig.bLeaveGameWhenExitInclusionVolume = true;
	bReplicates = true;
	PreGameCountdownTimer = CreateDefaultSubobject<UA2ReplicatedTimerComponent>(TEXT("Pre-Game Countdown Timer"));
	GameTimer = CreateDefaultSubobject<UA2ReplicatedTimerComponent>(TEXT("Game Timer"));
	PostGameTimer = CreateDefaultSubobject<UA2ReplicatedTimerComponent>(TEXT("Post Game Timer"));
	if (MatchConfig.SetupLength <= MatchConfig.StaleSetupWarning)
	{
		MatchConfig.StaleSetupWarning = 0.0f;
	}
}

// slot 114, 0x145433b60
void AA2CTFManager::BeginPlay()
{
	Super::BeginPlay(); // 0x1434e8890
	// TSoftObjectPtr::Get (0x1413a2580 / 0x141371110 resolve + weak re-cache), twice.
	if (AA2CTFInclusionVolume* Volume = FlagInclusionVolume.Get())
	{
		Volume->Game = this; // +0x2A8
	}
	else if (!FlagInclusionVolume.IsNull())
	{
		// LogTemp Warning, A2CTFManager.cpp:514; name via vtable +0x6A8 (GetHumanReadableName)
		UE_LOG(LogTemp, Warning, TEXT("CTF Manager %s has a reference to a flag inclusion volume that is not loaded when begin play is called"), *GetHumanReadableName());
	}
	if (GetLocalRole() == ROLE_Authority)
	{
		PreGameCountdownTimer->OnTimerFinished.AddDynamic(this, &AA2CTFManager::OnCountdownTimerComplete); // +0xA8, 0x142fd2bb0
		GameTimer->OnTimerFinished.AddDynamic(this, &AA2CTFManager::OnGameTimerComplete);
		PostGameTimer->OnTimerFinished.AddDynamic(this, &AA2CTFManager::OnPostGameTimerComplete);
		TeamRuntimes.AddDefaulted(TeamConfigs.Num()); // 0x140fc5620 grow, 24-byte zeroed entries
		MARK_PROPERTY_DIRTY_FROM_NAME(AA2CTFManager, TeamRuntimes, this); // rep index 12
		if (ModuleSlot != nullptr) // +0x3A8
		{
			// lambda 0x145439270 -> 0x145430e70
			ModuleSlot->CallWhenModuleStateReady([this](UModuleState* State)
			{
				State->OnMulticastConfigChanged.AddDynamic(this, &AA2CTFManager::HandleConfigChanged); // State +0x80
				ApplyModuleConfig(State); // 0x14544d470
			});
		}
	}
}

// slot 164, 0x14544b1e0
void AA2CTFManager::PostInitializeComponents()
{
	Super::PostInitializeComponents(); // 0x143501260
	for (FA2CTFTeamConfig& Config : TeamConfigs)
	{
		for (ACTFBall* Flag : Config.Flags)
		{
			Flag->InitForManager(this, Config.TeamColor, Config.TeamIndex); // 0x14543b350 (Flag not null-checked)
		}
	}
}

void AA2CTFManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AA2CTFManager, MatchConfig);
	DOREPLIFETIME(AA2CTFManager, TeamConfigs);
	DOREPLIFETIME(AA2CTFManager, TeamRuntimes);
	DOREPLIFETIME(AA2CTFManager, GameState);
	DOREPLIFETIME(AA2CTFManager, EndReason);
}

// native thunk 0x1434525e0
void AA2CTFManager::BroadcastStaleSetup_Implementation()
{
	// vtable slot 227, 0x1454387c0
	OnStaleSetup.Broadcast(); // +0x340, 0x14322ca20
}

// native thunk 0x14349d700
void AA2CTFManager::BroadcastStaleSetupWarning_Implementation()
{
	// vtable slot 228, 0x1454387b0
	OnStaleSetupWarning.Broadcast(); // +0x330
}

// native thunk 0x145314040
TArray<AA2CTFBase*> AA2CTFManager::GetAllBases() const
{
	// impl 0x14543f7b0: the base of every team flag that has one
	TArray<AA2CTFBase*> Bases;
	for (const FA2CTFTeamConfig& Config : TeamConfigs) // stride 0x30
	{
		for (ACTFBall* Flag : Config.Flags)
		{
			if (AA2CTFBase* FlagBase = Flag->Base) // +0x670, Flag not null-checked
			{
				Bases.Add(FlagBase);
			}
		}
	}
	return Bases;
}

// native thunk 0x1453140c0
TArray<ACTFBall*> AA2CTFManager::GetAllFlags() const
{
	// impl 0x14543f890
	TArray<ACTFBall*> Flags;
	for (const FA2CTFTeamConfig& Config : TeamConfigs)
	{
		for (ACTFBall* Flag : Config.Flags)
		{
			Flags.Add(Flag);
		}
	}
	return Flags;
}

// native thunk 0x145314500
FA2CTFTeamConfig AA2CTFManager::GetTeamConfigFromIndex(int32 TeamIndex)
{
	// impl 0x145440c40. NOTE: shipping checks that a config with this TeamIndex exists, then copies TeamConfigs[TeamIndex] (the
	// array slot, not the found entry); kept as is.
	const int32 Found = TeamConfigs.IndexOfByPredicate([TeamIndex](const FA2CTFTeamConfig& Config) { return Config.TeamIndex == TeamIndex; });
	if (Found == INDEX_NONE)
	{
		return FA2CTFTeamConfig();
	}
	return TeamConfigs[TeamIndex];
}

// native thunk 0x145314680
FA2CTFTeamRuntime AA2CTFManager::GetTeamRuntimeFromIndex(int32 TeamIndex)
{
	// impl 0x145440d80 (same TeamIndex-as-array-index lookup as GetTeamConfigFromIndex)
	const int32 Found = TeamConfigs.IndexOfByPredicate([TeamIndex](const FA2CTFTeamConfig& Config) { return Config.TeamIndex == TeamIndex; });
	if (Found == INDEX_NONE || TeamIndex >= TeamRuntimes.Num())
	{
		return FA2CTFTeamRuntime();
	}
	return TeamRuntimes[TeamIndex];
}

// native thunk 0x145314760
void AA2CTFManager::HandleConfigChanged()
{

	// impl 0x1454415e0: a change outside Idle is applied when the game returns to Idle (HandleGameStateChanged / ResetToIdle).
	if (GameState != ECTFGameState::Idle)
	{
		bConfigChangePending = true; // +0x410
		return;
	}
	ModuleSlot->CallWhenModuleStateReady([this](UModuleState* State) { ApplyModuleConfig(State); }); // lambda 0x145439260
}

// native thunk 0x1453147e0
bool AA2CTFManager::IsOnTeam(int32 TeamIndex, const AVRPawn* Pawn) const
{
	// impl 0x145443270: the runtime at the found config's position
	const int32 Found = TeamConfigs.IndexOfByPredicate([TeamIndex](const FA2CTFTeamConfig& Config) { return Config.TeamIndex == TeamIndex; });
	if (Found == INDEX_NONE)
	{
		return false;
	}
	return TeamRuntimes[Found].TeamMembers.Contains(Pawn);
}

// native thunk 0x1453148b0
void AA2CTFManager::JoinTeam(int32 TeamIndex, AVRPawn* Pawn)
{

	// impl 0x1454435c0
	if (CanJoinTeam(TeamIndex, Pawn)) // 0x1454392d0
	{
		if (UA2CTFParticipantComponent* Participant = Pawn->CTFParticipant) // +0x1AA0
		{
			Participant->Server_JoinCTFTeam(TeamIndex, this); // 0x1453137e0 (ProcessEvent, vtable +0x268)
		}
	}
}

// native thunk 0x145314980
void AA2CTFManager::LeaveTeam(int32 TeamIndex, AVRPawn* Pawn)
{

	// impl 0x145443640 (TeamIndex unused)
	if (UA2CTFParticipantComponent* Participant = Pawn->CTFParticipant)
	{
		Participant->Server_LeaveCTFTeam(); // 0x145313830
	}
}

// native thunk 0x145314a50
void AA2CTFManager::OnCountdownTimerComplete()
{

	// impl 0x1454464c0
	UE_LOG(LogA2CTF, Log, TEXT("Countdown Timer Complete, starting match")); // A2CTFManager.cpp:780
	// A2CTFManager.cpp:714: GameTimer->TimerLength (+0xD8), then TeamRuntimes[0] / [1] member counts (no bounds check)
	UE_LOG(LogA2CTF, Log, TEXT("Starting CTF Match of %f seconds with %i vs %i"), GameTimer->TimerLength,
		TeamRuntimes.GetData()[0].TeamMembers.Num(), TeamRuntimes.GetData()[1].TeamMembers.Num());
	SetGameState(ECTFGameState::InGame); // 0x14545a350
	GameTimer->StartTimer();
	for (ACTFBall* Flag : GetAllFlags())
	{
		Flag->SetFlagState(ECTFTeamState::InGame_AtBase); // 0x14545a3d0 (2)
	}
}

// native thunk 0x145314f30
void AA2CTFManager::OnGameTimerComplete()
{

	// impl 0x145448be0
	EndReason = ECTFGameEndReason::TimeOut;
	MARK_PROPERTY_DIRTY_FROM_NAME(AA2CTFManager, EndReason, this); // rep index 14
	UE_LOG(LogA2CTF, Log, TEXT("Match time elapsed, starting post game")); // A2CTFManager.cpp:788
	StartPostGame(); // 0x145454d60
}

// native thunk 0x145315210
void AA2CTFManager::OnPostGameTimerComplete()
{

	// impl 0x1454497b0
	UE_LOG(LogA2CTF, Log, TEXT("Post game finished, resetting to idle")); // A2CTFManager.cpp:794
	ResetToIdle(); // 0x14544e0a0
}

// native thunk 0x145315230
void AA2CTFManager::OnRep_GameState(ECTFGameState OldState)
{

	HandleGameStateChanged(OldState); // impl 0x145449b50 -> 0x145441b40
}

// native thunk 0x1453152b0
void AA2CTFManager::OnRep_TeamConfigs()
{

	RefreshAllFlags(); // impl 0x145449d00 -> 0x14545c710
}

// native thunk 0x1453152d0
void AA2CTFManager::OnRep_TeamRuntimes(const TArray<FA2CTFTeamRuntime>& OldTeamRuntimes)
{

	// impl 0x145449d10
	if (TeamRuntimes.Num() != OldTeamRuntimes.Num())
	{
		RefreshAllFlags();
		return;
	}
	for (int32 i = 0; i < TeamRuntimes.Num(); ++i)
	{
		const FA2CTFTeamRuntime& Runtime = TeamRuntimes[i];
		const FA2CTFTeamRuntime& OldRuntime = OldTeamRuntimes[i];
		const int32 ConfigTeamIndex = TeamConfigs[i].TeamIndex; // config at the same position, no bounds check
		if (Runtime.Points > OldRuntime.Points)
		{
			OnTeamScored.Broadcast(ConfigTeamIndex); // 0x14344a570
		}
		for (AVRPawn* Member : Runtime.TeamMembers)
		{
			if (Member != nullptr && !OldRuntime.TeamMembers.Contains(Member))
			{
				OnJoinedTeam.Broadcast(ConfigTeamIndex, Member); // 0x145313700
			}
		}
		for (AVRPawn* Member : OldRuntime.TeamMembers)
		{
			if (Member != nullptr && !Runtime.TeamMembers.Contains(Member))
			{
				OnLeftTeam.Broadcast(ConfigTeamIndex, Member);
			}
		}
	}
}

// 0x14545a350
void AA2CTFManager::SetGameState(ECTFGameState NewState)
{
	UE_LOG(LogA2CTF, Log, TEXT("Transitioning from state %i to %i"), (int32)GameState, (int32)NewState); // A2CTFManager.cpp:578
	const ECTFGameState OldState = GameState;
	GameState = NewState; // +0x400
	MARK_PROPERTY_DIRTY_FROM_NAME(AA2CTFManager, GameState, this); // rep index 13
	HandleGameStateChanged(OldState); // 0x145441b40
}

namespace
{
	// Inlined twice (0x145441b40, 0x14544e0a0): the team with strictly the most points, -1 on a tie. Runs over TeamConfigs.Num()
	// and indexes TeamRuntimes in step (no bounds check).
	int32 FindWinningTeam(const TArray<FA2CTFTeamConfig>& TeamConfigs, const TArray<FA2CTFTeamRuntime>& TeamRuntimes)
	{
		int32 Winner = -1;
		int32 BestPoints = -1;
		for (int32 i = 0; i < TeamConfigs.Num(); ++i)
		{
			if (TeamRuntimes.GetData()[i].Points > BestPoints)
			{
				Winner = TeamConfigs[i].TeamIndex;
				BestPoints = TeamRuntimes.GetData()[i].Points;
			}
			else if (TeamRuntimes.GetData()[i].Points == BestPoints)
			{
				Winner = -1;
			}
		}
		return Winner;
	}
}

// 0x145441b40
void AA2CTFManager::HandleGameStateChanged(ECTFGameState OldState)
{
	if (GetLocalRole() == ROLE_Authority && GameState == ECTFGameState::Idle && bConfigChangePending)
	{
		bConfigChangePending = false;
		HandleConfigChanged();
	}
	switch (OldState)
	{
	case ECTFGameState::Idle:
		if (GameState == ECTFGameState::Setup)
		{
			OnBeginSetup.Broadcast();
		}
		break;
	case ECTFGameState::Setup:
		if (GameState == ECTFGameState::Idle)
		{
			OnCTFIdle.Broadcast();
		}
		else if (GameState == ECTFGameState::PreGame)
		{
			OnBeginPreGameCountdown.Broadcast();
		}
		break;
	case ECTFGameState::PreGame:
		if (GameState == ECTFGameState::Setup)
		{
			OnPreGameCancelled.Broadcast();
		}
		else if (GameState == ECTFGameState::InGame)
		{
			OnBeginGame.Broadcast();
		}
		break;
	case ECTFGameState::InGame:
		if (GameState == ECTFGameState::PostGame)
		{
			const int32 Winner = FindWinningTeam(TeamConfigs, TeamRuntimes);
			const float GameTime = GameTimer->GetTimeElapsed(); // 0x145479ff0
			GameTimer->GetTimeRemaining();                      // 0x14547a0b0, result unused
			OnGameEnd.Broadcast(Winner, GameTime, Winner == -1, EndReason); // 0x145313720
		}
		break;
	case ECTFGameState::PostGame:
		OnCTFIdle.Broadcast(); // whatever the new state
		break;
	default:
		break;
	}
}

// 0x145454d60
void AA2CTFManager::StartPostGame()
{
	UE_LOG(LogA2CTF, Log, TEXT("Starting CTF Post Game, match duration %f"), GameTimer->GetTimeElapsed()); // A2CTFManager.cpp:732
	SetGameState(ECTFGameState::PostGame); // inlined
	GameTimer->PauseTimer();
	PostGameTimer->StartTimer();
	for (ACTFBall* Flag : GetAllFlags())
	{
		Flag->ReturnFlagHome();                       // 0x14544efc0
		Flag->SetFlagState(ECTFTeamState::PostGame); // 0x14545a3d0 (7)
	}
}

// 0x14544e0a0
void AA2CTFManager::ResetToIdle()
{
	for (int32 i = 0; i < TeamConfigs.Num(); ++i)
	{
		FA2CTFTeamRuntime& Runtime = TeamRuntimes.GetData()[i]; // stride 24, no bounds check
		for (int32 Member = Runtime.TeamMembers.Num() - 1; Member >= 0; --Member)
		{
			Runtime.TeamMembers[Member]->CTFParticipant->Server_LeaveCTFTeam(); // 0x145313830, no null checks
		}
		Runtime.TeamMembers.Reset();
		Runtime.Points = 0;
		for (ACTFBall* Flag : TeamConfigs[i].Flags)
		{
			Flag->ResetFlag(); // 0x14544d380
		}
	}
	GameTimer->ResetTimer(); // +0x3E0
	// SetGameState(Idle) inlined, then the HandleGameStateChanged body inlined (the pending config call becomes the module-ready lambda directly)
	SetGameState(ECTFGameState::Idle);
}

// 0x14545c710
void AA2CTFManager::RefreshAllFlags()
{
	for (ACTFBall* Flag : GetAllFlags())
	{
		Flag->RefreshFlag(false); // 0x14545c2f0
	}
}

// 0x1454392d0
bool AA2CTFManager::CanJoinTeam(int32 TeamIndex, const AVRPawn* Pawn) const
{
	const int32 Found = TeamConfigs.IndexOfByPredicate([TeamIndex](const FA2CTFTeamConfig& Config) { return Config.TeamIndex == TeamIndex; });
	if (Found >= TeamRuntimes.Num()) // INDEX_NONE passes this test and reads TeamConfigs[-1] below, as in shipping
	{
		return false;
	}
	const FA2CTFTeamConfig& Config = TeamConfigs.GetData()[Found];
	bool bHasRoom = true;
	if (MatchConfig.bCapTeamSizes && TeamRuntimes.GetData()[Found].TeamMembers.Num() >= Config.MaxTeamSize) // +0x395
	{
		bHasRoom = false;
	}
	bool bAllowed = true;
	if (Config.AllowList.Num() != 0)
	{
		// 0x1455b3790: PlayerState (+0x2C0) ? GetPlayerName() : ""
		const FString PlayerName = Pawn->GetPlayerState() != nullptr ? Pawn->GetPlayerState()->GetPlayerName() : FString(TEXT(""));
		bAllowed = Config.AllowList.Contains(PlayerName); // FString == (Stricmp 0x141004a60)
	}
	return bHasRoom && bAllowed;
}

namespace
{
	// The node of a config child (store record pool by PoolSelect, then the record's node), as in A2PropertyBag::Node.
	FNetworkedVariable* CTFConfigNode(const FNetVarId& Id)
	{
		return (Id.Local.PoolSelect == 0 ? Id.StoreData->Records0 : Id.StoreData->Records1).GetData()[Id.Local.Index]->Node;
	}

	// "a,b,c" -> AllowList (Empty first); a string without a comma is added whole (0x14544d470).
	void ParseAllowList(TArray<FString>& AllowList, const FString& Value)
	{
		AllowList.Empty();
		if (Value.Len() <= 0)
		{
			return;
		}
		if (Value.Find(TEXT(",")) < 0)
		{
			AllowList.Add(Value);
			return;
		}
		FString Remaining = Value;
		FString Left;
		FString Right;
		while (Remaining.Split(TEXT(","), &Left, &Right))
		{
			AllowList.Add(Left);
			Remaining = Right;
		}
		AllowList.Add(Right);
	}
}

// 0x14544d470
void AA2CTFManager::ApplyModuleConfig(UModuleState* State)
{
	if (GameState != ECTFGameState::Idle)
	{
		bConfigChangePending = true;
		return;
	}
	if (State->RootRef.Holder == nullptr) // +0x28 ref, holder +0x60
	{
		return;
	}
	if (TOptional<FNetVarRef> Config = State->RootRef.FindLeaf(FName("Config"))) // 0x1446b9ff0
	{
		for (const FNetVarId& ChildId : Config->Id.GetChildIds()) // 0x1446e2a00 (24-byte ids)
		{
			const FNetworkedVariable* Node = CTFConfigNode(ChildId);
			const FName Name = Node->Name; // node +0x30, value +0x38
			const float Number = static_cast<const FNetworkedNumber*>(Node)->Value;
			const bool bValue = static_cast<const FNetworkedBool*>(Node)->Value;
			if (Name == FName("RequiresFlagAtBase"))
			{
				MatchConfig.bRequireFlagAtBaseToScore = bValue;
			}
			else if (Name == FName("BoostRefillOnEnterBase"))
			{
				MatchConfig.BoostRefillOnBaseEnterAmount = FMath::Max(FMath::Min(Number, 1.0f), 0.0f);
			}
			else if (Name == FName("PointsToWin"))
			{
				MatchConfig.PointsToWin = FMath::Max(1, FMath::RoundToInt(Number));
			}
			else if (Name == FName("DisableFlagCarrierThrust"))
			{
				MatchConfig.bDisableFlagCarrierThrusters = bValue;
			}
			else if (Name == FName("FlagOutOfPlayDuration"))
			{
				MatchConfig.FlagOutOfPlayDuration = FMath::Max(Number, 0.0f);
			}
			else if (Name == FName("GameLength"))
			{
				GameTimer->SetTimerLength(Number); // 0x145493930
			}
			else if (Name == FName("FlagGrabInvulnLength"))
			{
				MatchConfig.FlagGrabInvulnOnPickup = FMath::Max(Number, 0.0f);
			}
			else if (Name == FName("RequiresSocketToPlant"))
			{
				MatchConfig.bRequireSocketToPlant = bValue;
			}
			else if (Name == FName("FlagThrusterDisableTime"))
			{
				MatchConfig.FlagThrusterDisableTime = FMath::Max(Number, 0.0f);
			}
			else if (Name == FName("LeaveGameWhenExitInclusionVolume"))
			{
				MatchConfig.bLeaveGameWhenExitInclusionVolume = bValue;
			}
			else if (Name == FName("CapTeamSizes"))
			{
				MatchConfig.bCapTeamSizes = bValue;
			}
			else if (Name == FName("BlueTeamSize"))
			{
				if (TeamConfigs.Num() >= 1)
				{
					TeamConfigs[0].MaxTeamSize = FMath::Max(1, FMath::RoundToInt(Number));
				}
			}
			else if (Name == FName("RedTeamSize"))
			{
				if (TeamConfigs.Num() >= 2)
				{
					TeamConfigs[1].MaxTeamSize = FMath::Max(1, FMath::RoundToInt(Number));
				}
			}
			else if (Name == FName("BlueTeamAllowList"))
			{
				const FString Value = static_cast<const FNetworkedString*>(Node)->Value;
				if (TeamConfigs.Num() >= 1)
				{
					ParseAllowList(TeamConfigs[0].AllowList, Value);
				}
			}
			else if (Name == FName("RedTeamAllowList"))
			{
				const FString Value = static_cast<const FNetworkedString*>(Node)->Value;
				if (TeamConfigs.Num() >= 2)
				{
					ParseAllowList(TeamConfigs[1].AllowList, Value);
				}
			}
		}
	}
	MARK_PROPERTY_DIRTY_FROM_NAME(AA2CTFManager, MatchConfig, this); // rep index 10
	MARK_PROPERTY_DIRTY_FROM_NAME(AA2CTFManager, TeamConfigs, this); // rep index 11
}


// 0x1454404e0
int32 AA2CTFManager::GetLocalPlayerTeamIndex() const
{
	for (int32 i = 0; i < TeamRuntimes.Num(); ++i)
	{
		for (AVRPawn* Member : TeamRuntimes[i].TeamMembers)
		{
			if (Member != nullptr && Member->IsLocallyControlled()) // vtable +0x7D8
			{
				return TeamConfigs.GetData()[i].TeamIndex; // +0x398, no bounds check
			}
		}
	}
	return -1;
}

// 0x14543aad0
void AA2CTFManager::CheckForScore(ACTFBall* Flag, AA2CTFBase* EnteredBase)
{

	if (GameState != ECTFGameState::InGame)
	{
		return;
	}
	const int32 FlagTeam = Flag->TeamIndex;        // +0x67C
	const int32 BaseTeam = EnteredBase->TeamIndex; // +0x2CC
	UE_LOG(LogA2CTF, Log, TEXT("Checking if there is a score, flag from team %i entered base of team %i"), FlagTeam, BaseTeam); // :174
	if (MatchConfig.bRequireFlagAtBaseToScore) // +0x380
	{
		// the base's own flag has to be sitting in it ...
		if (!EnteredBase->ContainedFlags.Contains(EnteredBase->Flag)) // +0x2B8 / +0x2A8
		{
			return;
		}
		// ... together with at least one enemy flag
		if (!EnteredBase->ContainedFlags.ContainsByPredicate([EnteredBase](const ACTFBall* Contained) { return Contained->TeamIndex != EnteredBase->TeamIndex; }))
		{
			return;
		}
		UE_LOG(LogA2CTF, Log, TEXT("Scoring point(s) for team %i for each contained enemy flag"), BaseTeam); // :180
		for (ACTFBall* Contained : EnteredBase->ContainedFlags)
		{
			if (Contained != nullptr && Contained->TeamIndex != BaseTeam
				&& (Contained->CurrentState == ECTFTeamState::InGame_CarriedByEnemy || Contained->CurrentState == ECTFTeamState::InGame_Dropped))
			{
				ScoreFlag(BaseTeam, EnteredBase, Contained); // 0x14544f170
			}
		}
	}
	else if (BaseTeam != FlagTeam && (Flag->CurrentState == ECTFTeamState::InGame_CarriedByEnemy || Flag->CurrentState == ECTFTeamState::InGame_Dropped))
	{
		UE_LOG(LogA2CTF, Log, TEXT("Scoring point for team %i because this is an enemy flag and the flag can be scored"), BaseTeam); // :195
		ScoreFlag(BaseTeam, EnteredBase, Flag);
	}
}

// 0x14544f600
void AA2CTFManager::AddPawnToTeam(int32 TeamIndex, AVRPawn* Pawn)
{
	const int32 Found = TeamConfigs.IndexOfByPredicate([TeamIndex](const FA2CTFTeamConfig& Config) { return Config.TeamIndex == TeamIndex; });
	if (Found == INDEX_NONE)
	{
		return;
	}
	UE_LOG(LogA2CTF, Log, TEXT("Pawn %s attempting to join team %i"), *Pawn->GetStoredName(), TeamIndex); // :57, 0x1455b3790
	if (IsOnTeam(TeamIndex, Pawn))
	{
		return;
	}
	TeamRuntimes.GetData()[Found].TeamMembers.Add(Pawn); // stride 24, no bounds check
	MARK_PROPERTY_DIRTY_FROM_NAME(AA2CTFManager, TeamRuntimes, this); // rep index 12
	UE_LOG(LogA2CTF, Log, TEXT("Pawn %s joined team %i"), *Pawn->GetStoredName(), TeamIndex); // :64
	OnJoinedTeam.Broadcast(TeamIndex, Pawn); // 0x145313700
	if (GameState == ECTFGameState::Setup && AreAllTeamsReady())
	{
		UE_LOG(LogA2CTF, Log, TEXT("Starting pre-game because both teams are now ready")); // :70
		StartPreGame();
	}
}

// 0x14544f7c0
void AA2CTFManager::RemovePawnFromTeam(int32 TeamIndex, AVRPawn* Pawn)
{
	const int32 Found = TeamConfigs.IndexOfByPredicate([TeamIndex](const FA2CTFTeamConfig& Config) { return Config.TeamIndex == TeamIndex; });
	if (Found == INDEX_NONE)
	{
		return;
	}
	UE_LOG(LogA2CTF, Log, TEXT("Pawn %s attempting to leave team %i"), *Pawn->GetStoredName(), TeamIndex); // :88
	if (!IsOnTeam(TeamIndex, Pawn))
	{
		return;
	}
	FA2CTFTeamRuntime& Runtime = TeamRuntimes.GetData()[Found];
	Runtime.TeamMembers.Remove(Pawn);
	MARK_PROPERTY_DIRTY_FROM_NAME(AA2CTFManager, TeamRuntimes, this); // rep index 12
	UE_LOG(LogA2CTF, Log, TEXT("Pawn %s left team %i"), *Pawn->GetStoredName(), TeamIndex); // :96
	OnLeftTeam.Broadcast(TeamIndex, Pawn);
	if (GameState != ECTFGameState::Idle && GameState != ECTFGameState::Setup && GameState != ECTFGameState::PostGame && Runtime.TeamMembers.Num() == 0)
	{
		EndReason = ECTFGameEndReason::Forfeit;
		MARK_PROPERTY_DIRTY_FROM_NAME(AA2CTFManager, EndReason, this); // rep index 14
		UE_LOG(LogA2CTF, Log, TEXT("Ending game because all players left team %i"), TeamIndex); // :107
		if (GameState == ECTFGameState::InGame)
		{
			StartPostGame(); // 0x145454d60
		}
		else if (GameState == ECTFGameState::PreGame)
		{
			UE_LOG(LogA2CTF, Log, TEXT("Cancelling Pregame")); // :706
			PreGameCountdownTimer->ResetTimer();
			StartSetup(); // 0x1454550f0
		}
	}
}

// 0x14544f170
void AA2CTFManager::ScoreFlag(int32 ScoringTeam, AA2CTFBase* ScoringBase, ACTFBall* Flag)
{
	const int32 Found = TeamConfigs.IndexOfByPredicate([ScoringTeam](const FA2CTFTeamConfig& Config) { return Config.TeamIndex == ScoringTeam; });
	if (Found == INDEX_NONE)
	{
		return;
	}
	FA2CTFTeamRuntime& Runtime = TeamRuntimes.GetData()[Found];
	++Runtime.Points;
	MARK_PROPERTY_DIRTY_FROM_NAME(AA2CTFManager, TeamRuntimes, this); // rep index 12
	if (Runtime.Points < MatchConfig.PointsToWin)
	{
		Flag->ReleaseFlagPhysics(); // 0x1454553c0
		Flag->SetFlagState(ECTFTeamState::InGame_Scored); // 0x14545a3d0 (6)
		OnTeamScored.Broadcast(ScoringTeam); // 0x14344a570
	}
	else
	{
		EndReason = ECTFGameEndReason::Victory;
		MARK_PROPERTY_DIRTY_FROM_NAME(AA2CTFManager, EndReason, this); // rep index 14
		StartPostGame();
	}
}

// 0x1454550f0
void AA2CTFManager::StartSetup()
{
	UE_LOG(LogA2CTF, Log, TEXT("Starting Setup")); // :679
	FTimerManager& TimerManager = GetWorldTimerManager();
	if (MatchConfig.StaleSetupWarning > 0.0f) // +0x378
	{
		TimerManager.SetTimer(StaleSetupTimerHandle, this, &AA2CTFManager::OnStaleSetupWarningTimer, MatchConfig.SetupLength - MatchConfig.StaleSetupWarning, false, -1.0f);
	}
	else
	{
		TimerManager.SetTimer(StaleSetupTimerHandle, this, &AA2CTFManager::OnStaleSetupTimer, MatchConfig.SetupLength, false, -1.0f); // +0x374
	}
	SetGameState(ECTFGameState::Setup); // 0x14545a350
}

// 0x145454e80
void AA2CTFManager::StartPreGame()
{
	FTimerManager& TimerManager = GetWorldTimerManager();
	if (TimerManager.TimerExists(StaleSetupTimerHandle))
	{
		TimerManager.ClearTimer(StaleSetupTimerHandle);
	}
	StaleSetupTimerHandle.Invalidate();
	PreGameCountdownTimer->StartTimer(); // +0x3D8
	UE_LOG(LogA2CTF, Log, TEXT("Starting Pregame countdown of %f"), PreGameCountdownTimer->TimerLength); // :698
	SetGameState(ECTFGameState::PreGame); // inlined (log :578, rep index 13, HandleGameStateChanged)
}

// 0x145432330
bool AA2CTFManager::AreAllTeamsReady() const
{
	for (int32 i = 0; i < TeamConfigs.Num(); ++i)
	{
		if (TeamRuntimes.GetData()[i].TeamMembers.Num() == 0)
		{
			return false;
		}
		for (const ACTFBall* Flag : TeamConfigs.GetData()[i].Flags)
		{
			if (Flag->Base == nullptr) // +0x670
			{
				return false;
			}
		}
	}
	return true;
}

// 0x145439440
bool AA2CTFManager::IsTooCloseToExistingBase(const ACTFBall* Flag, const FVector& Location) const
{
	TArray<AA2CTFBase*> Bases;
	for (const FA2CTFTeamConfig& Config : TeamConfigs)
	{
		for (const ACTFBall* TeamFlag : Config.Flags)
		{
			if (TeamFlag->Base != nullptr)
			{
				Bases.Add(TeamFlag->Base);
			}
		}
	}
	const float MinDistanceSquared = MatchConfig.MinimumDistanceBetweenBases * MatchConfig.MinimumDistanceBetweenBases; // +0x370
	for (const AA2CTFBase* ExistingBase : Bases)
	{
		if (FVector::DistSquared(Location, ExistingBase->GetActorLocation()) < MinDistanceSquared)
		{
			return true;
		}
	}
	return false;
}

// 0x145443180
bool AA2CTFManager::IsPawnOnEnemyTeamOfFlag(const ACTFBall* Flag, const AVRPawn* Pawn) const
{
	const int32 FlagTeam = TeamConfigs.IndexOfByPredicate([Flag](const FA2CTFTeamConfig& Config) { return Config.Flags.Contains(Flag); });
	if (FlagTeam == INDEX_NONE)
	{
		return false;
	}
	for (int32 i = 0; i < TeamRuntimes.Num(); ++i)
	{
		if (i != FlagTeam && TeamRuntimes[i].TeamMembers.Contains(Pawn))
		{
			return true;
		}
	}
	return false;
}

// 0x145440bd0
FColor AA2CTFManager::GetTeamColor(int32 TeamIndex) const
{
	const int32 Found = TeamConfigs.IndexOfByPredicate([TeamIndex](const FA2CTFTeamConfig& Config) { return Config.TeamIndex == TeamIndex; });
	if (Found == INDEX_NONE)
	{
		return FColor(0, 0, 0, 255);
	}
	return TeamConfigs.GetData()[Found].TeamColor; // +4
}

// 0x145454a20
void AA2CTFManager::OnStaleSetupWarningTimer()
{
	UE_LOG(LogA2CTF, Log, TEXT("Firing Stale Setup Warning")); // :754
	BroadcastStaleSetupWarning(); // 0x1453136c0
	GetWorldTimerManager().SetTimer(StaleSetupTimerHandle, this, &AA2CTFManager::OnStaleSetupTimer, MatchConfig.StaleSetupWarning, false, -1.0f);
}

// 0x145452fc0
void AA2CTFManager::OnStaleSetupTimer()
{
	UE_LOG(LogA2CTF, Log, TEXT("Resetting due to stale setup")); // :765
	BroadcastStaleSetup(); // 0x145313680
	ResetToIdle(); // tail jump 0x14544e0a0
}

