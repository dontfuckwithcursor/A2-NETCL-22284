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
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): ExclusionVolumeManagerComponent->GameStateRef = this;
	ReactiveHitManagerComponent = CreateDefaultSubobject<UReactiveHitManagerComponent>(TEXT("Reactive Hit Manager Component"));
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): VoipInputComponent = CreateDefaultSubobject<UVoipInputComponent>(TEXT("Voip Input Component"));
	// 0x1451d34c0[22284] (out-of-line CreateDefaultSubobject<UA2VisibilityRoomManagerComponent> instance): the result is NOT assigned in shipping.
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): CreateDefaultSubobject<UA2VisibilityRoomManagerComponent>(TEXT("Visibility Room Manager Component"));

	SpeakerManagerComponent = CreateDefaultSubobject<UA2SpeakerManagerComponent>(TEXT("SpeakerManagerComponent"));
	AnnouncementManagerComponent = CreateDefaultSubobject<UA2AnnouncementManagerComponent>(TEXT("AnnouncementManagerComponent"));
	SpeakerManagerComponent->AnnouncementManager = AnnouncementManagerComponent;
	GaiaAnnouncerSoundComponent = CreateDefaultSubobject<UA2SoundComponent>(TEXT("GaiaAnnouncerSoundComponent"));
	AnnouncementManagerComponent->GaiaAnnouncerSoundComponent = GaiaAnnouncerSoundComponent;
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

// 0x14543ea70
void AAxGameState::FAxTickFunction::ExecuteTick(float DeltaTime, ELevelTick TickType, ENamedThreads::Type CurrentThread, const FGraphEventRef& MyCompletionGraphEvent)
{
	// shipping tests the byte at +0x8 of the tick function (TickGroup) against 0
	if (Target && TickGroup == TG_PrePhysics)
	{
		if (UAxMassEntitySystem* MassSystem = Target->GetWorld()->GetSubsystem<UAxMassEntitySystem>())
		{
			MassSystem->ExecutePrePhysicsProcessors(DeltaTime); // 0x144e5dcf0[22284]
		}
	}
}

// 0x1453eb700[22284]
void AAxGameState::HandleBeginPlay()
{
	UWorld* World = GetWorld();
	if (World->GetNetMode() != NM_Client || World->IsPlayingReplay())
	{
		UNetVarsManager* NetVarsManager = GetGameInstance()->GetSubsystem<UNetVarsManager>();
		NetVarsManager->InitNetVarSystem(GetWorld(), true);
		UA2FeatureFlagSubsystem* FeatureFlags = GEngine->GetEngineSubsystem<UA2FeatureFlagSubsystem>();
		FeatureFlags->BindToWorld(GetWorld()); // 0x145379f90[22284]
		// 0x140faaeb0: shipping tests a bool query on GetWorld() that is folded to `return false` in this build, so the block always runs.
		{
			UA2TransitionSubsystem* Transition = GEngine->GetEngineSubsystem<UA2TransitionSubsystem>();
			AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld());
			// 0x1453eb7be[22284]: a Transition call is inlined here whose only remaining instruction is a virtual GetWorld() (UObject slot 49); no effect.
			(void)Transition;
			if (LocalPawn)
			{
				LocalPawn->Server_RequestExitLoadingScreen();
			}
		}
	}
	Super::HandleBeginPlay();
}

// 0x1453f1070[22284]
void AAxGameState::OnRep_ReplicatedHasBegunPlay()
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
	Super::OnRep_ReplicatedHasBegunPlay();
}

// 0x1453f8eb0[22284]
void AAxGameState::Tick(float DeltaSeconds)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
	Super::Tick(DeltaSeconds); // 0x143511db0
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
	// TODO: reconstruct from IDA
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



