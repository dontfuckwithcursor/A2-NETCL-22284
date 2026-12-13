// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1446b9ff0): cited-game function CHANGED since CL 22284 (0x14463fe20); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446bd840): cited-game function CHANGED since CL 22284 (0x144643f30); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14477d6c0): cited-game function CHANGED since CL 22284 (0x1446cb640); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453e7ca0): cited-game function CHANGED since CL 22284 (0x1446cd5e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1446dc440); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447534f0): cited-game function CHANGED since CL 22284 (0x1446e4b00); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145382360); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145383a50); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145392640); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453edc10): cited-game function CHANGED since CL 22284 (0x145396690); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453e94a0): owned function CHANGED since CL 22284 (0x145398350); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453a4880); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453fe8b0): owned function CHANGED since CL 22284 (0x1453a77b0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453ab070); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453af7c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453af990); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14540a860): cited-game function CHANGED since CL 22284 (0x1453b22d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453b4170); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453b8c20); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145413fe0): cited-game function CHANGED since CL 22284 (0x1453ba680); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145415d70): cited-game function CHANGED since CL 22284 (0x1453be3f0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145417fe0): cited-game function CHANGED since CL 22284 (0x1453c1690); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145420c50): cited-game function CHANGED since CL 22284 (0x1453cb610); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145420d10): cited-game function CHANGED since CL 22284 (0x1453cb790); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453df220); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done: EnableGoal, GetForwardVectorLuau, GetPosition, OverlapBegin, OverlapEnd, SetColor, SimulateGoalOnTeam0,
// NOTE: UpdateTeamGoalColors, ResetColor/SetColorByIndex/UpdateCppTeam/UpdateGoalShape (except the Luau net-field writes),
// NOTE: helpers PostGoal (0x1453af7c0[22284], SendEvent<FGoalInfo, ADiscEntity*> 0x145383a50[22284]) and OnQueuedGoalTimer (0x1453b4170[22284]); the game-data
// NOTE: writes; slots 195/199/200/202/203 and the PostGoalWithDisc listener 0x1453af990[22284].
// NOTE: Left: BindLuauClasses (0x1453edc10, 0xa5c bytes of Luau class binding) and slot 206 (ImGui panel 0x1453b8c20[22284]).
// NOTE: No ctor/virtuals dump exists for this class.
#include "UGoalComponent.h"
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

void UGoalComponent::PostGoal(const FGoalInfo& GoalInfo)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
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
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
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
	SetGameDataNumber(FName("teamIndex"), -1.0f); // +0x288, 0x1446b9ff0 + 0x1446bd840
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
	SetGameDataNumber(FName("teamIndex"), (float)TeamIndex); // +0x288, 0x1446b9ff0 + 0x1446bd840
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
	SetGameDataNumber(FName("team"), (float)NewTeam); // +0x288, 0x1446b9ff0 + 0x1446bd840
}

// native thunk 0x145377050
// impl 0x145420d10
void UGoalComponent::UpdateGoalShape(int32 NewShape)
{
	Shape = NewShape;
	SetGameDataNumber(FName("goalShape"), (float)Shape); // +0x288, 0x1446b9ff0 + 0x1446bd840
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

// 0x1453af990[22284] (listener of "_GoalComponent_PostGoalWithDisc"; GoalInfo copied for each broadcast)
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

// slot 196, 0x1453ab070[22284] (no Super call): "goalShape", "teamIndex" (looked up, unused) and "team"; a new team recolours the goal from the
// slot's ticket-manager team colours, a new shape is broadcast through SetGoalShape.
void UGoalComponent::LuauSlot196_OnGameDataChanged()
{
	auto LeafNode = [](const TOptional<FNetVarRef>& Ref) -> FNetworkedVariable*
	{
		const FNetVarId& Id = Ref.GetValue().Id;
		return (Id.Local.PoolSelect == 0 ? Id.StoreData->Records0 : Id.StoreData->Records1).GetData()[Id.Local.Index]->Node;
	};
	TOptional<FNetVarRef> ShapeRef = GameDataRef.FindLeaf(FName("goalShape"), false); // +0x288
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
}

// slot 200, 0x145392640[22284]: Super, the goal net-event listener, then recolour on team-colour changes of the slot's module state.
void UGoalComponent::LuauSlot200_BindGameData()
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
	Super::LuauSlot200_BindGameData(); // 0x14477d6c0
}

// slot 201, 0x1453e94a0: Super, drop the net-event listeners, then clear the collider's overlap delegates (the lambda above stays bound).
void UGoalComponent::LuauSlot201_UnbindNetVars()
{
	Super::LuauSlot201_UnbindNetVars(); // 0x1453e7ca0
	if (PostGoalListener != nullptr)
	{
		GetWorld()->GetSubsystem<UNetEventsManager>()->RemoveObjectListeners(this); // 0x1446dc440[22284]
	}
	if (Collider != nullptr) // +0x5A0
	{
		Collider->OnComponentBeginOverlap.Clear(); // sparse storage clear 0x1433b1c10[22284] ("OnComponentBeginOverlap")
		Collider->OnComponentEndOverlap.Clear();   // ("OnComponentEndOverlap")
	}
}

