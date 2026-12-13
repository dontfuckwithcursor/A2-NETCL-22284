// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// NOTE: CL 31419 (re-derived from the 31419 binary): PostGoal 0x145405eb0, OverlapBegin 0x14540a860 (rollback-netcode flag +0x59C taken from
// NOTE:   AModuleSlot +0x312 by slot 200; with it set goals post at once and locally), slots 196 0x145403d20 (goalie blocks re-sent),
// NOTE:   200 0x1453e94a0, 201 0x1453efbb0, 203 0x1453fe8b0, 204 0x145400890, 207 0x145412d40 (ImGui "Simulate Goal"), the listener
// NOTE:   0x145406040, the timer callback 0x14540e000, and the UFUNCTION impls (ResetColor 0x145413fe0, SetColorByIndex 0x145415d70,
// NOTE:   SimulateGoalOnTeam0 0x145417fe0, UpdateCppTeam 0x145420c50, UpdateGoalShape 0x145420d10).
// TODO(ida31419 0x1453edc10): BindLuauClasses (0xb75 bytes of Luau class binding) is still the partial CL 22284 reconstruction.
#include "UGoalComponent.h"
#include "imgui.h"
#include "A2LuauClasses.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"
#include "UNetEventsManager.h"
#include "UModuleState.h"
#include "AModuleSlot.h"
#include "ATicketManager.h"
#include "ADiscEntity.h"
#include "AVRPawn.h"
#include "UA2PhysicsSync.h"
#include "UPrefabComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"

// 0x145405eb0: disables tick; with the rollback flag the PostGoalWithDisc listener runs locally, otherwise the goal is sent as the
// "<NetworkGUId (DigitsWithHyphens)>_GoalComponent_PostGoalWithDisc" net event. Nothing happens without a prefab component.
void UGoalComponent::PostGoal(const FGoalInfo& GoalInfo)
{
	SetComponentTickEnabled(false); // vtable +0x3D8
	if (ObjectPrefabComponent == nullptr) // +0x438
	{
		return;
	}
	ADiscEntity* Disc = nullptr;
	if (QueuedGoalDisc != nullptr) // +0x4F8
	{
		Disc = Cast<ADiscEntity>(QueuedGoalDisc->GetOwner());
	}
	if (bUseRollbackNetcode) // +0x59C
	{
		OnPostGoalWithDisc(GoalInfo, Disc); // 0x145406040 (GoalInfo copied, 0x1453e1820)
		return;
	}
	UWorld* World = GetWorld(); // vtable +0x188
	UNetEventsManager* NetEventsManager = World != nullptr ? World->GetSubsystem<UNetEventsManager>() : nullptr; // 0x14473bc00
	const FString EventName = ObjectPrefabComponent->NetworkGUId.ID.ToString(EGuidFormats::DigitsWithHyphens) + TEXT("_GoalComponent_PostGoalWithDisc"); // 0x1410e9f00(.., 2), 0x140fd2ef0
	NetEventsManager->SendEvent(EventName, GoalInfo, Disc); // 0x1453db310
}

void UGoalComponent::OnQueuedGoalTimer()
{
	if (bQueuedGoalValid)
	{
		PostGoal(QueuedGoalInfo);
	}
	bHasQueuedGoal = false;
}

// native thunk 0x1453751b0
// impl 0x1453edc10
void UGoalComponent::BindLuauClasses(ULuauVM* LuauVM)
{
	// impl 0x1453edc10: _G.Goal with properties "inGoal" (+0x5A8, read-only) and "team" (+0x590), functions SetColor / SetColorByIndex /
	// ResetColor / UpdateCppTeam / UpdateGoalShape (UFUNCTIONs, reached through reflection), and the struct class FGoalInfo (__call
	// constructor; fields scoringTeam, velocity, distance, goalLocation, playerScored, goalPoints, bounces, passes)
	if (lua_State* L = A2LuauClasses::StateOf(LuauVM))
	{
		LuauBinding::EnsureGlobalClassTable(L, "Goal");
		LuauBinding::RegisterStructGlobal(L, "FGoalInfo", FGoalInfo::StaticStruct());
	}
	A2LuauClasses::BoolProperty("inGoal", &UGoalComponent::bInGoal, false);
	A2LuauClasses::IntProperty("team", &UGoalComponent::Team);
}

