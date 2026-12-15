#include "Modules/ModuleManager.h"
#include "Commandlets/Commandlet.h"
#include "UObject/UObjectIterator.h"
#include "UObject/UnrealType.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonWriter.h"
#include "Serialization/JsonSerializer.h"
#include "Misc/FileHelper.h"
#include "A2ReflectionDumpCommandlet.h"

#include "Misc/CoreDelegates.h"
#include "HAL/IConsoleManager.h"
#include "Editor.h"
#include "GameFramework/Actor.h"
#include "Settings/LevelEditorPlaySettings.h"
#include "EngineUtils.h"
#include "AVRPawn.h"
#include "UA2RollbackPlayer.h"
#include "AAxGameState.h"
#include "UA2PlayerEntity.h"
#include "UVRPawnTickPool.h"
#include "UNetVarsManager.h"
#include "UNetVarSystem.h"
#include "Engine/GameInstance.h"
#include "UA2OutOfBoundsComponent.h"
#include "AVRPlayerController.h"
#include "ASpectatorCameraManagerPawn.h"
#include "ASpectatorRenderer.h"
#include "UCameraLoader.h"
#include "ATicketManager.h"
#include "AModuleSlot.h"
#include "UA2PlayerTeamComponent.h"
#include "LuauBinding.h"
#include "lua.h"
#include "UA2ReplaySystem.h"
#include "UReplayBuffer.h"
#include "Misc/Paths.h"
#include "APlayerRenderer.h"
#include "USpectatorCamera.h"
#include "AA2TowBot.h"
#include "ULoadedGameMode.h"
#include "UPrefabComponent.h"
#include "USandboxEngine.h"
#include "UObjectPrefabDefinition.h"
#include "AMinimap.h"
#include "UA2MinimapSubsystem.h"

// Tooling: "A2.MinimapTest start|check" drives the minimap on the standalone PIE world: start = feed the first AMinimap the local pawn's
// overlap (OnOverlapBegin with the pawn's root); check = log the minimap subsystem entries and the minimap's player renderers.
static FAutoConsoleCommand GA2MinimapTestCommand(TEXT("A2.MinimapTest"), TEXT("Drive the minimap overlap on the local PIE pawn"), FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
{
	const bool bStart = Args.Num() > 0 && Args[0] == TEXT("start");
	for (const FWorldContext& Context : GEngine->GetWorldContexts())
	{
		UWorld* World = Context.World();
		if (World == nullptr || Context.WorldType != EWorldType::PIE)
		{
			continue;
		}
		APlayerController* PC = World->GetFirstPlayerController();
		APawn* Pawn = PC ? PC->GetPawn() : nullptr;
		TActorIterator<AMinimap> It(World);
		if (!It || Pawn == nullptr)
		{
			UE_LOG(LogTemp, Warning, TEXT("A2MinimapTest: net=%d no minimap or pawn"), (int32)World->GetNetMode());
			continue;
		}
		AMinimap* Minimap = *It;
		UA2MinimapSubsystem* Subsystem = World->GetSubsystem<UA2MinimapSubsystem>();
		if (bStart)
		{
			Minimap->OnOverlapBegin(nullptr, Pawn, Cast<UPrimitiveComponent>(Pawn->GetRootComponent()), 0, false, FHitResult());
		}
		UE_LOG(LogTemp, Warning, TEXT("A2MinimapTest: net=%d %s %s tick=%d active=%d entries=%d renderers=%d perframe=%d"),
			(int32)World->GetNetMode(), bStart ? TEXT("start") : TEXT("check"), *Minimap->GetName(), (int32)Minimap->IsActorTickEnabled(),
			Subsystem ? Subsystem->ActiveMinimaps : -1, Subsystem ? Subsystem->Entries.Num() : -1, Minimap->PlayerRenderers.Num(), Minimap->EntitiesUpdatedPerFrame);
		if (Subsystem)
		{
			for (const FA2MinimapEntry& Entry : Subsystem->Entries)
			{
				UE_LOG(LogTemp, Warning, TEXT("A2MinimapTest:   entry %s at %s local=%d party=%d friend=%d"), *Entry.PlayerName,
					*Entry.Transform.GetTranslation().ToString(), (int32)Entry.bLocalPlayer, (int32)Entry.bParty, (int32)Entry.bFriend);
			}
		}
		for (AActor* Renderer : Minimap->PlayerRenderers)
		{
			UE_LOG(LogTemp, Warning, TEXT("A2MinimapTest:   renderer %s at %s (minimap at %s)"), *GetNameSafe(Renderer),
				Renderer ? *Renderer->GetActorLocation().ToString() : TEXT("-"), *Minimap->GetActorLocation().ToString());
		}
	}
}));

