// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446b2f20); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446f8f00); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14534c640): owned function CHANGED since CL 22284 (0x145303290); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454fdd90): cited-game function CHANGED since CL 22284 (0x145470390); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145477600); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1454851fd); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1455134b0): cited-game function CHANGED since CL 22284 (0x1454855c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14548f760); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done: all 11 UFUNCTIONs, ctor 0x1454e48e0, BeginPlay 0x14545b280[22284], Tick 0x145486350[22284], GetLifetimeReplicatedProps 0x1454670f0[22284]
// NOTE:   (push-based ActivePlayers), game virtuals 227-232 (see header), IA2OwningConnectionInterface +0x10 0x145472e00[22284].
// NOTE: Six UFUNCTIONs are virtual in shipping (exec thunks call them through vtable +0x718..+0x738), so they are declared virtual.
// NOTE: Slot 227 0x1454fdd90 is COMDAT-folded with AA2ProgressionButtonActor::OnLocalQuestUpdated; the 0x1446F8F00[22284] prefab call is the
// NOTE:   same UPrefabLODSystem::SetPrefabHidden call as there.
// NOTE: 0x14548f760[22284] / 0x145477600[22284] are non-reflected UA2TimedQuestUserWidget members in shipping (only this class calls them); they are
// NOTE:   file-static helpers here (UpdateWidgetPlayerEntry / RemoveInvalidWidgetEntries) and only use the widget's public UPROPERTYs.
// NOTE: 0x1455c3f30 = "net mode is Standalone or ListenServer": the server calls OnRep_ActivePlayers itself with the old array.
// NOTE: Slot 84 0x1453034a0[22284] is the UHT push-model rep-index FName init (generated, not reconstructed).
#include "AA2TimedQuestActor.h"
#include "UA2CosmeticLoadout.h"
#include "Net/Core/PushModel/PushModel.h"
#include "USandboxEngine.h"
#include "UPrefabLODSystem.h"
#include "AAxPlayerState.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"
#include "UA2GlyphMeshComponent.h"
#include "UA2GameObjectSceneManagerComponent.h"
#include "UA2QuestProgressComponent.h"
// #include "UA2TimedQuestUserWidget.h"  // CL 31419: UA2TimedQuestUserWidget removed; TODO(ida31419): reconstruct the users from the 31419 binary
#include "UPrefabComponent.h"
#include "Components/ScrollBox.h"
#include "Components/TextBlock.h"
#include "Components/WidgetComponent.h"
#include "Engine/World.h"
#include "GameFramework/GameStateBase.h"
#include "Misc/ScopeLock.h"

// 0x1454e48e0
AA2TimedQuestActor::AA2TimedQuestActor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	// CL 31419: no widget and no unique-client name; bGlyphMeshRegistered (+0x2B8), UniqueClientPawn, UniqueClientTime and
	// bUniqueClientTimerRunning start cleared (member initializers)

	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	RootSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = RootSceneComponent;
	RootSceneComponent->SetMobility(EComponentMobility::Movable);

	// CL 31419: the "Widget" UWidgetComponent subobject is gone

	QuestProgressComponent = CreateDefaultSubobject<UA2QuestProgressComponent>(TEXT("QuestProgress"));

	GlyphMeshComponent = CreateDefaultSubobject<UA2GlyphMeshComponent>(TEXT("GlyphMesh"));
	GlyphMeshComponent->SetMobility(EComponentMobility::Movable);
	GlyphMeshComponent->SetupAttachment(RootComponent);
	GlyphMeshComponent->QuestProgressComponent = QuestProgressComponent;

	bReplicates = true;
}
// slot 114, 0x1454ed2e0
void AA2TimedQuestActor::BeginPlay()
{
	Super::BeginPlay(); // 0x1434e8890
	UA2GameObjectSceneManagerComponent::RegisterGameObjectNoManager(GlyphMeshComponent, true); // 0x1454824b0 (+0x2D0)
	bGlyphMeshRegistered = true; // +0x2B8
	QuestProgressComponent->OnLocalQuestUpdated.AddDynamic(this, &AA2TimedQuestActor::OnLocalQuestUpdated); // +0x2D8, delegate +0xA8
}
// slot 158, 0x145513b50
void AA2TimedQuestActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds); // 0x143511db0
	if (bUniqueClientTimerRunning) // +0x2EC
	{
		TickUniqueClientTimer(DeltaSeconds); // vtable +0x738
		if (bUniqueClientTimerRunning)
		{
			return;
		}
	}
	SetActorTickEnabled(false); // vtable +0x480
}
// slot 231, 0x14179f800
void AA2TimedQuestActor::TickUniqueClientTimer(float DeltaSeconds)
{
	UniqueClientTime += DeltaSeconds; // +0x2E8
}
// slot 228, 0x1454f16f0
void AA2TimedQuestActor::CompleteQuestFromUniqueClientInteraction()
{
	if (UniqueClientPawn != nullptr) // +0x2E0
	{
		bUniqueClientTimerRunning = false;
		QuestProgressComponent->SetProgressFromLocalClient(UniqueClientPawn, 0); // 0x144713360
		UniqueClientPawn = nullptr;
	}
}