// native thunk 0x145375250
// impl 0x1453f7690
void UGoalComponent::EnableGoal(bool Enable)
{
	bGoalEnabled = Enable;
}

// native thunk 0x14535d6c0
// impl 0x1453fa020
FVector UGoalComponent::GetForwardVectorLuau()
{
	return GetForwardVector();
}

// native thunk 0x1434ab1c0 (shared with USceneComponent::K2_GetComponentLocation)
FVector UGoalComponent::GetPosition()
{
	return GetComponentLocation();
}

// native thunk 0x145375c80
// impl 0x14540a860
void UGoalComponent::OverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool FromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || OverlappedComponent != Collider)
	{
		return;
	}
	ADiscEntity* Disc = Cast<ADiscEntity>(OtherActor);
	if (!Disc || Disc->ModuleSlot != ModuleSlot) // disc +0x3A0
	{
		return;
	}
	// CL 31419: with rollback netcode (+0x59C) a goal is never held back for a queued disc.
	if (!bUseRollbackNetcode && bHasQueuedGoal)
	{
		if (Disc->FindComponentByClass<UA2PhysicsSync>() == QueuedGoalDisc) // 0x1453d6d90
		{
			return;
		}
		if (bHasQueuedGoal && Disc->FindComponentByClass<UA2PhysicsSync>() != QueuedGoalDisc)
		{
			// A different disc entered: post the goal queued for the previous one right away.
			if (bQueuedGoalValid)
			{
				PostGoal(QueuedGoalInfo);
			}
			bHasQueuedGoal = false;
		}
	}

	bInGoal = true;
	const float Distance = Disc->IsBeingHeld() ? 0.f : FVector::Dist(Disc->networkedReleasePosition, GetComponentLocation()); // disc +0x310
	const FVector GoalPosition = GetComponentLocation();

	FString PlayerScored;
	int32 PlayerScoredTeam = 0;
	int32 PlayerScoredID = 0;
	if (Disc->GetLastHitPlayerID() == -1) // 0x1453fa860
	{
		PlayerScored = TEXT("The Server");
		PlayerScoredID = -1;
		PlayerScoredTeam = FMath::RandHelper(2);
	}
	else
	{
		AVRPawn* Pawn = AVRPawn::GetPlayerByID(GetWorld(), Disc->GetLastHitPlayerID()); // 0x1455b26f0
		if (!Pawn || !Pawn->IsValidLowLevel()) // 0x1413935b0
		{
			return;
		}
		PlayerScored = Pawn->GetStoredName();                             // 0x1455b3790
		PlayerScoredTeam = Pawn->TeamComponent->GetPawnTeamIndex();       // +0x1A28, 0x1453c74d0
		PlayerScoredID = Pawn->PlayerIndex;                               // +0x16FB
	}

	FGoalInfo GoalInfo;
	GoalInfo.ScoringTeam = Team == 0 ? 1 : 0;
	GoalInfo.Velocity = Disc->GetDiscVelocity();
	GoalInfo.Distance = Distance;
	GoalInfo.GoalPosition = GoalPosition;
	GoalInfo.PlayerScored = PlayerScored;
	GoalInfo.GoalPoints = 1;
	GoalInfo.Bounces = Disc->GetDiscBounces();
	GoalInfo.Passes = Disc->networkedPassCount; // disc +0x434
	GoalInfo.PlayerScoredTeam = PlayerScoredTeam;
	GoalInfo.PlayerScoredID = PlayerScoredID;
	GoalInfo.Timestamp = GetWorld()->TimeSeconds;
	QueuedGoalInfo = GoalInfo; // +0x488

	QueuedGoalDisc = Disc->FindComponentByClass<UA2PhysicsSync>();
	if (QueuedGoalDisc)
	{
		QueuedGoalDiscOwner = QueuedGoalDisc->PhysicsSyncRepData.owningActor;
	}
	bQueuedGoalValid = true; // +0x480/+0x481 written as one word (0x0101)
	bHasQueuedGoal = true;
	if (bUseRollbackNetcode)
	{
		// CL 31419: posted at once, no tick and no 0.125 s timer.
		PostGoal(QueuedGoalInfo); // 0x145405eb0
		bHasQueuedGoal = false;
		return;
	}
	SetComponentTickEnabled(true);
	GetWorld()->GetTimerManager().SetTimer(QueuedGoalTimerHandle, FTimerDelegate::CreateUObject(this, &UGoalComponent::OnQueuedGoalTimer), 0.125f, false, -1.f); // 0x143fb9430, timer +0x508
}

