// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1455678b0): cited-game function CHANGED since CL 22284 (0x1454a47a0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145590be0): cited-game function CHANGED since CL 22284 (0x1454cd820); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145591b80): cited-game function CHANGED since CL 22284 (0x1454ce3e0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145592150): cited-game function CHANGED since CL 22284 (0x1454ce9b0); re-reconstruct from the 31419 binary
// NOTE: Done: ctor defaults (inlined into the ictor), OnWorldBeginPlay 0x145578d40, Tick 0x145590be0 (FTickableGameObject slot 0 of the
// NOTE:   secondary vtable 0x14854f650), UpdateLODComponent 0x1455678b0, the a2.SpectatorForceCodeLODsOff CVar (static init 0x140f0ad90[22284]).
// NOTE: 0x145591b80 / 0x145592150 (listed in the bin2 #4 handoff) are NOT LOD code (they lock a critical section; gravity-related).
#include "UA2LODSubsystem.h"
#include "AVRPawn.h"
#include "UA2GameInstance.h"
#include "UA2LODComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "HAL/IConsoleManager.h"

static TAutoConsoleVariable<bool> CVarSpectatorForceCodeLODsOff(
	TEXT("a2.SpectatorForceCodeLODsOff"),
	false,
	TEXT("Turns off all code-related lods, for use when recording replays in spectator. \n")
	TEXT("false: (default) LODs are enabled (fastest)\n")
	TEXT("true: LODs are disabled (slowest)\n"));

// slot 91, 0x145578d40
void UA2LODSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	LODEntries.Reserve(100);
	GameInstance = Cast<UA2GameInstance>(InWorld.GetGameInstance());
	bIsListenServer = GetWorld() && GetWorld()->GetNetMode() == NM_ListenServer;
}

TStatId UA2LODSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UA2LODSubsystem, STATGROUP_Tickables);
}

// FTickableGameObject slot 0, 0x145590be0
void UA2LODSubsystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bIsListenServer)
	{
		return;
	}

	if (!Pawn.IsValid())
	{
		Pawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld());
	}
	if (!Pawn.IsValid())
	{
		if (GetWorld()->GetFirstPlayerController() && GetWorld()->GetFirstPlayerController()->GetPawn())
		{
			Pawn = GetWorld()->GetFirstPlayerController()->GetPawn();
			UE_LOG(LogTemp, Display, TEXT("Assigned Spectator or LevelEditor Pawn to A2LODSubsystem"));
		}
	}
	if (!Pawn.IsValid())
	{
		return;
	}

	const FVector ViewerLocation = Pawn.Get()->GetActorLocation();
	const bool bForceVisible = CVarSpectatorForceCodeLODsOff.GetValueOnGameThread();

	for (FA2LODSubsystemEntry& Entry : LODEntries)
	{
		Entry.UpdateAccumulator += FMath::Min(DeltaTime * Entry.UpdateRate, 0.99f);
	}

	int32 NumUpdated = 0;
	while (LODEntries.Num() > 0 && NumUpdated < 40)
	{
		if (NextEntryIndex >= LODEntries.Num())
		{
			NextEntryIndex = 0;
			return;
		}
		FA2LODSubsystemEntry& Entry = LODEntries[NextEntryIndex++];
		if (Entry.UpdateAccumulator >= 1.f)
		{
			Entry.UpdateAccumulator = 0.f;
			UpdateLODComponent(Entry, ViewerLocation, bForceVisible);
			++NumUpdated;
		}
	}
}

// 0x1455678b0
void UA2LODSubsystem::UpdateLODComponent(FA2LODSubsystemEntry& Entry, const FVector& ViewerLocation, bool bForceVisible)
{
	UA2LODComponent* Component = Entry.Component;
	AActor* Owner = Component->GetOwner();
	const FVector OwnerLocation = Owner->GetActorLocation();
	const float Distance = FVector::Distance(ViewerLocation, OwnerLocation);

	bool bInView;
	if (bForceVisible)
	{
		bInView = true;
	}
	else if (Pawn == Owner)
	{
		bInView = true;
	}
	else
	{
		bInView = GameInstance->IsSphereInViewFrustum(OwnerLocation, Component->LODRadius);
	}

	Component->UpdateLOD(Distance, bInView); // +0xAC / +0xB0, then every listener in +0xC0 (slot 2)

	Entry.UpdateRate = FMath::Max(FMath::Min((13800.f - FMath::Min(Distance, 15000.f)) * (1.f / 13800.f), 1.f), 0.f) * 44.f + 2.f;
}
