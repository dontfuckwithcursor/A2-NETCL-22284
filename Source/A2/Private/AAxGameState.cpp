// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144679c40); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144e5dc60); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144e5dcf0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14534c5a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145379f90); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145420fa0): cited-game function CHANGED since CL 22284 (0x14537d510); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453d1440); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453d3640); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14542c7a0): owned function CHANGED since CL 22284 (0x1453d5f10); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453d5f2e); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453d5f38); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453d5fb6); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453dd560); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453dd6b8); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453dd6c9); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453dd6d4); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453e8270); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453e8b50); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14543ea70): cited-game function CHANGED since CL 22284 (0x1453e9570); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453e9810); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453eb700); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453eb7be); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453f1070); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453f1f80); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453f8eb0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145487560); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: AAxGameState. Done: all UFUNCTIONs, ctor, BeginPlay (partial), EndPlay (partial), PostInitializeComponents, FAxTickFunction.
// NOTE: Also done: HandleBeginPlay, OnRep_ReplicatedHasBegunPlay (FeatureFlag world hook done; the inlined transition call has no remaining effect).
// NOTE: Tick (0x1453f8eb0[22284]) is reconstructed, including the replay tick 0x145487560[22284] (bin1 #7).
// NOTE: The "Visibility Room Manager Component" subobject is created but the result is NOT stored in shipping (VisibilityRoomManagerComponent stays null here).
#include "AAxGameState.h"
#include "A2NetVarUtils.h"
#include "UPropMovementManagerComponent.h"
#include "Net/UnrealNetwork.h"
#include "AAxPlayerState.h"
#include "UA2AnnouncementManagerComponent.h"
#include "UA2CharacterSceneManagerComponent.h"
#include "UA2GameObjectSceneManagerComponent.h"
#include "UA2MusicManagerComponent.h"
#include "UA2SoundComponent.h"
#include "UA2SpeakerManagerComponent.h"
#include "UAxBatchRenderingManagerComponent.h"
#include "UExclusionVolumeManagerComponent.h"
#include "UHUDIndicatorManagerComponent.h"
#include "UPropMovementManagerComponent.h"
#include "UReactiveHitManagerComponent.h"
#include "UVoipInputComponent.h"
#include "UVoipComponentManager.h"
#include "UA2GamemodeOptimizerManagerComponent.h"
#include "UA2PhysicsSyncProcessor.h"
#include "UAxMassEntitySystem.h"
// #include "UA2VisibilityRoomManagerComponent.h"  // CL 31419: replaced by UAxVisibilityRoomSubsystem; TODO(ida31419): reconstruct the users from the 31419 binary
#include "UNetVarsManager.h"
#include "UA2AudioSubsystem.h"
#include "UA2FeatureFlagSubsystem.h"
#include "UA2TransitionSubsystem.h"
#include "AVRPawn.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Algo/Sort.h"
#include "UA2ReplaySystem.h"
#include "UVRPawnTickPool.h"
#include "ABallSimManager.h"
#include "Kismet/GameplayStatics.h"