// native thunk 0x145375ee0
// impl 0x14540b270
void UGoalComponent::OverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	bInGoal = false;
}

// native thunk 0x1453766d0
// impl 0x145413fe0
void UGoalComponent::ResetColor(bool bResetBlocks)
{
	ObjectPrefabComponent = GetOwner()->FindComponentByClass<UPrefabComponent>();
	if (bResetBlocks)
	{
		SetNeutralGoalieBlocks.Broadcast();
	}
	SetGameDataNumber(FName("teamIndex"), -1.0f); // +0x290, 0x1446b9b90 + 0x1446bd840
}

// native thunk 0x145376930
// impl 0x145415d40
void UGoalComponent::SetColor(const FLinearColor& GoalColor)
{
	SetColorAction.Broadcast(GoalColor);
}

// native thunk 0x1453769c0
// impl 0x145415d70
void UGoalComponent::SetColorByIndex(int32 TeamIndex)
{
	SetGameDataNumber(FName("teamIndex"), (float)TeamIndex); // +0x290, 0x1446b9b90 + 0x1446bd840
}

// native thunk 0x145376d80
// impl 0x145417fe0
void UGoalComponent::SimulateGoalOnTeam0()
{
	bInGoal = true;
	FGoalInfo GoalInfo;
	GoalInfo.ScoringTeam = 1;
	GoalInfo.Velocity = FVector::ZeroVector;
	GoalInfo.Distance = 100.f;
	GoalInfo.GoalPosition = FVector::ZeroVector;
	GoalInfo.PlayerScored = TEXT("Server");
	GoalInfo.GoalPoints = 1;
	GoalInfo.Bounces = 1;
	GoalInfo.Passes = 1;
	GoalInfo.PlayerScoredTeam = 0;
	GoalInfo.PlayerScoredID = -1;
	GoalInfo.Timestamp = GetWorld()->TimeSeconds;
	PostGoal(GoalInfo);
}

// native thunk 0x145376f40
// impl 0x145420c50
void UGoalComponent::UpdateCppTeam(int32 NewTeam)
{
	SetGameDataNumber(FName("team"), (float)NewTeam); // +0x290, 0x1446b9b90 + 0x1446bd840
}

// native thunk 0x145377050
// impl 0x145420d10
void UGoalComponent::UpdateGoalShape(int32 NewShape)
{
	Shape = NewShape;
	SetGameDataNumber(FName("goalShape"), (float)Shape); // +0x290, 0x1446b9b90 + 0x1446bd840
}

// native thunk 0x1453770e0
// impl 0x145421880
void UGoalComponent::UpdateTeamGoalColors(bool bResetBlocks)
{
	ObjectPrefabComponent = GetOwner()->FindComponentByClass<UPrefabComponent>();
	if (bResetBlocks)
	{
		SetNeutralGoalieBlocks.Broadcast();
	}
}