// slot 229, 0x1454f5630 (identical code folded with StopTimerFromUniqueClient, slot 230)
void AA2TimedQuestActor::FailQuestFromUniqueClient()
{
	bUniqueClientTimerRunning = false; // +0x2EC
	UniqueClientPawn = nullptr;        // +0x2E0
}

// native thunk 0x14534d480 -> vtable +0x718 (slot 227), 0x1454fdf50
void AA2TimedQuestActor::OnLocalQuestUpdated(const FAARuntimeQuestState& Quest)
{
	const bool bQuestActive = Quest.State != EA2QuestState(0);
	if (UPrefabComponent* PrefabComponent = FindComponentByClass<UPrefabComponent>())
	{
		// 0x1446b2f20[22284] = World->GetSubsystem<USandboxEngine>(); LODSystem (+0xD8)->SetPrefabHidden (0x1446f8f00[22284]); no null checks in shipping
		GetWorld()->GetSubsystem<USandboxEngine>()->LODSystem->SetPrefabHidden(PrefabComponent, !bQuestActive);
	}
	else
	{
		SetActorHiddenInGame(!bQuestActive);
	}
	SetActorEnableCollision(bQuestActive);
}

// native thunk 0x14534e180, impl 0x1455134b0 (jumps to the interface I-vtable +0x10 with the same arguments)
void AA2TimedQuestActor::StartTimerLocallyForUniqueClient(AVRPawn* Pawn, uint8 Argument)
{
	OnClientOwningConnectionInteraction(Pawn, Argument);
}

// I-vtable +0x10, 0x1455019c0
void AA2TimedQuestActor::OnClientOwningConnectionInteraction(AVRPawn* InstigatorPawn, uint8 Argument)
{
	UniqueClientPawn = InstigatorPawn; // +0x2E0
	UniqueClientTime = 0.f;           // +0x2E8
	bUniqueClientTimerRunning = true; // +0x2EC
	SetActorTickEnabled(true);        // vtable +0x480
}
// native thunk 0x143d84c20 -> vtable +0x730 (slot 230), 0x1454f5630
void AA2TimedQuestActor::StopTimerFromUniqueClient()
{
	bUniqueClientTimerRunning = false; // +0x2EC
	UniqueClientPawn = nullptr;        // +0x2E0
}

// native thunk 0x14534e4f0, impl 0x1455137a0
void AA2TimedQuestActor::TestUniqueClientInteraction()
{
	if (GetWorld() != nullptr)
	{
		if (AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld()))
		{
			// 0x145485ffc[22284]: IsValid(PlayerController) after the Cast (RF_MirroredGarbage test)
			AVRPlayerController* PlayerController = Cast<AVRPlayerController>(LocalPawn->GetController());
			if (IsValid(PlayerController))
			{
				PlayerController->Client_OwningConnectionInteraction(this, 0);
			}
		}
	}
}

// native thunk 0x144bfed90
UA2CosmeticLoadout* AA2TimedQuestActor::GetCosmeticLoadout() const
{
	return CosmeticLoadout; // 0x140fb7c60 (shared: interface this +0x20)
}