// 0x14542c7a0. Parent ctor called without an incoming initializer -> default constructor.
AAxGameState::AAxGameState()
{
	AxTickFunction.TickGroup = TG_PrePhysics;
	AxTickFunction.bCanEverTick = true;
	AxTickFunction.Target = this;
	PrimaryActorTick.TickGroup = TG_PostPhysics;
	PrimaryActorTick.bCanEverTick = true;

	BatchRenderingManagerComponent = CreateDefaultSubobject<UAxBatchRenderingManagerComponent>(TEXT("Batch Renderer Manager Component"));
	CharacterSceneManagerComponent = CreateDefaultSubobject<UA2CharacterSceneManagerComponent>(TEXT("Character Scene Manager Component"));
	GameObjectSceneManagerComponent = CreateDefaultSubobject<UA2GameObjectSceneManagerComponent>(TEXT("Game Object Scene Manager Component"));
	PropMovementManagerComponent = CreateDefaultSubobject<UPropMovementManagerComponent>(TEXT("Prop Movement Manager Component"));
	HUDIndicatorManagerComponent = CreateDefaultSubobject<UHUDIndicatorManagerComponent>(TEXT("HUD Indicator Manager Component"));
	ExclusionVolumeManagerComponent = CreateDefaultSubobject<UExclusionVolumeManagerComponent>(TEXT("Exclusion Volume Manager Component"));
	// CL 31419 (ctor 0x14542c7a0): no GameStateRef store, no "Voip Input Component" / "Visibility Room Manager Component" subobjects.
	GamemodeOptimizerManagerComponent = CreateDefaultSubobject<UA2GamemodeOptimizerManagerComponent>(TEXT("Gamemode Optimizer Manager Component")); // +0x370
	ReactiveHitManagerComponent = CreateDefaultSubobject<UReactiveHitManagerComponent>(TEXT("Reactive Hit Manager Component"));

	SpeakerManagerComponent = CreateDefaultSubobject<UA2SpeakerManagerComponent>(TEXT("SpeakerManagerComponent"));
	AnnouncementManagerComponent = CreateDefaultSubobject<UA2AnnouncementManagerComponent>(TEXT("AnnouncementManagerComponent"));
	RootComponent = AnnouncementManagerComponent; // +0x1B0 (plain store)
	SpeakerManagerComponent->AnnouncementManager = AnnouncementManagerComponent;
	GaiaAnnouncerSoundComponent = CreateDefaultSubobject<UA2SoundComponent>(TEXT("GaiaAnnouncerSoundComponent"));
	AnnouncementManagerComponent->GaiaAnnouncerSoundComponent = GaiaAnnouncerSoundComponent;
	RemoteGodVoiceSoundComponent = CreateDefaultSubobject<UVoipInputComponent>(TEXT("RemoteGodVoiceSoundComponent")); // +0x3A8
	SpeakerManagerComponent->RemoteGodVoiceSoundComponent = RemoteGodVoiceSoundComponent; // +0xB8
	LocalGodVoiceSoundComponent = CreateDefaultSubobject<UVoipInputComponent>(TEXT("LocalGodVoiceSoundComponent")); // +0x3B0
	SpeakerManagerComponent->LocalGodVoiceSoundComponent = LocalGodVoiceSoundComponent; // +0xC0
	MusicManagerComponent = CreateDefaultSubobject<UA2MusicManagerComponent>(TEXT("MusicManagerComponent"));
	SpeakerManagerComponent->MusicManager = MusicManagerComponent;
	GeneralStationMusicComponent = CreateDefaultSubobject<UA2SoundComponent>(TEXT("GeneralStationMusicComponent"));
	SpeakerManagerComponent->MusicManager->GeneralStationMusicComponent = GeneralStationMusicComponent;
	DriftballDistrictMusicComponent = CreateDefaultSubobject<UA2SoundComponent>(TEXT("DriftballDistrictMusicComponent"));
	SpeakerManagerComponent->MusicManager->DriftballDistrictMusicComponent = DriftballDistrictMusicComponent;
	ParkourDistrictMusicComponent = CreateDefaultSubobject<UA2SoundComponent>(TEXT("ParkourDistrictMusicComponent"));
	SpeakerManagerComponent->MusicManager->ParkourDistrictMusicComponent = ParkourDistrictMusicComponent;
	ClubDistrictMusicComponent = CreateDefaultSubobject<UA2SoundComponent>(TEXT("ClubDistrictMusicComponent"));
	SpeakerManagerComponent->MusicManager->ClubDistrictMusicComponent = ClubDistrictMusicComponent;
	DelayedMusicSource = CreateDefaultSubobject<UA2SoundComponent>(TEXT("DelayedMusicSource"));
	SpeakerManagerComponent->MusicManager->DelayedMusicSource = DelayedMusicSource;
	VoipComponentManager = CreateDefaultSubobject<UVoipComponentManager>(TEXT("VoipComponentManager")); // +0x388

	ServerWorldTimeSecondsUpdateFrequency = 2.0f;
}