// Tooling: "A2.PIE" starts a Play-In-Editor session from the console / -ExecCmds (headless PIE smoke tests).
static FAutoConsoleCommand GA2PieCommand(TEXT("A2.PIE"), TEXT("Request a Play In Editor session"), FConsoleCommandDelegate::CreateLambda([]()
{
	if (GEditor)
	{
		FRequestPlaySessionParams Params;
		GEditor->RequestPlaySession(Params);
	}
}));

// Tooling: "A2.PIE2" starts a two-player listen-server Play-In-Editor session in one process (headless multiplayer smoke tests).
static FAutoConsoleCommand GA2Pie2Command(TEXT("A2.PIE2"), TEXT("Request a two-client Play In Editor session against an in-process dedicated server"), FConsoleCommandDelegate::CreateLambda([]()
{
	if (GEditor)
	{
		ULevelEditorPlaySettings* Settings = DuplicateObject<ULevelEditorPlaySettings>(GetDefault<ULevelEditorPlaySettings>(), GetTransientPackage());
		Settings->SetPlayNetMode(EPlayNetMode::PIE_Client);
		Settings->SetPlayNumberOfClients(2);
		Settings->SetRunUnderOneProcess(true);
		FRequestPlaySessionParams Params;
		Params.EditorPlaySettings = Settings;
		GEditor->RequestPlaySession(Params);
	}
}));

// Tooling: "A2.RepCheck" logs every loaded actor class whose replication records come out empty (multiplayer diagnostics).
static FAutoConsoleCommand GA2RepCheckCommand(TEXT("A2.RepCheck"), TEXT("Log actor classes with no replication records"), FConsoleCommandDelegate::CreateLambda([]()
{
	int32 Checked = 0;
	for (TObjectIterator<UClass> It; It; ++It)
	{
		UClass* Class = *It;
		if (!Class->IsChildOf(AActor::StaticClass()) || Class->HasAnyClassFlags(CLASS_Abstract | CLASS_NewerVersionExists))
		{
			continue;
		}
		++Checked;
		Class->SetUpRuntimeReplicationData();
		if (Class->ClassReps.Num() == 0)
		{
			UE_LOG(LogTemp, Warning, TEXT("A2RepCheck: %s has no ClassReps (flags 0x%08x, super %s)"), *Class->GetPathName(), (uint32)Class->ClassFlags,
				*GetNameSafe(Class->GetSuperClass()));
		}
	}
	UE_LOG(LogTemp, Warning, TEXT("A2RepCheck: checked %d actor classes"), Checked);
}));