// 0x145406040 (listener of "_GoalComponent_PostGoalWithDisc"; GoalInfo copied for each broadcast)
void UGoalComponent::OnPostGoalWithDisc(FGoalInfo GoalInfo, ADiscEntity* Disc)
{
	OnGoalScored.Broadcast(GoalInfo); // +0x570
	if (Disc != nullptr)
	{
		OnGoalScoredWithDisc.Broadcast(GoalInfo, Disc); // +0x580
	}
}

// Goal colour for a team as slots 195 and the team-colour lambda read it: team 0 (and an invalid negative team in slot 195) take the
// first entry's Primary, every other in-range team its own entry's Secondary (FTeamColor +0x04).
static FColor GoalTeamColor(const TArray<FTeamColor>& Colors, int32 TeamIndex)
{
	return TeamIndex != 0 ? Colors[TeamIndex].Secondary : Colors[0].Primary;
}

// slot 196, 0x145403d20 (no Super call): "goalShape", "teamIndex" (looked up, unused) and "team"; a new team recolours the goal from the
// slot's ticket-manager team colours, a new shape is broadcast through SetGoalShape. CL 31419 then re-sends the goalie blocks.
void UGoalComponent::LuauSlot196_OnGameDataChanged()
{
	auto LeafNode = [](const TOptional<FNetVarRef>& Ref) -> FNetworkedVariable*
	{
		const FNetVarId& Id = Ref.GetValue().Id;
		return (Id.Local.PoolSelect == 0 ? Id.StoreData->Records0 : Id.StoreData->Records1).GetData()[Id.Local.Index]->Node;
	};
	TOptional<FNetVarRef> ShapeRef = GameDataRef.FindLeaf(FName("goalShape"), false); // +0x290
	const float NewShape = static_cast<FNetworkedNumber*>(LeafNode(ShapeRef))->Value;
	ShapeRef.Reset();
	TOptional<FNetVarRef> TeamIndexRef = GameDataRef.FindLeaf(FName("teamIndex"), false);
	TeamIndexRef.Reset();
	TOptional<FNetVarRef> TeamRef = GameDataRef.FindLeaf(FName("team"), false);
	const float NewTeam = static_cast<FNetworkedNumber*>(LeafNode(TeamRef))->Value;
	TeamRef.Reset();

	if ((float)Team != NewTeam) // +0x590
	{
		Team = (int32)NewTeam;
		if (ModuleSlot != nullptr && ModuleSlot->TicketManager != nullptr) // +0x448 -> +0x438
		{
			const TArray<FTeamColor>& Colors = ModuleSlot->TicketManager->TeamColors; // +0x2E8
			if (Team < 0 ? Colors.Num() > 0 : Team < Colors.Num())
			{
				SetColorAction.Broadcast(FLinearColor(GoalTeamColor(Colors, FMath::Max(Team, 0)))); // +0x5B0 (sRGB table 0x14b51bde0[22284])
			}
		}
	}
	if ((float)Shape != NewShape) // +0x594
	{
		Shape = (int32)NewShape;
		SetGoalShape.Broadcast(Shape); // +0x560
	}
	if (ObjectPrefabComponent != nullptr) // +0x438
	{
		if (Team < 0)
		{
			SetNeutralGoalieBlocks.Broadcast(); // +0x540 (0x14322ca20)
		}
		else
		{
			const FString TeamString = FString::FromInt(Team); // 0x140fd14e0
			SetGoalieBlocks.Broadcast(Team, FName(TeamString.Len(), *TeamString)); // +0x530 (0x145374e20), FName 0x141149ae0
		}
	}
}