// IGlyphMeshInterface +0x10, 0x145510640 (folded): the difficulty's ones and tens digits go into the PlayerId vec2 parameter
void AA2TimedQuestActor::SetGlyphDifficulty(int32 Difficulty)
{
	GetCosmeticLoadout()->SetMaterialVector2Parameter(EA2CosmeticMaterialVec2Param::PlayerId, FVector2D((float)(Difficulty % 10), (float)(Difficulty / 10))); // 0x145416540
}
// IGlyphMeshInterface +0x18, 0x1455105e0 (folded)
void AA2TimedQuestActor::SetGlyphIndex(int32 GlyphIndex)
{
	GetCosmeticLoadout()->SetMaterialScalarParameter(EA2CosmeticMaterialScalarParam::PatternTextureIndex, (float)GlyphIndex); // 0x145416530
}
// IGlyphMeshInterface +0x20, 0x145510610 (folded)
void AA2TimedQuestActor::SetGlyphColor(const FLinearColor& Color)
{
	GetCosmeticLoadout()->SetMaterialVector4ParameterWithLinearColor(EA2CosmeticMaterialVec4Param::Color1, Color); // 0x145416580
}

#if 0 // CL 31419: the CL 22284 reconstruction below has no 31419 counterpart under the same name
       // (UFUNCTION/type renamed or removed). Kept as reference for the 31419 equivalent; not compiled.
