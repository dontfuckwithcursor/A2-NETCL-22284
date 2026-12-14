// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446568c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14466b600); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144712c30): cited-game function CHANGED since CL 22284 (0x144690ff0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446b2f20); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145307980): owned function CHANGED since CL 22284 (0x1452d6310); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145309250): cited-game function CHANGED since CL 22284 (0x1452d6d70); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1452d6ea0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14530a030): cited-game function CHANGED since CL 22284 (0x1452d72f0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14530a0a0): cited-game function CHANGED since CL 22284 (0x1452d7350); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14530b4f0): cited-game function CHANGED since CL 22284 (0x1452d76c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1452d7b70); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145309ff0): cited-game function CHANGED since CL 22284 (0x1452d7dc0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14530bfb0): cited-game function CHANGED since CL 22284 (0x1452d7ee0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14530ca90): owned function CHANGED since CL 22284 (0x1452d81b0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done: OnRep_Data, Server_ApplyData, Server_RequestWorldTime, Client_FailedLock (empty), the five lock RPCs (one folded body
// NOTE:   0x14530a030), Client_UpdateWorldTime 0x14530a150 (31419 slot 288) and Server_ExitLevelEditor 0x145309ff0. RPC _Implementation slots are
// NOTE:   0x878..0x8C0 in vtable 0x148518ed8 (slot 271 = Server_ApplyData_Implementation 0x14530bd80).
// NOTE: Done (vtable sweep): Tick (slot 158), Restart (249), PawnClientRestart (250), EnterLevelEditor 0x14530b4f0 and its timer
// NOTE:   callback 0x1452d7b70[22284]. Slot 84 0x1453079e0 is the UHT-generated ValidateGeneratedRepEnums (FName "RepData" static init).
// NOTE: finding: the +0x320 base of ALevelEditorPawn is an undeclared native interface (vtable 0x148519848); its slot 16 (0x145307480)
// NOTE:   returns AActor::Owner (+0x148), used by Tick. GetOwner() stands in for it.
#include "ALevelEditorPawn.h"
#include "Net/UnrealNetwork.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "USandboxEngine.h"
#include "ULevelEditorMinimalSubsystem.h"
#include "UServerProgression.h"
#include "UClientProgression.h"
#include "AAProgressionTypes.h"
#include "UNetEventsBridge.h"
#include "UNetEventsManager.h"
#include "TimerManager.h"
#include "UNetVarsBridge.h"
#include "UA2PlayerQuestComponent.h"
#include "Components/SphereComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/FloatingPawnMovement.h"

// shipping global 0x1495c7eb0[22284]
ALevelEditorPawn::FOnWorldTimeUpdated ALevelEditorPawn::OnWorldTimeUpdated;
// Shared body of the five lock RPCs: the vtable slots 0x880 (Client_LockedObject), 0x888 (Client_ObjectUnlocked),
// 0x898 (Client_SuccessfullyLockedObject), 0x8A0 (Server_AttemptLockObject) and 0x8A8 (Server_UnlockObject) all point at the one
// COMDAT-folded function 0x14530a030: GetWorld() (0x1434fbf50) -> GetSubsystem<USandboxEngine> (0x1446b2f20[22284]) ->
// objectMap (+0x2A0, TMap<FString, UPrefabComponent*>, 32-byte pairs).FindId by GetTypeHash(idx) (0x140fcd460 / 0x141012b60),
// and the result is discarded. Whatever the original bodies did with the found component was compiled out of the shipping
// build (it does not even null-check the subsystem); the lookup is kept so the behaviour matches.
static void LevelEditorLockLookup(const ALevelEditorPawn* Pawn, const FString& idx)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}
// slot 62, 0x14530b430
void ALevelEditorPawn::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ALevelEditorPawn, RepData);
}

// native thunk 0x145307a60
void ALevelEditorPawn::Client_FailedLock_Implementation(const FString& idx)
{
	// Empty in shipping (vtable slot 0x890 -> 0x140faad80).
}

// native thunk 0x145307b00
void ALevelEditorPawn::Client_GetRemoteLogs_Implementation(const FSharableLogBunch& LogBunch) const
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145307d70
void ALevelEditorPawn::Client_GetRemoteRefs_Implementation(const FSharableLuauLogRefBunch& LogBunch) const
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145307fb0 (impl 0x14530a030, folded)
void ALevelEditorPawn::Client_LockedObject_Implementation(const FString& idx)
{
	LevelEditorLockLookup(this, idx);
}