// Tooling: "A2.PawnDump" logs each PIE world's VR pawns (multiplayer movement diagnostics).
static FAutoConsoleCommand GA2PawnDumpCommand(TEXT("A2.PawnDump"), TEXT("Log the VR pawns of every PIE world"), FConsoleCommandDelegate::CreateLambda([]()
{
	for (const FWorldContext& Context : GEngine->GetWorldContexts())
	{
		UWorld* World = Context.World();
		if (World == nullptr || Context.WorldType != EWorldType::PIE)
		{
			continue;
		}
		const AAxGameState* GameState = Cast<AAxGameState>(World->GetGameState());
		const UVRPawnTickPool* Pool = World->GetSubsystem<UVRPawnTickPool>();
		const UNetVarsManager* NetVars = World->GetGameInstance() ? World->GetGameInstance()->GetSubsystem<UNetVarsManager>() : nullptr;
		UE_LOG(LogTemp, Warning, TEXT("A2PawnDump: net=%d gamestate=%s axtick=%d pool=%d worldbegun=%d gsbegun=%d gstick=%d repbegun=%d pending=%d netvarsready=%d synced=%d"),
			(int32)World->GetNetMode(), *GetNameSafe(World->GetGameState()),
			GameState ? (int32)GameState->AxTickFunction.IsTickFunctionRegistered() : -1, Pool ? Pool->Entries.Num() : -1,
			(int32)World->GetBegunPlay(), GameState ? (int32)GameState->HasActorBegunPlay() : -1,
			GameState ? (int32)GameState->PrimaryActorTick.IsTickFunctionRegistered() : -1,
			World->GetGameState() ? (int32)World->GetGameState()->HasMatchStarted() : -1,
			GameState ? (int32)GameState->bWorldReadyPending : -1,
			(NetVars && NetVars->netVarSystem) ? (int32)NetVars->netVarSystem->bIsReady : -1, NetVars ? (int32)NetVars->IsClientDoneSyncing : -1);
		for (TActorIterator<AVRPawn> It(World); It; ++It)
		{
			AVRPawn* Pawn = *It;
			const UA2RollbackPlayer* Rollback = Pawn->RollbackPlayerComponent;
			UE_LOG(LogTemp, Warning, TEXT("A2PawnDump: net=%d %s role=%d local=%d tick=%d ctrl=%s pos=%s rbpos=%s"),
				(int32)World->GetNetMode(), *Pawn->GetName(), (int32)Pawn->GetLocalRole(), Pawn->IsLocallyControlled(), Pawn->IsActorTickEnabled(),
				*GetNameSafe(Pawn->GetController()), *Pawn->GetActorLocation().ToString(),
				Rollback ? *Rollback->State.Position.ToString() : TEXT("none"));
			if (const UA2PlayerEntity* Entity = Pawn->entity)
			{
				UE_LOG(LogTemp, Warning, TEXT("A2PawnDump:   entity reproot=%s ts=%d"), *FVector(Entity->FrequentDataReplicationOnly.root.position).ToString(),
					Entity->FrequentDataReplicationOnly.timestamp.seconds);
			}
		}
	}
}));

// Tooling: "A2.OOBTest start|check" drives the out-of-bounds flow on the local PIE pawn: start = lose every gravity modifier and hold
// the right big booster; check = log the component state and the tow bot.
static FAutoConsoleCommand GA2OOBTestCommand(TEXT("A2.OOBTest"), TEXT("Drive the out-of-bounds / tow bot flow on the local PIE pawn"), FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
{
	const bool bStart = Args.Num() > 0 && Args[0] == TEXT("start");
	for (const FWorldContext& Context : GEngine->GetWorldContexts())
	{
		UWorld* World = Context.World();
		if (World == nullptr || Context.WorldType != EWorldType::PIE)
		{
			continue;
		}
		for (TActorIterator<AVRPawn> It(World); It; ++It)
		{
			AVRPawn* Pawn = *It;
			UA2OutOfBoundsComponent* OOB = Pawn->OutOfBoundsComponent;
			AVRPlayerController* PC = Cast<AVRPlayerController>(Pawn->GetController());
			if (!Pawn->IsLocallyControlled() || OOB == nullptr || PC == nullptr)
			{
				continue;
			}
			if (bStart)
			{
				OOB->OnGravityModifiersChanged(TArray<FA2Gravity>());
				PC->ControllerState.bRightBigBooster = true;
			}
			UE_LOG(LogTemp, Warning, TEXT("A2OOB: %s %s mode=%d zone=%d tick=%d duration=%.2f hold=%.2f towbot=%s"), bStart ? TEXT("start") : TEXT("check"),
				*Pawn->GetName(), (int32)OOB->OutOfBoundsMode, (int32)OOB->ActiveZoneType, (int32)OOB->IsComponentTickEnabled(),
				OOB->OutOfBoundsDuration, OOB->SummonTowBotDuration, *GetNameSafe(OOB->GetTowBot()));
		}
	}
}));