// 0x1454670f0[22284]
void AA2TimedQuestActor::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	FDoRepLifetimeParams Params;
	Params.bIsPushBased = true;
	DOREPLIFETIME_WITH_PARAMS_FAST(AA2TimedQuestActor, ActivePlayers, Params);
}
// native thunk 0x145303640[22284], impl 0x14545ed40[22284]
void AA2TimedQuestActor::CompleteQuestFromServerInteraction(AVRPawn* Pawn)
{
	FScopeLock Lock(&ActivePlayersLock);

	TArray<FA2TimedQuestActivePlayer> OldActivePlayers;
	if (IsStandaloneOrListenServer(this))
	{
		OldActivePlayers = ActivePlayers;
	}

	const int32 Index = ActivePlayers.IndexOfByPredicate([Pawn](const FA2TimedQuestActivePlayer& Player) { return Player.VRPawn == Pawn; });
	if (Index != INDEX_NONE)
	{
		QuestProgressComponent->SetProgressFromServer(Pawn, 0); // out-of-line copy 0x144691710[22284]
		ActivePlayers.RemoveAt(Index);
		MARK_PROPERTY_DIRTY_FROM_NAME(AA2TimedQuestActor, ActivePlayers, this);
	}

	if (IsStandaloneOrListenServer(this))
	{
		OnRep_ActivePlayers(OldActivePlayers);
	}
}
// native thunk 0x1453036d0[22284] -> vtable +0x720 (slot 228), 0x145463be0[22284]
void AA2TimedQuestActor::FailQuestFromServer(AVRPawn* Pawn)
{
	FScopeLock Lock(&ActivePlayersLock);

	TArray<FA2TimedQuestActivePlayer> OldActivePlayers;
	if (IsStandaloneOrListenServer(this))
	{
		OldActivePlayers = ActivePlayers;
	}

	const int32 Index = ActivePlayers.IndexOfByPredicate([Pawn](const FA2TimedQuestActivePlayer& Player) { return Player.VRPawn == Pawn; });
	if (Index != INDEX_NONE)
	{
		ActivePlayers.RemoveAt(Index);
		MARK_PROPERTY_DIRTY_FROM_NAME(AA2TimedQuestActor, ActivePlayers, this);
	}

	if (IsStandaloneOrListenServer(this))
	{
		OnRep_ActivePlayers(OldActivePlayers);
	}
}
// native thunk 0x145303f50[22284], impl 0x145470f70[22284] (the thunk passes a copy of the old array)
void AA2TimedQuestActor::OnRep_ActivePlayers(const TArray<FA2TimedQuestActivePlayer>& OldActivePlayers)
{
	if (!IsValid(Widget))
	{
		return;
	}

	// Pawns that were active before but are no longer in the list.
	TArray<AVRPawn*> RemovedPawns;
	for (const FA2TimedQuestActivePlayer& Old : OldActivePlayers)
	{
		if (IsValid(Old.VRPawn))
		{
			RemovedPawns.Add(Old.VRPawn);
		}
	}
	for (const FA2TimedQuestActivePlayer& Player : ActivePlayers)
	{
		if (IsValid(Player.VRPawn) && RemovedPawns.Num() != 0)
		{
			RemovedPawns.Remove(Player.VRPawn);
		}
	}
	for (AVRPawn* RemovedPawn : RemovedPawns)
	{
		if (TObjectPtr<UTextBlock>* TextBlock = Widget->PlayerData.Find(RemovedPawn))
		{
			if (*TextBlock != nullptr)
			{
				Widget->PlayerScrollBox->RemoveChild(*TextBlock);
				Widget->PlayerData.Remove(RemovedPawn);
			}
		}
	}

	bool bAnyInvalid = false;
	for (const FA2TimedQuestActivePlayer& Player : ActivePlayers)
	{
		if (!IsValid(Player.VRPawn))
		{
			bAnyInvalid = true;
		}
		else
		{
			UpdateWidgetPlayerEntry(Widget, Player);
		}
	}
	if (bAnyInvalid)
	{
		RemoveInvalidWidgetEntries(Widget);
	}

	RefreshWidgetComponent(); // inlined in shipping
}
// native thunk 0x145304b40[22284], impl 0x145407230
void AA2TimedQuestActor::StartTimerFromServerForUniqueClientInteraction(AVRPawn* Pawn)
{
	if (IsValid(Pawn))
	{
		// 0x1454851fd[22284]: IsValid(PlayerController) after the Cast (RF_MirroredGarbage test)
		AVRPlayerController* PlayerController = Cast<AVRPlayerController>(Pawn->GetController());
		if (IsValid(PlayerController))
		{
			PlayerController->Client_OwningConnectionInteraction(this, 0); // via 0x1455d5840
		}
	}
}
// native thunk 0x145304bd0[22284], impl 0x145485230[22284]
void AA2TimedQuestActor::StartTimerFromServerInteraction(AVRPawn* Pawn)
{
	if (!IsValid(Pawn))
	{
		return;
	}

	FScopeLock Lock(&ActivePlayersLock);

	TArray<FA2TimedQuestActivePlayer> OldActivePlayers;
	if (IsStandaloneOrListenServer(this))
	{
		OldActivePlayers = ActivePlayers;
	}

	FA2TimedQuestActivePlayer NewPlayer;
	NewPlayer.Name = GetPlayerNameForPawn(Pawn);
	NewPlayer.Time = 0.f;
	NewPlayer.VRPawn = Pawn;
	ActivePlayers.Add(MoveTemp(NewPlayer));
	MARK_PROPERTY_DIRTY_FROM_NAME(AA2TimedQuestActor, ActivePlayers, this);

	if (IsStandaloneOrListenServer(this))
	{
		OnRep_ActivePlayers(OldActivePlayers);
	}

	bServerTimerRunning = true;
	SetActorTickEnabled(true);
}
#endif // CL 22284 reference


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
	// 0x14548f760[22284] (UA2TimedQuestUserWidget member in shipping): create or update the text row of one player.
	void UpdateWidgetPlayerEntry(UA2TimedQuestUserWidget* Widget, const FA2TimedQuestActivePlayer& Player)
	{
		if (!IsValid(Player.VRPawn))
		{
			return;
		}

		TObjectPtr<UTextBlock>* TextBlock = Widget->PlayerData.Find(Player.VRPawn);
		if (TextBlock == nullptr || *TextBlock == nullptr)
		{
			// FStaticConstructObjectParameters flags = 0x40 (RF_Transient)
			UTextBlock* NewTextBlock = NewObject<UTextBlock>(Widget, UTextBlock::StaticClass(), NAME_None, RF_Transient);
			if (NewTextBlock == nullptr)
			{
				if (TextBlock == nullptr)
				{
					return;
				}
			}
			else
			{
				Widget->PlayerData.Add(Player.VRPawn, NewTextBlock);
				Widget->PlayerScrollBox->AddChild(NewTextBlock);
				TextBlock = Widget->PlayerData.Find(Player.VRPawn);
				if (TextBlock == nullptr)
				{
					return;
				}
			}
		}

		if (UTextBlock* Text = *TextBlock)
		{
			Text->SetText(FText::FromString(FString::Printf(TEXT("%s %f"), *Player.Name, Player.Time)));
		}
	}
	// 0x145477600[22284] (UA2TimedQuestUserWidget member in shipping): drop rows whose pawn is gone.
	void RemoveInvalidWidgetEntries(UA2TimedQuestUserWidget* Widget)
	{
		for (auto It = Widget->PlayerData.CreateIterator(); It; ++It)
		{
			if (!IsValid(It->Key))
			{
				if (IsValid(It->Value))
				{
					Widget->PlayerScrollBox->RemoveChild(It->Value);
				}
				It.RemoveCurrent();
			}
		}
	}