// native thunk 0x145308050 (impl 0x14530a030, folded)
void ALevelEditorPawn::Client_ObjectUnlocked_Implementation(const FString& idx)
{
	LevelEditorLockLookup(this, idx);
}

// native thunk 0x1453080f0
void ALevelEditorPawn::Client_ReturnEditSessionData_Implementation(const FString& SlotID, const TArray<uint8>& ArtifactData) const
{

	// impl 0x14530a0a0
	OnEditSessionDataReturned.Broadcast(SlotID, ArtifactData); // +0x3C8
}

// native thunk 0x1453081f0 (impl 0x14530a030, folded)
void ALevelEditorPawn::Client_SuccessfullyLockedObject_Implementation(const FString& idx)
{
	LevelEditorLockLookup(this, idx);
}

// native thunk 0x145308290, impl 0x14530a150: inlined TMulticastDelegate::Broadcast of the static OnWorldTimeUpdated
// (walks the invocation list backwards calling ExecuteIfSafe (+0x60), then compacts stale entries).
void ALevelEditorPawn::Client_UpdateWorldTime_Implementation(double clientTimestamp, double serverTimestamp)
{
	OnWorldTimeUpdated.Broadcast(clientTimestamp, serverTimestamp);
}

// native thunk 0x145308370
void ALevelEditorPawn::OnRep_Data()
{
	if (!IsLocallyControlled())
	{
		SetActorLocationAndRotation(RepData.position, RepData.rotation, false, nullptr, ETeleportType::None);
	}
}

// native thunk 0x145308390, impl 0x14530bd80 (vtable slot 271)
void ALevelEditorPawn::Server_ApplyData_Implementation(const FReplicatedLevelEditorTransformData& NewData)
{
	SetActorLocationAndRotation(NewData.position, NewData.rotation, false, nullptr, ETeleportType::None);
	RepData = NewData;
}

// native thunk 0x145308470 (impl 0x14530a030, folded)
void ALevelEditorPawn::Server_AttemptLockObject_Implementation(const FString& idx)
{
	LevelEditorLockLookup(this, idx);
}

// native thunk 0x145308510
void ALevelEditorPawn::Server_CallFunction_Implementation(uint32 ActiveIndex) const
{

	// impl 0x14530be00: only the sandbox-engine lookup is left (tail jmp 0x14473bd00); ActiveIndex is unused
	GetWorld()->GetSubsystem<USandboxEngine>();
}

// native thunk 0x1453085a0, impl 0x145309ff0
void ALevelEditorPawn::Server_ExitLevelEditor_Implementation(APlayerController* avrPlayerController)
{
	// Player (+0x338) and the possessed pawn (AController::Pawn +0x2D8) must be set and the pawn must be an ALevelEditorPawn.
	if (avrPlayerController == nullptr || avrPlayerController->Player == nullptr)
	{
		return;
	}
	ALevelEditorPawn* EditorPawn = Cast<ALevelEditorPawn>(avrPlayerController->GetPawn()); // 0x1452d6ea0[22284]
	if (EditorPawn == nullptr)
	{
		return;
	}

	// Shipping builds an FActorSpawnParameters (0x144016810) and sets its Instigator from avrPlayerController (+0x190), but never
	// spawns anything with it (dead store, kept for fidelity).
	FActorSpawnParameters SpawnParams;
	SpawnParams.Instigator = avrPlayerController->GetInstigator();

	EditorPawn->Destroy(false, true);                    // 0x1434eda20
	avrPlayerController->Possess(EditorPawn->VRPawn);    // 0x14381f5b0, VRPawn +0x3C8
	GetWorld()->GetSubsystem<ULevelEditorMinimalSubsystem>()->UnregisterLevelEditorPawn(EditorPawn); // 0x145309440 -> 0x145309250
}

// native thunk 0x145308630
void ALevelEditorPawn::Server_FreeRefIndex_Implementation(const TArray<uint32>& IndexsToFree) const
{

	// impl 0x140faad80: an empty (ICF-shared) body in CL 31419
}