// slot 200, 0x1453e94a0: Super, recolour on team-colour changes of the slot's module state, then (unless the slot runs rollback netcode)
// the goal net-event listener.
void UGoalComponent::LuauSlot200_BindGameData()
{
	Super::LuauSlot200_BindGameData(); // 0x144751f70
	ModuleSlot->ModuleState->OnTeamColorsChanged.AddLambda([this](const TArray<FTeamColor>& TeamColors) // slot +0x448 -> state (0x1453d4a40)
	{
		const TArray<FTeamColor> Colors = TeamColors; // copied (the CL 22284 lambda took it by value)
		if (Team >= 0 && Team < Colors.Num())
		{
			SetColorAction.Broadcast(FLinearColor(GoalTeamColor(Colors, Team)));
		}
	});
	// CL 31419: a slot in rollback-netcode mode (AModuleSlot +0x312) posts goals locally, so no net-event listener is registered.
	if (ModuleSlot->bUseRollbackNetcode)
	{
		bUseRollbackNetcode = true; // +0x59C
		return;
	}
	bUseRollbackNetcode = false;
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>(); // 0x14473bc00
	PostGoalListener = NetEventsManager->AddListener<FGoalInfo, ADiscEntity*>(this, &UGoalComponent::OnPostGoalWithDisc,
		ObjectPrefabComponent->NetworkGUId.ID.ToString(EGuidFormats::DigitsWithHyphens) + FString("_GoalComponent_PostGoalWithDisc")); // 0x1453d99a0, +0x478
}

// slot 201, 0x1453efbb0: Super, drop the net-event listeners, then clear the collider's overlap delegates (the lambda above stays bound).
void UGoalComponent::LuauSlot201_UnbindNetVars()
{
	Super::LuauSlot201_UnbindNetVars(); // 0x1447534f0
	if (PostGoalListener != nullptr) // +0x478
	{
		GetWorld()->GetSubsystem<UNetEventsManager>()->RemoveObjectListeners(this); // 0x1446f85d0
	}
	if (Collider != nullptr) // +0x5A0
	{
		Collider->OnComponentBeginOverlap.Clear(); // sparse storage clear 0x1433b1c10[22284] ("OnComponentBeginOverlap")
		Collider->OnComponentEndOverlap.Clear();   // ("OnComponentEndOverlap")
	}
}

// slot 203, 0x1453fe8b0: Super (0x144767990), then the "teamIndex" property = -1.
void UGoalComponent::LuauSlot203_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties)
{
	Super::LuauSlot203_ApplyDefaults(Defaults, Properties);
	FNetworkedNumber* TeamIndexNode = new FNetworkedNumber(FName("teamIndex"), -1.0f); // Malloc 0x48, type 3
	NetVarTrackNumberAllocation(TeamIndexNode);
	const int32 Index = Properties->Children.Add(FNetVarNodePtr(TeamIndexNode));
	Properties->ChildIndices.Add(TeamIndexNode->Name, Index);
}

// slot 204, 0x145400890: Super (0x144768600), then "default__goalShape" = 3 and "default__team" = 0.
void UGoalComponent::LuauSlot204_BuildDefaults(FNetworkedObject* Defaults)
{
	Super::LuauSlot204_BuildDefaults(Defaults);
	for (const TPair<const char*, float>& Default : { TPair<const char*, float>("default__goalShape", 3.0f), TPair<const char*, float>("default__team", 0.0f) })
	{
		FNetworkedNumber* Node = new FNetworkedNumber(FName(Default.Key), Default.Value);
		NetVarTrackNumberAllocation(Node);
		const int32 Index = Defaults->Children.Add(FNetVarNodePtr(Node));
		Defaults->ChildIndices.Add(Node->Name, Index);
	}
}