// Tooling: "A2.Spectate start" switches the local PIE player to the spectator pawn (the server RPC the spectator UI sends);
// "A2.Spectate check" logs the spectator pawns and renderers; "A2.Spectate camera <id>" activates a loaded camera script.
static FAutoConsoleCommand GA2SpectateCommand(TEXT("A2.Spectate"), TEXT("Switch the local PIE player to spectator, or log the spectator actors"), FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
{
	const bool bStart = Args.Num() > 0 && Args[0] == TEXT("start");
	for (const FWorldContext& Context : GEngine->GetWorldContexts())
	{
		UWorld* World = Context.World();
		if (World == nullptr || Context.WorldType != EWorldType::PIE)
		{
			continue;
		}
		if (Args.Num() > 2 && Args[0] == TEXT("lua"))
		{
			// "A2.Spectate lua <camera id> <code>" runs code in that camera script's environment and logs errors.
			TArray<FString> CodeParts(Args);
			CodeParts.RemoveAt(0, 2);
			const FString Code = FString::Join(CodeParts, TEXT(" "));
			for (TActorIterator<ASpectatorCameraManagerPawn> It(World); It; ++It)
			{
				UCameraLoader* Loader = It->FindComponentByClass<UCameraLoader>();
				if (Loader == nullptr)
				{
					continue;
				}
				for (FCameraLoaderEntry& Entry : Loader->GetLoadedCameras())
				{
					if (Entry.Binding.Name != Args[1] || Entry.L == nullptr)
					{
						continue;
					}
					lua_State* L = Entry.L;
					lua_getref(L, Entry.EnvRef);
					FString Error;
					if (!LuauBinding::LoadChunk(L, TEXT("A2DevTools"), Code, -1, Error))
					{
						UE_LOG(LogTemp, Warning, TEXT("A2SpectateLua: compile error %s"), *Error);
					}
					else if (lua_pcall(L, 0, 0, 0) != 0)
					{
						UE_LOG(LogTemp, Warning, TEXT("A2SpectateLua: error %s"), UTF8_TO_TCHAR(lua_tostring(L, -1)));
						lua_pop(L, 1);
					}
					else
					{
						UE_LOG(LogTemp, Warning, TEXT("A2SpectateLua: ok"));
					}
					lua_pop(L, 1);
				}
			}
			continue;
		}
		if (Args.Num() > 1 && Args[0] == TEXT("camera"))
		{
			for (TActorIterator<ASpectatorCameraManagerPawn> It(World); It; ++It)
			{
				UCameraLoader* Loader = It->FindComponentByClass<UCameraLoader>();
				if (Loader == nullptr)
				{
					continue;
				}
				for (FCameraLoaderEntry& Entry : Loader->GetLoadedCameras())
				{
					if (Entry.Binding.Name == Args[1])
					{
						UE_LOG(LogTemp, Warning, TEXT("A2Spectate: camera %s"), *Entry.Binding.Name);
						It->SetActiveCamera(Cast<USpectatorCamera>(Entry.Component), Entry.Binding.Name, 0.5f, 0.5f, 0.5f, World);
					}
				}
			}
			continue;
		}
		if (bStart)
		{
			for (TActorIterator<AVRPawn> It(World); It; ++It)
			{
				AVRPlayerController* PC = Cast<AVRPlayerController>(It->GetController());
				if (It->IsLocallyControlled() && PC != nullptr)
				{
					UE_LOG(LogTemp, Warning, TEXT("A2Spectate: %s -> spectator"), *It->GetName());
					It->Server_AttemptTakeOwnershipOfSpectatorManager(PC);
					break;
				}
			}
			continue;
		}
		for (TActorIterator<ASpectatorCameraManagerPawn> It(World); It; ++It)
		{
			UE_LOG(LogTemp, Warning, TEXT("A2Spectate: pawn %s loc=%s controller=%s camera=%s"), *It->GetName(), *It->GetActorLocation().ToString(),
				*GetNameSafe(It->GetController()), *GetNameSafe(It->activeCamera));
		}
		for (TActorIterator<ASpectatorRenderer> It(World); It; ++It)
		{
			UE_LOG(LogTemp, Warning, TEXT("A2Spectate: renderer %s loc=%s local=%d owner=%s"), *It->GetName(), *It->GetActorLocation().ToString(),
				(int32)It->bIsLocalPlayer, *GetNameSafe(It->GetOwner()));
		}
		UE_LOG(LogTemp, Warning, TEXT("A2Spectate: VR pawns=%d"), (int32)[World]{ int32 N = 0; for (TActorIterator<AVRPawn> It(World); It; ++It) { ++N; } return N; }());
	}
}));