#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// 0x1453f1070[22284]
void AAxGameState::OnRep_ReplicatedHasBegunPlay()
{
	UNetVarsManager* NetVarsManager = GetGameInstance()->GetSubsystem<UNetVarsManager>();
	UWorld* World = GetWorld();
	bool bAuthority = true;
	if (World->GetNetMode() == NM_Client && !GetWorld()->IsPlayingReplay())
	{
		bAuthority = false;
	}
	NetVarsManager->InitNetVarSystem(GetWorld(), bAuthority);
	if (NetVarsManager->IsNetVarSystemReady())
	{
		Super::OnRep_ReplicatedHasBegunPlay();
		GEngine->GetEngineSubsystem<UA2TransitionSubsystem>()->FadeFromBlack(); // inlined body of 0x1453e9810[22284] ("FadeFromBlack", A2TransitionSubsystem.cpp:189)
		UA2TransitionSubsystem* Transition = GEngine->GetEngineSubsystem<UA2TransitionSubsystem>();
		AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld());
		// 0x1453f1070[22284]: the same inlined Transition call (only a virtual GetWorld() remains); no effect.
		(void)Transition;
		if (LocalPawn)
		{
			LocalPawn->Server_RequestExitLoadingScreen();
		}
	}
	else
	{
		bWorldReadyPending = true;
	}
}
// 0x1453f8eb0[22284]
void AAxGameState::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds); // 0x143511db0

	UNetVarsManager* NetVarsManager = GetGameInstance()->GetSubsystem<UNetVarsManager>(); // 0x1434f8f10 / 0x144794cd0
	if (bWorldReadyPending && NetVarsManager->IsNetVarSystemReady())
	{
		// Deferred path of OnRep_ReplicatedHasBegunPlay: NetVars became ready after the replicated begin-play.
		bWorldReadyPending = false;
		AGameStateBase::OnRep_ReplicatedHasBegunPlay(); // 0x1439174b0
		UA2FeatureFlagSubsystem* FeatureFlags = GEngine->GetEngineSubsystem<UA2FeatureFlagSubsystem>(); // 0x1454254a0
		FeatureFlags->BindToWorld(GetWorld()); // 0x145379f90[22284]
		UA2TransitionSubsystem* Transition = GEngine->GetEngineSubsystem<UA2TransitionSubsystem>(); // 0x145425520
		AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld()); // 0x1455b2170
		// 0x1453f8eb0[22284]: Transition->vtable +0x188 (GetWorld), the same no-effect residue as in OnRep_ReplicatedHasBegunPlay.
		(void)Transition;
		if (LocalPawn)
		{
			LocalPawn->Server_RequestExitLoadingScreen(); // UHT caller 0x14534c5a0[22284]
		}
	}

	NetVarsManager->TickDataChannel(); // 0x144679c40[22284] (shipping leaves DeltaSeconds in xmm1; the callee doesn't read it)
	if (UAxMassEntitySystem* Mass = GetWorld()->GetSubsystem<UAxMassEntitySystem>()) // 0x14521af80
	{
		Mass->ExecutePostPhysicsProcessors(DeltaSeconds); // 0x144e5dc60[22284]
	}

	// Speaker update budget (UA2AudioSubsystem state is driven from here).
	if (UA2AudioSubsystem* Audio = GetWorld()->GetSubsystem<UA2AudioSubsystem>())
	{
		++Audio->FramesSinceSort;
		Audio->UpdatesThisFrame = 0;
		if (Audio->UpdateCursor >= Audio->SoundComponents.Num())
		{
			Audio->UpdateCursor = 0;
		}
		APlayerController* PC = Audio->GetWorld()->GetFirstPlayerController();
		if (APawn* Listener = PC ? PC->GetPawnOrSpectator() : nullptr) // 0x143d15b50
		{
			const FVector ListenerLocation = Listener->GetActorLocation(); // RootComponent(+0x1A8) ComponentToWorld translation, else ZeroVector
			if (Audio->FramesSinceSort > 360)
			{
				// 0x1453d1440[22284] = Algo::IntroSort(Data, Num, FIdentityFunctor, Pred) with Pred capturing ListenerLocation by value.
				// Comparator from the partition loops: ascending squared distance of ComponentToWorld translation (+0x1F0..+0x200)
				// to the listener, each term computed as (Component - Listener)^2 in X, Y, Z order.
				Algo::Sort(Audio->SoundComponents, [ListenerLocation](const UA2SoundComponent* A, const UA2SoundComponent* B)
				{
					return (A->GetComponentLocation() - ListenerLocation).SizeSquared() < (B->GetComponentLocation() - ListenerLocation).SizeSquared();
				});
				Audio->FramesSinceSort = 0;
			}
			// Shipping walks indices 0..50 from the start of the array (UpdateCursor is only wrapped above).
			for (int32 Index = 0; Index <= 50; ++Index)
			{
				if (Index >= Audio->SoundComponents.Num() || Audio->UpdatesThisFrame >= Audio->MaxUpdatesPerFrame)
				{
					break;
				}
				// 0x145420fa0; shipping calls through the element without a null check.
				if (Audio->SoundComponents[Index]->UpdateMultiplePositions())
				{
					++Audio->UpdatesThisFrame;
				}
			}
		}
	}

	if (UA2ReplaySystem* ReplaySystem = GetWorld()->GetSubsystem<UA2ReplaySystem>()) // 0x1453d78b0
	{
		ReplaySystem->Tick(DeltaSeconds); // 0x145487560[22284] (bin1 #7)
	}
}
#endif // CL 22284 reference (stubbed)