// 0x14548a8a0[22284]
void AA2TimedQuestActor::TickServerTimers(float DeltaSeconds)
{
	FScopeLock Lock(&ActivePlayersLock);

	TArray<FA2TimedQuestActivePlayer> OldActivePlayers;
	if (IsStandaloneOrListenServer(this))
	{
		OldActivePlayers = ActivePlayers;
	}

	bool bRemovedAny = false;
	for (int32 Index = ActivePlayers.Num() - 1; Index >= 0; --Index)
	{
		if (!IsValid(ActivePlayers[Index].VRPawn))
		{
			ActivePlayers.RemoveAt(Index);
			bRemovedAny = true;
			MARK_PROPERTY_DIRTY_FROM_NAME(AA2TimedQuestActor, ActivePlayers, this);
		}
	}

	if (ActivePlayers.Num() != 0)
	{
		for (FA2TimedQuestActivePlayer& Player : ActivePlayers)
		{
			Player.Time += DeltaSeconds;
		}
		if (IsStandaloneOrListenServer(this))
		{
			OnRep_ActivePlayers(OldActivePlayers);
		}
	}
	else
	{
		if (bRemovedAny && IsStandaloneOrListenServer(this))
		{
			OnRep_ActivePlayers(OldActivePlayers);
		}
		bServerTimerRunning = false;
	}
}
// 0x14547b210[22284]
void AA2TimedQuestActor::RefreshWidgetComponent()
{
	if (WidgetComponent != nullptr)
	{
		WidgetComponent->RequestRedraw();
		WidgetComponent->TickComponent(GetWorld()->GetDeltaSeconds(), LEVELTICK_All, &WidgetComponent->PrimaryComponentTick);
	}
}
	// 0x14548f760[22284] (UA2TimedQuestUserWidget member in shipping): create or update the text row of one player.
void UpdateWidgetPlayerEntry(UA2TimedQuestUserWidget* Widget, const FA2TimedQuestActivePlayer& Player)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}
	// 0x145477600[22284] (UA2TimedQuestUserWidget member in shipping): drop rows whose pawn is gone.
void RemoveInvalidWidgetEntries(UA2TimedQuestUserWidget* Widget)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}
	// 0x14548f760[22284] (UA2TimedQuestUserWidget member in shipping): create or update the text row of one player.
void UpdateWidgetPlayerEntry(UA2TimedQuestUserWidget* Widget, const FA2TimedQuestActivePlayer& Player)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}
	// 0x145477600[22284] (UA2TimedQuestUserWidget member in shipping): drop rows whose pawn is gone.
void RemoveInvalidWidgetEntries(UA2TimedQuestUserWidget* Widget)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}
	// 0x14548f760[22284] (UA2TimedQuestUserWidget member in shipping): create or update the text row of one player.
void UpdateWidgetPlayerEntry(UA2TimedQuestUserWidget* Widget, const FA2TimedQuestActivePlayer& Player)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}
	// 0x145477600[22284] (UA2TimedQuestUserWidget member in shipping): drop rows whose pawn is gone.
void RemoveInvalidWidgetEntries(UA2TimedQuestUserWidget* Widget)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}
	// 0x14548f760[22284] (UA2TimedQuestUserWidget member in shipping): create or update the text row of one player.
void UpdateWidgetPlayerEntry(UA2TimedQuestUserWidget* Widget, const FA2TimedQuestActivePlayer& Player)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}
	// 0x145477600[22284] (UA2TimedQuestUserWidget member in shipping): drop rows whose pawn is gone.
void RemoveInvalidWidgetEntries(UA2TimedQuestUserWidget* Widget)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}
	// 0x14548f760[22284] (UA2TimedQuestUserWidget member in shipping): create or update the text row of one player.
void UpdateWidgetPlayerEntry(UA2TimedQuestUserWidget* Widget, const FA2TimedQuestActivePlayer& Player)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}
	// 0x145477600[22284] (UA2TimedQuestUserWidget member in shipping): drop rows whose pawn is gone.
void RemoveInvalidWidgetEntries(UA2TimedQuestUserWidget* Widget)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}
#endif // CL 22284 reference (stubbed)