// Tooling: "A2.ReplayCheck" logs the live replay buffer (size, frame count) and decodes its newest frame.
static FAutoConsoleCommand GA2ReplayCheckCommand(TEXT("A2.ReplayCheck"), TEXT("Log the live replay buffer and decode its newest frame"), FConsoleCommandDelegate::CreateLambda([]()
{
	for (const FWorldContext& Context : GEngine->GetWorldContexts())
	{
		UWorld* World = Context.World();
		UA2ReplaySystem* ReplaySystem = World != nullptr && Context.WorldType == EWorldType::PIE ? World->GetSubsystem<UA2ReplaySystem>() : nullptr;
		if (ReplaySystem == nullptr || ReplaySystem->LiveBuffer == nullptr)
		{
			continue;
		}
		UReplayBuffer* Buffer = ReplaySystem->LiveBuffer;
		const FReplayFrame Frame = Buffer->GetFrameAtTimestampCopy(Buffer->GetEndTime(), false);
		UE_LOG(LogTemp, Warning, TEXT("A2ReplayCheck: duration=%.2f newest: version=%d players=%d spectators=%d balls=%d time=%s"),
			Buffer->GetDurationSeconds(), (int32)Frame.ReplayVersion, Frame.Players.Num(), Frame.Spectators.Num(), Frame.Balls.Num(), *Frame.Time.ToString());
	}
}));

// Tooling: "A2.ReplayFile start|stop|load|check" records the session to a replay file, loads the newest replay file for playback and
// logs the playback renderers.
static FAutoConsoleCommand GA2ReplayFileCommand(TEXT("A2.ReplayFile"), TEXT("start|stop|load|check: file replay recording and playback"), FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
{
	const FString Mode = Args.Num() > 0 ? Args[0] : FString(TEXT("check"));
	for (const FWorldContext& Context : GEngine->GetWorldContexts())
	{
		UWorld* World = Context.World();
		UA2ReplaySystem* ReplaySystem = World != nullptr && Context.WorldType == EWorldType::PIE ? World->GetSubsystem<UA2ReplaySystem>() : nullptr;
		if (ReplaySystem == nullptr)
		{
			continue;
		}
		if (Mode == TEXT("start"))
		{
			ReplaySystem->StartRecordingToFile(UA2ReplaySystem::GetNewReplayFileName());
		}
		else if (Mode == TEXT("stop"))
		{
			ReplaySystem->StopRecordingToFile();
		}
		else if (Mode == TEXT("load"))
		{
			TArray<FString> Files = UA2ReplaySystem::FindReplayFiles();
			Files.Sort();
			if (Files.Num() > 0)
			{
				const FString Path = FPaths::Combine(UA2ReplaySystem::GetReplayDirectory(), Files.Last());
				UE_LOG(LogTemp, Warning, TEXT("A2ReplayFile: loading %s"), *Path);
				ReplaySystem->LoadReplay(Path);
			}
		}
		UE_LOG(LogTemp, Warning, TEXT("A2ReplayFile: %s playback=%d players=%d spectators=%d balls=%d beacons=%d"), *Mode, ReplaySystem->PlaybackReplays.Num(),
			ReplaySystem->PlayerRenderers.Num(), ReplaySystem->SpectatorRenderers.Num(), ReplaySystem->BallRenderers.Num(), ReplaySystem->BeaconRenderers.Num());
		for (UReplayBuffer* Replay : ReplaySystem->PlaybackReplays)
		{
			UE_LOG(LogTemp, Warning, TEXT("A2ReplayFile:   replay duration=%.2f playing=%d"), Replay->GetDurationSeconds(), (int32)Replay->bIsPlaying);
		}
		for (APlayerRenderer* Renderer : ReplaySystem->PlayerRenderers)
		{
			UE_LOG(LogTemp, Warning, TEXT("A2ReplayFile:   player renderer %s loc=%s"), *GetNameSafe(Renderer), Renderer ? *Renderer->GetActorLocation().ToString() : TEXT("-"));
		}
		int32 Shown = 0;
		for (AActor* Ball : ReplaySystem->BallRenderers)
		{
			if (Shown++ < 3)
			{
				UE_LOG(LogTemp, Warning, TEXT("A2ReplayFile:   ball renderer %s loc=%s"), *GetNameSafe(Ball), Ball ? *Ball->GetActorLocation().ToString() : TEXT("-"));
			}
		}
	}
}));