// 0x1453dd560[22284]
void AAxGameState::BeginPlay()
{
	Super::BeginPlay();
	AxTickFunction.RegisterTickFunction(GetLevel());
	if (UAxMassEntitySystem* MassSystem = GetWorld()->GetSubsystem<UAxMassEntitySystem>())
	{
		MassSystem->PostPhysicsProcessors.Add(NewObject<UA2PhysicsSyncProcessor>(this));
	}
	// 0x1453d3640[22284]: config.gameStateSettings.visualizePriorityProps (FNames 0x149d70ad8 / 0x149C54B18[22284] / 0x149C54B20[22284]), bool value subscription whose
	// callback (functor vtable 0x14855e000[22284], invoker 0x1453e8b50[22284]) writes the value into PropMovementManagerComponent (+0x350) -> +0xF8, unchecked.
	VisualizePriorityPropsSubscription = A2SubscribeConfigValue<FNetworkedBool, bool>(this, FName(TEXT("gameStateSettings")), FName(TEXT("visualizePriorityProps")),
		GNetVarTypeId_Bool, [this](const bool& bValue)
		{
			PropMovementManagerComponent->bVisualizePriorityProps = bValue;
		});
}

// 0x1453e8270[22284]
void AAxGameState::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	AxTickFunction.UnRegisterTickFunction();
	Super::EndPlay(EndPlayReason);
	if (EndPlayReason != EEndPlayReason::Quit)
	{
		A2UnsubscribeNetVar(this, VisualizePriorityPropsSubscription); // 0x14545b3b0 (copy of +0x3D0)
	}
}

// 0x1453f1f80[22284]: tail call to the parent implementation only.
void AAxGameState::PostInitializeComponents()
{
	Super::PostInitializeComponents();
}

// 0x14543ea70: Target (+0x28) -> TickPrePhysics(DeltaTime, TickGroup byte +0x8)
void AAxGameState::FAxTickFunction::ExecuteTick(float DeltaTime, ELevelTick TickType, ENamedThreads::Type CurrentThread, const FGraphEventRef& MyCompletionGraphEvent)
{
	if (Target)
	{
		Target->TickPrePhysics(DeltaTime, TickGroup);
	}
}

// 0x14545a160
void AAxGameState::TickPrePhysics(float DeltaTime, ETickingGroup InTickGroup)
{
	if (InTickGroup != TG_PrePhysics)
	{
		return;
	}
	UWorld* World = GetWorld();
	if (UAxMassEntitySystem* MassSystem = World->GetSubsystem<UAxMassEntitySystem>()) // 0x14521af80
	{
		MassSystem->ExecutePrePhysicsProcessors(DeltaTime); // 0x14521b8b0
	}
	// UGameplayStatics::GetActorOfClass(AA2RollbackManager) (0x143909e20), then a direct call to the empty COMDAT 0x140faad80 with
	// DeltaTime: no effect.
	if (UVRPawnTickPool* PawnPool = World->GetSubsystem<UVRPawnTickPool>()) // world +0x838 collection, 0x143f709c0
	{
		PawnPool->TickActors(DeltaTime); // 0x14469de00
	}
	if (!IsValid(BallSimManager)) // +0x3E8
	{
		BallSimManager = Cast<ABallSimManager>(UGameplayStatics::GetActorOfClass(World, ABallSimManager::StaticClass())); // 0x143909e20
	}
	if (BallSimManager)
	{
		BallSimManager->Tick(DeltaTime); // vtable slot 158
	}
}

// slot 239, 0x145441380
void AAxGameState::HandleBeginPlay()
{
	// slot 239, 0x145441380 (CL 31419): the local-pawn exit-loading-screen request is gone; the transition subsystem pulls the game up.
	UWorld* World = GetWorld();
	if (World->GetNetMode() != NM_Client || World->IsPlayingReplay()) // 0x14402cf90 / 0x14402d4a0
	{
		UNetVarsManager* NetVarsManager = GetGameInstance()->GetSubsystem<UNetVarsManager>(); // 0x1434f8f10 / 0x144794cd0
		NetVarsManager->InitNetVarSystem(GetWorld(), true); // 0x1446d0e20
		UA2FeatureFlagSubsystem* FeatureFlags = GEngine->GetEngineSubsystem<UA2FeatureFlagSubsystem>(); // 0x1454254a0
		FeatureFlags->BindToWorld(GetWorld()); // 0x1453ce970
		GEngine->GetEngineSubsystem<UA2TransitionSubsystem>()->PullUpGame(0.f); // 0x145425520 / 0x14544b860
	}
	Super::HandleBeginPlay(); // tail call 0x14390ee30
}