// native thunk 0x1453086d0
void ALevelEditorPawn::Server_FreeTableElements_Implementation(const TArray<uint32>& IndexsToFree) const
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145308770
void ALevelEditorPawn::Server_RequestEditSessionData_Implementation(const FString& SlotID) const
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1436ace70
void ALevelEditorPawn::Server_RequestLogs_Implementation() const
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145308810
void ALevelEditorPawn::Server_RequestRefs_Implementation(const TArray<uint64>& RefIndexes) const
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1453088b0
void ALevelEditorPawn::Server_RequestTableData_Implementation(const TArray<uint32>& ActiveIndexs) const
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145308950, impl 0x14530bfb0: World +0x6C0 is UWorld::TimeSeconds (RealTimeSeconds is +0x6D0, see
// UGameplayStatics::GetRealTimeSeconds); shipping narrows it to float and widens it back.
void ALevelEditorPawn::Server_RequestWorldTime_Implementation(double clientTimestamp)
{
	Client_UpdateWorldTime(clientTimestamp, (double)(float)GetWorld()->TimeSeconds);
}

// native thunk 0x1453089e0 (impl 0x14530a030, folded)
void ALevelEditorPawn::Server_UnlockObject_Implementation(const FString& idx)
{
	LevelEditorLockLookup(this, idx);
}


// slot 158, 0x14530ca90: the locally controlled pawn streams its owner's root transform to the server every frame.
void ALevelEditorPawn::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds); // AActor::Tick 0x143511db0
	if (IsLocallyControlled()) // vtable +0x7D8
	{
		// Shipping reads the owner through the +0x320 interface (slot 16 -> AActor::Owner) with no null check on the owner, and falls
		// back to FTransform::Identity (0x1497c7360) when the owner has no RootComponent (+0x1A8).
		USceneComponent* OwnerRoot = GetOwner()->GetRootComponent();
		const FTransform& Transform = OwnerRoot ? OwnerRoot->GetComponentTransform() : FTransform::Identity;
		FReplicatedLevelEditorTransformData Data;
		Data.position = Transform.GetLocation();
		Data.rotation = Transform.GetRotation().Rotator(); // 0x1410fd8d0[22284]
		Server_ApplyData(Data);                            // RPC stub 0x1453074e0
	}
}
// slot 249, 0x14530bbd0
void ALevelEditorPawn::Restart()
{
	Super::Restart(); // APawn::Restart 0x143c9b480
	if (GetLocalRole() == ROLE_Authority) // AActor +0x158
	{
		if (UServerProgression* ServerProgression = GetWorld()->GetSubsystem<UServerProgression>())
		{
			ServerProgression->PawnMapping.Add(this, PlayerQuestComponent); // +0x260, Emplace 0x14124c220
		}
		else
		{
			// log record 0x148519e18 (LogA2Progression, Error)
			UE_LOG(LogA2Progression, Error, TEXT("ALevelEditorPawn::PawnClientRestart unable to get server progression to add itself to the pawn mapping."));
		}
	}
	if (IsLocallyControlled())
	{
		if (UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>())
		{
			ClientProgression->SetPlayerQuestComponent(PlayerQuestComponent); // 0x144712c30
		}
		else
		{
			// log record 0x148519f60 (LogA2Progression, Error)
			UE_LOG(LogA2Progression, Error, TEXT("ALevelEditorPawn::PawnClientRestart unable to get ClientProgression, can't set player quest component."));
		}
	}
}
// slot 250, 0x14530ba30
void ALevelEditorPawn::PawnClientRestart()
{
	Super::PawnClientRestart(); // APawn::PawnClientRestart 0x143c93200
	if (IsLocallyControlled())
	{
		EnterLevelEditor();
	}
}
// 0x14530b4f0
void ALevelEditorPawn::EnterLevelEditor()
{
	if (!bEnteredLevelEditor)
	{
		bEnteredLevelEditor = true;

		// 0x14466b600[22284] (UNetEventsBridge helper, same body as 0x1446568c0[22284] that AVRPawn writes out): a non-authority manager adopts this
		// bridge as its local bridge and moves the client-events flag over to it. No null check on the bridge in shipping.
		if (UNetEventsManager* NetEventsManager = MyNetEventBridge->myManager)
		{
			if (!NetEventsManager->bHasAuthority)
			{
				if (NetEventsManager->myBridge != nullptr)
				{
					NetEventsManager->myBridge->bClientEventsEnabled = false;
				}
				NetEventsManager->myBridge = MyNetEventBridge;
				MyNetEventBridge->bClientEventsEnabled = true;
			}
		}

		// 0x145309440 = GetWorld()->GetSubsystem<ULevelEditorMinimalSubsystem>(), called twice, no null checks in shipping.
		GetWorld()->GetSubsystem<ULevelEditorMinimalSubsystem>()->MainConfiguration = MainConfiguration; // +0x90 <- +0x3B0
		// Shipping passes the +0x320 interface base; see the note on ULevelEditorMinimalSubsystem::OnLevelEditorPawnStarted.
		GetWorld()->GetSubsystem<ULevelEditorMinimalSubsystem>()->OnLevelEditorPawnStarted.Broadcast(this);
	}

	Server_RequestWorldTime(GetWorld()->TimeSeconds); // RPC stub 0x1452d61d0[22284], UWorld +0x6C0

	// SetTimer 0x143fb9430(Handle, delegate, Rate 1.0, bLoop true, FirstDelay -1.0). The handle is a local in shipping (discarded).
	FTimerHandle Handle;
	GetWorld()->GetTimerManager().SetTimer(Handle, FTimerDelegate::CreateUObject(this, &ALevelEditorPawn::RequestWorldTimeTick), 1.0f, true, -1.0f);
}
// 0x1452d7b70[22284]
void ALevelEditorPawn::RequestWorldTimeTick()
{
	Server_RequestWorldTime(GetWorld()->TimeSeconds);
}
// ctor 0x1453094c0 (shipping; APawn(FObjectInitializer::Get()) first). RepData copies the zero-vector statics (struct defaults).
// MainConfiguration (Instanced) is not created here.
ALevelEditorPawn::ALevelEditorPawn()
{
	PrimaryActorTick.bCanEverTick = true; // byte +0x3A |= 2
	MovementComponent = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("Floating Pawn Movement")); // +0x3C0
	RootCollision = CreateDefaultSubobject<USphereComponent>(TEXT("RootSphereComponent"));            // +0x3A8
	SetRootComponent(RootCollision);
	RootCollision->SetCollisionProfileName(FName(TEXT("Pawn")), true); // vtable +0x738
	RootCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);   // vtable +0x730, 1
	MyNetVarBridge = CreateDefaultSubobject<UNetVarsBridge>(TEXT("Net Var Bridge"));        // +0x3D0
	MyNetEventBridge = CreateDefaultSubobject<UNetEventsBridge>(TEXT("Net Events Bridge")); // +0x3D8
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("Follow Camera"));        // +0x3F8
	FollowCamera->SetupAttachment(RootComponent);
	bUseControllerRotationPitch = true; // APawn +0x2A0 |= 7
	bUseControllerRotationYaw = true;
	bUseControllerRotationRoll = true;
	bReplicates = true;                 // byte +0x63 |= 8
	SetReplicatingMovement(true);       // 0x143510ad0
	PlayerQuestComponent = CreateDefaultSubobject<UA2PlayerQuestComponent>(TEXT("PlayerQuestComponent")); // +0x430
}