// Tooling: "A2.Ticket list" logs the PIE ticket managers; "A2.Ticket join <index> <team>" gives the local pawn's team component a ticket
// on that manager (GiveAndCheckTicket) and logs the result; "A2.Ticket clear <index>" clears its team (HandleClearTeam).
static FAutoConsoleCommand GA2TicketCommand(TEXT("A2.Ticket"), TEXT("Exercise the ticket managers with the local pawn"), FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
{
	for (const FWorldContext& Context : GEngine->GetWorldContexts())
	{
		UWorld* World = Context.World();
		if (Context.WorldType != EWorldType::PIE || World == nullptr || World->GetNetMode() == NM_Client)
		{
			continue;
		}
		AVRPawn* LocalPawn = nullptr;
		for (TActorIterator<AVRPawn> It(World); It; ++It)
		{
			if (It->IsLocallyControlled())
			{
				LocalPawn = *It;
				break;
			}
		}
		TArray<ATicketManager*> Managers;
		for (TActorIterator<ATicketManager> It(World); It; ++It)
		{
			Managers.Add(*It);
		}
		auto Dump = [](int32 Index, ATicketManager* Manager)
		{
			FString Teams;
			for (const FText& Text : Manager->TeamDisplayStrings)
			{
				Teams += Text.ToString().Replace(TEXT("\n"), TEXT(" | ")) + TEXT(" || ");
			}
			UE_LOG(LogTemp, Warning, TEXT("A2Ticket: [%d] %s slot=%s verified=%d teams=%d display=%s"), Index, *Manager->GetName(), *Manager->SlotID,
				Manager->VerifiedTicketHolders.Num(), Manager->TeamSizes.Num(), *Teams);
		};
		const int32 Index = Args.Num() > 1 ? FCString::Atoi(*Args[1]) : -1;
		if (Args.Num() > 0 && Args[0] == TEXT("list"))
		{
			for (int32 I = 0; I < Managers.Num(); ++I)
			{
				Dump(I, Managers[I]);
			}
		}
		else if (Managers.IsValidIndex(Index) && LocalPawn != nullptr && LocalPawn->TeamComponent != nullptr)
		{
			const TScriptInterface<ITicketHolder> Holder(LocalPawn->TeamComponent);
			if (Args[0] == TEXT("join") && Args.Num() > 2)
			{
				const bool bResult = Managers[Index]->GiveAndCheckTicket(Holder, FCString::Atoi(*Args[2]), false, false);
				UE_LOG(LogTemp, Warning, TEXT("A2Ticket: join -> %d team=%d ticket=%d slot=%s"), (int32)bResult, (int32)Holder->I_GetPawnTeamIndex(),
					Holder->I_GetPawnCurrentTicket(), *GetNameSafe(Holder->I_GetGameModeSlot()));
			}
			else if (Args[0] == TEXT("clear"))
			{
				const bool bResult = Managers[Index]->HandleClearTeam(Holder, true, false, false, true);
				UE_LOG(LogTemp, Warning, TEXT("A2Ticket: clear -> %d team=%d ticket=%d"), (int32)bResult, (int32)Holder->I_GetPawnTeamIndex(), Holder->I_GetPawnCurrentTicket());
			}
			Dump(Index, Managers[Index]);
		}
	}
}));