// slot 242, 0x145449c40
void AAxGameState::OnRep_ReplicatedHasBegunPlay()
{
	// slot 242, 0x145449c40 (CL 31419)
	UNetVarsManager* NetVarsManager = GetGameInstance()->GetSubsystem<UNetVarsManager>(); // 0x1434f8f10 / 0x144794cd0
	UWorld* World = GetWorld();
	const bool bAuthority = World->GetNetMode() != NM_Client || World->IsPlayingReplay();
	NetVarsManager->InitNetVarSystem(GetWorld(), bAuthority); // 0x1446d0e20
	if (!NetVarsManager->IsNetVarSystemReady()) // 0x1446e53d0
	{
		bWorldReadyPending = true;
		return;
	}
	Super::OnRep_ReplicatedHasBegunPlay(); // 0x1439174b0
	GEngine->GetEngineSubsystem<UA2TransitionSubsystem>()->PullUpGame(0.f); // 0x145425520 / tail 0x14544b860
}

// slot 158, 0x1454577c0
void AAxGameState::Tick(float DeltaSeconds)
{
	// slot 158, 0x1454577c0 (CL 31419)
	Super::Tick(DeltaSeconds); // 0x143511db0

	UNetVarsManager* NetVarsManager = GetGameInstance()->GetSubsystem<UNetVarsManager>(); // 0x1434f8f10 / 0x144794cd0
	if (bWorldReadyPending && NetVarsManager->IsNetVarSystemReady()) // 0x1446e53d0
	{
		// Deferred path of OnRep_ReplicatedHasBegunPlay: NetVars became ready after the replicated begin-play.
		bWorldReadyPending = false;
		AGameStateBase::OnRep_ReplicatedHasBegunPlay(); // 0x1439174b0
		// 0x140faad80(NetVarsManager, GetWorld()): an empty COMDAT; no effect.
		UA2FeatureFlagSubsystem* FeatureFlags = GEngine->GetEngineSubsystem<UA2FeatureFlagSubsystem>(); // 0x1454254a0
		FeatureFlags->BindToWorld(GetWorld()); // 0x1453ce970
		// TODO(ida31419 0x1454c3f30): AA2PlayerEntityNetManager for this world (0x1454bcd60) registers its Iris callback 0x1454cae50
		// (packs the players' quaternions, 0x145327f80) on both replication bridges of the world's ReplicationSystem (0x143b77b10 ->
		// 0x141e96070 -> 0x141ec3a20 / 0x141ec3a10, list +0x38, add 0x145495650). AA2PlayerEntityNetManager is not reconstructed yet.
		bPullUpPending = true;
	}
	if (bPullUpPending && NetVarsManager->IsClientDoneSyncing) // +0x84
	{
		GEngine->GetEngineSubsystem<UA2TransitionSubsystem>()->PullUpGame(1.0f); // 0x145425520 / 0x14544b860
		bPullUpPending = false;
	}

	NetVarsManager->TickDataChannel(); // 0x1446f5eb0 (shipping leaves DeltaSeconds in xmm1; the callee doesn't read it)
	if (UAxMassEntitySystem* Mass = GetWorld()->GetSubsystem<UAxMassEntitySystem>()) // 0x14521af80
	{
		Mass->ExecutePostPhysicsProcessors(DeltaSeconds); // 0x14521b820
	}

	// Speaker update budget (UA2AudioSubsystem state is driven from here).
	if (UA2AudioSubsystem* Audio = GetWorld()->GetSubsystem<UA2AudioSubsystem>()) // 0x1453d7830
	{
		++Audio->FramesSinceSort;
		Audio->UpdatesThisFrame = 0;
		APlayerController* PC = Audio->GetWorld()->GetFirstPlayerController(); // 0x144027dc0
		if (PC != nullptr && IsValid(PC))
		{
			APawn* Listener = PC->GetPawnOrSpectator(); // 0x143d15b50
			if (Listener != nullptr && IsValid(Listener))
			{
				if (Audio->FramesSinceSort > 360)
				{
					const FVector ListenerLocation = Listener->GetActorLocation(); // RootComponent(+0x1B0) translation, else ZeroVector
					// 0x145426ac0 = Algo::IntroSort with the predicate capturing ListenerLocation: ascending squared distance to the listener.
					Algo::Sort(Audio->SoundComponents, [ListenerLocation](const UAxSoundComponent* A, const UAxSoundComponent* B)
					{
						return (A->GetComponentLocation() - ListenerLocation).SizeSquared() < (B->GetComponentLocation() - ListenerLocation).SizeSquared();
					});
					Audio->FramesSinceSort = 0;
				}
				// Shipping walks indices 0..50 from the start of the array (byte offsets 0..400 step 8).
				for (int32 Index = 0; Index <= 50; ++Index)
				{
					if (Index >= Audio->SoundComponents.Num() || Audio->UpdatesThisFrame >= Audio->MaxUpdatesPerFrame)
					{
						break;
					}
					UAxSoundComponent* Component = Audio->SoundComponents[Index];
					if (Component != nullptr && IsValid(Component) && Component->UpdatePositionAndOrientation()) // 0x145420fa0
					{
						++Audio->UpdatesThisFrame;
					}
				}
			}
		}
	}

	if (UA2ReplaySystem* ReplaySystem = GetWorld()->GetSubsystem<UA2ReplaySystem>()) // world +0x838 collection
	{
		ReplaySystem->Tick(DeltaSeconds); // 0x145514bf0
	}
}