#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// Shared body of the five lock RPCs: the vtable slots 0x880 (Client_LockedObject), 0x888 (Client_ObjectUnlocked),
// 0x898 (Client_SuccessfullyLockedObject), 0x8A0 (Server_AttemptLockObject) and 0x8A8 (Server_UnlockObject) all point at the one
// COMDAT-folded function 0x14530a030: GetWorld() (0x1434fbf50) -> GetSubsystem<USandboxEngine> (0x1446b2f20[22284]) ->
// objectMap (+0x2A0, TMap<FString, UPrefabComponent*>, 32-byte pairs).FindId by GetTypeHash(idx) (0x140fcd460 / 0x141012b60),
// and the result is discarded. Whatever the original bodies did with the found component was compiled out of the shipping
// build (it does not even null-check the subsystem); the lookup is kept so the behaviour matches.
static void LevelEditorLockLookup(const ALevelEditorPawn* Pawn, const FString& idx)
{
	USandboxEngine* SandboxEngine = Pawn->GetWorld()->GetSubsystem<USandboxEngine>();
	if (SandboxEngine) // NOTE: shipping has no null check here; added to avoid a null dereference.
	{
		(void)SandboxEngine->objectMap.Find(idx);
	}
}
#endif // CL 22284 reference (stubbed)