// Tooling: "A2.GamemodeDump <SlotID>" logs the prefabs a loaded gamemode spawned (actor class and object id).
static FAutoConsoleCommand GA2GamemodeDumpCommand(TEXT("A2.GamemodeDump"), TEXT("Log the spawned prefabs of the gamemode attached to a slot"), FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
{
	for (TObjectIterator<ULoadedGameMode> It; It; ++It)
	{
		ULoadedGameMode* Gamemode = *It;
		if (Args.Num() == 0 || Gamemode->SlotIDString != Args[0] || Gamemode->GetWorld() == nullptr || Gamemode->GetWorld()->WorldType != EWorldType::PIE)
		{
			continue;
		}
		for (UPrefabComponent* Prefab : Gamemode->loadedPrefabs)
		{
			UE_LOG(LogTemp, Warning, TEXT("A2GMDump: %s %s %s"), *Gamemode->SlotIDString, Prefab ? *GetNameSafe(Prefab->GetOwner()) : TEXT("null"),
				Prefab ? *Prefab->NetworkGUId.ID.ToString(EGuidFormats::DigitsWithHyphens) : TEXT("-"));
		}
	}
	for (const FWorldContext& Context : GEngine->GetWorldContexts())
	{
		if (Context.WorldType != EWorldType::PIE || Context.World() == nullptr)
		{
			continue;
		}
		for (TActorIterator<AActor> It(Context.World()); It; ++It)
		{
			const FString ClassName = It->GetClass()->GetName();
			if (Args.Num() > 1 && ClassName.Contains(Args[1]))
			{
				UPrefabComponent* Prefab = It->FindComponentByClass<UPrefabComponent>();
				UE_LOG(LogTemp, Warning, TEXT("A2GMDump: actor %s class %s prefab=%d gm=%s"), *It->GetName(), *ClassName, Prefab != nullptr,
					Prefab ? *GetNameSafe(Prefab->Gamemode) : TEXT("-"));
			}
		}
	}
}));

// Tooling: "A2.PrefabType <UniqueID>..." logs how each prefab type resolves in the PIE sandbox engine.
static FAutoConsoleCommand GA2PrefabTypeCommand(TEXT("A2.PrefabType"), TEXT("Log the prefab definitions of the given unique ids"), FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
{
	for (const FWorldContext& Context : GEngine->GetWorldContexts())
	{
		if (Context.WorldType != EWorldType::PIE || Context.World() == nullptr)
		{
			continue;
		}
		USandboxEngine* Engine = Context.World()->GetSubsystem<USandboxEngine>();
		if (Engine == nullptr)
		{
			continue;
		}
		UE_LOG(LogTemp, Warning, TEXT("A2Prefab: %d types, authority=%d"), Engine->prefabTypes.Num(), (int32)Engine->isAuthority);
		for (const FString& Arg : Args)
		{
			const TObjectPtr<UObjectPrefabDefinition>* Definition = Engine->prefabTypes.Find(FName(*Arg));
			UClass* Class = Definition && *Definition ? (*Definition)->Blueprint.Get() : nullptr;
			UE_LOG(LogTemp, Warning, TEXT("A2Prefab: %s def=%s class=%s actor=%d"), *Arg, Definition ? *GetPathNameSafe(*Definition) : TEXT("none"),
				*GetPathNameSafe(Class), Class ? (int32)Class->IsChildOf(AActor::StaticClass()) : -1);
		}
	}
}));

// Tooling: "-A2DumpReflection=<path>" dumps the native reflection as soon as every module has loaded (before UEngine::Init,
// so no content, world or subsystem is needed) and exits. Same output as the A2ReflectionDump commandlet.
void A2DumpOffsets(const FString& Path); // A2OffsetDump.cpp (generated)

class FA2DevToolsModule : public FDefaultModuleImpl
{
public:
	virtual void StartupModule() override
	{
		FString Out;
		if (FParse::Value(FCommandLine::Get(), TEXT("A2DumpReflection="), Out))
		{
			FCoreDelegates::OnAllModuleLoadingPhasesComplete.AddLambda([Out]()
			{
				GetMutableDefault<UA2ReflectionDumpCommandlet>()->Main(FString(TEXT("out=")) + Out);
				FPlatformMisc::RequestExit(true);
			});
		}
		if (FParse::Value(FCommandLine::Get(), TEXT("A2DumpOffsets="), Out))
		{
			A2DumpOffsets(Out);
			FPlatformMisc::RequestExit(true);
		}
	}
};
IMPLEMENT_MODULE(FA2DevToolsModule, A2DevTools);