// 0x14531cd80
FString AAxGameState::FAxTickFunction::DiagnosticMessage()
{
	return TEXT("AAxGameState::FAxTickFunction");
}

// 0x14531cd50
FName AAxGameState::FAxTickFunction::DiagnosticContext(bool bDetailed)
{
	return FName(TEXT("AAxGameState::AxTickFunction"));
}

// vtable slot 62, shipping 0x1454400a0
void AAxGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AAxGameState, ServerTimings);
	DOREPLIFETIME(AAxGameState, ServerCounters);
	DOREPLIFETIME(AAxGameState, ServerActorCount);
	DOREPLIFETIME(AAxGameState, ServerPlayerControllerCount);
	DOREPLIFETIME(AAxGameState, ServerAIControllerCount);
}

// native thunk 0x14531d550
void AAxGameState::EmitOnWorldReadyEvent()
{

	// exec thunk 0x14531d550 inlines the body: ProcessMulticastDelegate (0x14322ca20 -> 0x141364a70, no params)
	OnGameWorldReady.Broadcast(); // +0x300
}

// native thunk 0x14531d8c0
// impl 0x145440860
TArray<AAxPlayerState*> AAxGameState::GetPlayerStates() const
{
	TArray<AAxPlayerState*> Result;
	for (APlayerState* PlayerState : PlayerArray)
	{
		if (AAxPlayerState* AxPlayerState = Cast<AAxPlayerState>(PlayerState))
		{
			Result.Add(AxPlayerState);
		}
	}
	return Result;
}

// native thunk 0x14531db40
void AAxGameState::NotifyReplicatedServerActorCount()
{
	// empty in shipping (exec thunk calls a folded empty function)
}

// native thunk 0x14531db40
void AAxGameState::NotifyReplicatedServerAIControllerCount()
{
	// empty in shipping (exec thunk calls a folded empty function)
}

// native thunk 0x14531db40
void AAxGameState::NotifyReplicatedServerCounters()
{
	// empty in shipping (exec thunk calls a folded empty function)
}

// native thunk 0x14531db40
void AAxGameState::NotifyReplicatedServerPlayerControllerCount()
{
	// empty in shipping (exec thunk calls a folded empty function)
}

// native thunk 0x14531db40
void AAxGameState::NotifyReplicatedServerTimings()
{
	// empty in shipping (exec thunk calls a folded empty function)
}