// slot 207, 0x145412d40: a "Simulate Goal" button that posts a synthetic goal for the opposing team.
void UGoalComponent::LuauSlot207_DrawImGuiDebug()
{
	if (ImGui::Button("Simulate Goal")) // 0x14446afd0
	{
		bInGoal = true; // +0x5A8
		FGoalInfo GoalInfo;
		GoalInfo.ScoringTeam = Team == 0 ? 1 : 0;
		GoalInfo.Velocity = FVector(1.0, 0.0, 0.0); // 0x1495cc340
		GoalInfo.Distance = 11.2f;                  // 0x41333333
		GoalInfo.GoalPosition = GetComponentLocation();
		GoalInfo.GoalPoints = -1;                   // xmmword 0x1473e4bb0 = { -1, -1, -1, -1 }
		GoalInfo.Bounces = -1;
		GoalInfo.Passes = -1;
		GoalInfo.PlayerScoredTeam = -1;
		GoalInfo.PlayerScoredID = -1;
		GoalInfo.Timestamp = 0.0;
		PostGoal(GoalInfo); // 0x145405eb0
	}
}

// slot 102, 0x145407e50: the collider is attached to this component (0x1437e2330, NAME_None), then the base OnRegister (0x1437d5690).
void UGoalComponent::OnRegister()
{
	if (Collider != nullptr) // +0x5A0
	{
		Collider->SetupAttachment(this, NAME_None);
	}
	Super::OnRegister();
}

// slot 118, 0x1453ecc20: Super (0x144752a70); the collider's overlap events are bound only in a standalone world.
void UGoalComponent::BeginPlay()
{
	Super::BeginPlay();
	if (Collider != nullptr)
	{
		UWorld* World = GetWorld();
		if (World != nullptr && World->GetNetMode() == NM_Standalone)
		{
			Collider->OnComponentBeginOverlap.AddDynamic(this, &UGoalComponent::OverlapBegin); // sparse delegate add 0x1453e7240
			Collider->OnComponentEndOverlap.AddDynamic(this, &UGoalComponent::OverlapEnd);     // 0x1453e72e0
		}
	}
}

// slot 121, 0x14541ec50: Super; anywhere but a listen server the tick switches itself off. A queued goal is dropped (and the tick
// switched off) once its disc changed hands after the goal was queued (QueuedGoalInfo.Timestamp > the disc's replicated timestamp).
void UGoalComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (GetNetMode() != NM_ListenServer)
	{
		SetComponentTickEnabled(false); // vtable +0x3D8
		return;
	}
	if (bQueuedGoalValid && QueuedGoalDisc != nullptr) // +0x480, +0x4F8
	{
		if (QueuedGoalDisc->PhysicsSyncRepData.owningActor != QueuedGoalDiscOwner && // +0xC8 vs +0x500
			QueuedGoalInfo.Timestamp > QueuedGoalDisc->PhysicsSyncRepData.timestamp) // +0x4F0 vs +0xC0
		{
			bQueuedGoalValid = false;
			QueuedGoalDisc = nullptr;
			QueuedGoalDiscOwner = nullptr;
			SetComponentTickEnabled(false);
		}
	}
}

// ctor 0x1453e34a0 (shipping; ULuauBehavior() 0x144748860 first)
UGoalComponent::UGoalComponent()
{
	PrimaryComponentTick.bCanEverTick = true;  // byte +0x42: |= 2, &= ~4
	PrimaryComponentTick.bStartWithTickEnabled = false;
	ComponentName = FString("goal"); // +0x368
	// QueuedGoalInfo (+0x488): ScoringTeam / Distance / GoalPoints / Bounces / Passes / PlayerScoredTeam / PlayerScoredID = -1
	QueuedGoalInfo.ScoringTeam = -1;      // +0x488
	QueuedGoalInfo.Distance = -1.f;       // +0x4A8
	QueuedGoalInfo.GoalPoints = -1;       // +0x4D8
	QueuedGoalInfo.Bounces = -1;          // +0x4DC
	QueuedGoalInfo.Passes = -1;           // +0x4E0
	QueuedGoalInfo.PlayerScoredTeam = -1; // +0x4E4
	QueuedGoalInfo.PlayerScoredID = -1;   // +0x4E8
	Team = -1;          // +0x590
	Shape = -1;         // +0x594
	GoalTeamIndex = -2; // +0x598
}