int32 UA2ReflectionDumpCommandlet::Main(const FString& Params)
{
	FString Out;
	if (!FParse::Value(*Params, TEXT("out="), Out)) { Out = FPaths::ProjectSavedDir() / TEXT("stock_reflection.json"); }
	TSharedRef<FJsonObject> Root = MakeShared<FJsonObject>();
	auto Props = [](const UStruct* S)
	{
		TArray<TSharedPtr<FJsonValue>> A;
		for (TFieldIterator<FProperty> It(S, EFieldIteratorFlags::ExcludeSuper); It; ++It)
		{
			TSharedRef<FJsonObject> P = MakeShared<FJsonObject>();
			P->SetStringField(TEXT("name"), It->GetName());
			P->SetStringField(TEXT("type"), It->GetClass()->GetName());
			P->SetNumberField(TEXT("offset"), It->GetOffset_ForInternal());
			P->SetNumberField(TEXT("size"), It->GetSize());
			P->SetNumberField(TEXT("array_dim"), It->ArrayDim);
			P->SetStringField(TEXT("flags"), FString::Printf(TEXT("%llu"), (uint64)It->PropertyFlags));
			P->SetBoolField(TEXT("editor_only"), It->IsEditorOnlyProperty());
			A.Add(MakeShared<FJsonValueObject>(P));
		}
		return A;
	};
	auto Rec = [&](const UStruct* S, const TCHAR* Kind)
	{
		TSharedRef<FJsonObject> O = MakeShared<FJsonObject>();
		O->SetStringField(TEXT("kind"), Kind);
		O->SetStringField(TEXT("super"), S->GetSuperStruct() ? S->GetSuperStruct()->GetName() : FString());
		O->SetNumberField(TEXT("size"), S->GetPropertiesSize());
		O->SetArrayField(TEXT("properties"), Props(S));
		if (const UClass* C = Cast<UClass>(S))
		{
			TArray<TSharedPtr<FJsonValue>> F;
			for (TFieldIterator<UFunction> It(C, EFieldIteratorFlags::ExcludeSuper); It; ++It)
			{
				F.Add(MakeShared<FJsonValueString>(It->GetName()));
			}
			O->SetArrayField(TEXT("functions"), F);
		}
		Root->SetObjectField(S->GetPathName(), O);
	};
	int32 N = 0;
	for (TObjectIterator<UClass> It; It; ++It)
	{
		if (It->HasAnyClassFlags(CLASS_Native) && It->GetOutermost()->GetName().StartsWith(TEXT("/Script/"))) { Rec(*It, TEXT("class")); ++N; }
	}
	for (TObjectIterator<UScriptStruct> It; It; ++It)
	{
		if ((It->StructFlags & STRUCT_Native) && It->GetOutermost()->GetName().StartsWith(TEXT("/Script/"))) { Rec(*It, TEXT("struct")); ++N; }
	}
	for (TObjectIterator<UEnum> It; It; ++It)
	{
		if (!It->GetOutermost()->GetName().StartsWith(TEXT("/Script/"))) { continue; }
		TSharedRef<FJsonObject> O = MakeShared<FJsonObject>();
		O->SetStringField(TEXT("kind"), TEXT("enum"));
		TArray<TSharedPtr<FJsonValue>> E;
		for (int32 i = 0; i < It->NumEnums(); ++i)
		{
			E.Add(MakeShared<FJsonValueString>(FString::Printf(TEXT("%s=%lld"), *It->GetNameStringByIndex(i), It->GetValueByIndex(i))));
		}
		O->SetArrayField(TEXT("entries"), E);
		Root->SetObjectField(It->GetPathName(), O);
		++N;
	}
	FString Txt;
	TSharedRef<TJsonWriter<>> W = TJsonWriterFactory<>::Create(&Txt);
	FJsonSerializer::Serialize(Root, W);
	FFileHelper::SaveStringToFile(Txt, *Out);
	UE_LOG(LogTemp, Display, TEXT("A2ReflectionDump: %d types -> %s"), N, *Out);
	return 0;
}