// slot 203, 0x1453a4880[22284]: Super (0x1447534f0), then the "teamIndex" property = -1.
void UGoalComponent::LuauSlot203_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties)
{
	Super::LuauSlot203_ApplyDefaults(Defaults, Properties);
	FNetworkedNumber* TeamIndexNode = new FNetworkedNumber(FName("teamIndex"), -1.0f); // Malloc 0x48, type 3
	NetVarTrackNumberAllocation(TeamIndexNode);
	const int32 Index = Properties->Children.Add(FNetVarNodePtr(TeamIndexNode));
	Properties->ChildIndices.Add(TeamIndexNode->Name, Index);
}

// slot 204, 0x1453fe8b0: Super, then "default__goalShape" = 3 and "default__team" = 0.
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
	ComponentName = FString("goal"); // +0x360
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


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
void UGoalComponent::PostGoal(const FGoalInfo& GoalInfo)
{
	SetComponentTickEnabled(false);
	ADiscEntity* Disc = nullptr;
	if (QueuedGoalDisc && QueuedGoalDisc->GetOwner())
	{
		Disc = Cast<ADiscEntity>(QueuedGoalDisc->GetOwner());
	}
	const FString EventName = ObjectPrefabComponent->NetworkGUId + TEXT("_GoalComponent_PostGoalWithDisc");
	GetWorld()->GetSubsystem<UNetEventsManager>()->SendEvent(EventName, GoalInfo, Disc); // 0x14473bc00, SendEvent<FGoalInfo, ADiscEntity*> 0x145383a50[22284]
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
	if (!Disc || Disc->ModuleSlot != ModuleSlot)
	{
		return;
	}
	if (bHasQueuedGoal && Disc->FindComponentByClass<UA2PhysicsSync>() == QueuedGoalDisc)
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

	bInGoal = true;
	const float Distance = Disc->IsBeingHeld() ? 0.f : FVector::Dist(Disc->networkedReleasePosition, GetComponentLocation());
	const FVector GoalPosition = GetComponentLocation();

	FString PlayerScored;
	int32 PlayerScoredTeam = 0;
	int32 PlayerScoredID = 0;
	if (Disc->GetLastHitPlayerID() == -1)
	{
		PlayerScored = TEXT("The Server");
		PlayerScoredID = -1;
		PlayerScoredTeam = FMath::RandHelper(2);
	}
	else
	{
		AVRPawn* Pawn = AVRPawn::GetPlayerByID(GetWorld(), Disc->GetLastHitPlayerID());
		if (!Pawn || !Pawn->IsValidLowLevel())
		{
			return;
		}
		PlayerScored = Pawn->storedName;
		PlayerScoredTeam = (int32)Pawn->GetPawnTeamIndex();
		PlayerScoredID = Pawn->PlayerIndex;
	}

	FGoalInfo GoalInfo;
	GoalInfo.ScoringTeam = Team == 0 ? 1 : 0;
	GoalInfo.Velocity = Disc->GetDiscVelocity();
	GoalInfo.Distance = Distance;
	GoalInfo.GoalPosition = GoalPosition;
	GoalInfo.PlayerScored = PlayerScored;
	GoalInfo.GoalPoints = 1;
	GoalInfo.Bounces = Disc->GetDiscBounces();
	GoalInfo.Passes = Disc->networkedPassCount;
	GoalInfo.PlayerScoredTeam = PlayerScoredTeam;
	GoalInfo.PlayerScoredID = PlayerScoredID;
	GoalInfo.Timestamp = GetWorld()->TimeSeconds;
	QueuedGoalInfo = GoalInfo;

	QueuedGoalDisc = Disc->FindComponentByClass<UA2PhysicsSync>();
	if (QueuedGoalDisc)
	{
		QueuedGoalDiscOwner = QueuedGoalDisc->PhysicsSyncRepData.owningActor;
	}
	bQueuedGoalValid = true;
	bHasQueuedGoal = true;
	SetComponentTickEnabled(true);
	GetWorld()->GetTimerManager().SetTimer(QueuedGoalTimerHandle, FTimerDelegate::CreateUObject(this, &UGoalComponent::OnQueuedGoalTimer), 0.125f, false, -1.f);
}
// slot 200, 0x145392640[22284]: Super, the goal net-event listener, then recolour on team-colour changes of the slot's module state.
void UGoalComponent::LuauSlot200_BindGameData()
{
	Super::LuauSlot200_BindGameData(); // 0x14477d6c0
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>(); // 0x14473bc00
	PostGoalListener = NetEventsManager->AddListener<FGoalInfo, ADiscEntity*>(this, &UGoalComponent::OnPostGoalWithDisc,
		ObjectPrefabComponent->NetworkGUId + FString("_GoalComponent_PostGoalWithDisc")); // 0x145382360[22284], +0x478
	ModuleSlot->ModuleState->OnTeamColorsChanged.AddLambda([this](const TArray<FTeamColor>& TeamColors) // +0x300 -> +0x6B8 (Execute 0x1453df220[22284])
	{
		const TArray<FTeamColor> Colors = TeamColors; // copied (0x1453ee0b0[22284] takes it by value)
		if (Team >= 0 && Team < Colors.Num())
		{
			SetColorAction.Broadcast(FLinearColor(GoalTeamColor(Colors, Team)));
		}
	});
}
#endif // CL 22284 reference (stubbed)
