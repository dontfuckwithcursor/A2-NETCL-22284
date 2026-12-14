#include "UAxMoverSubsystem.h"
#include "AAxMover.h"
#include "AVRPawn.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

// shipping 0x145487340: movers near the local view move their mesh component (mode 2, collision on); farther ones only offset the
// mesh by world-position offset (mode 1, collision off); beyond WPO_MOVE_DISTANCE they are hidden (mode 0).
void UAxMoverSubsystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	TArray<AAxMover*> WPOMovers;
	TArray<AAxMover*> ComponentMovers;
	APlayerController* PlayerController = GetWorld()->GetFirstPlayerController(); // 0x144027dc0
	if (PlayerController == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("AxMoverSubsystem: PlayerController is null")); // record 0x148666680
		return;
	}
	APawn* Pawn = PlayerController->GetPawn(); // +0x2E0
	if (Pawn == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("AxMoverSubsystem: Pawn is null")); // record 0x148666750
		return;
	}
	const FVector ViewLocation = Pawn->GetActorLocation();
	if (AVRPawn* VRPawn = Cast<AVRPawn>(Pawn))
	{
		ServerWorldTime = (float)VRPawn->GetServerWorldTime();
	}
	else
	{
		ServerWorldTime = (float)GetWorld()->RealTimeSeconds; // world +0x6D0
	}

	for (AAxMover* Mover : Movers)
	{
		if (Mover->bIsPaused) // +0x344
		{
			Mover->OffsetDuration += DeltaTime; // +0x340 (TimeUpdate 0x1454922d0, inlined)
		}
		Mover->CurrentTime = ServerWorldTime - Mover->OffsetDuration; // +0x348
		const double DistSquared = FVector::DistSquared(Mover->GetActorLocation() + Mover->CurrentLocation, ViewLocation);
		if (DistSquared > Mover->COMPONENT_MOVE_DISTANCE) // +0x334 (squared in BeginPlay)
		{
			if (DistSquared > Mover->WPO_MOVE_DISTANCE) // +0x338
			{
				Mover->CurrentMode = EMoveMode::NoUpdate;
				Mover->MeshComponent->SetVisibility(false, true); // 0x1437e13f0
			}
			else
			{
				if (Mover->CurrentMode != EMoveMode::WPOMove)
				{
					Mover->MeshComponent->SetRelativeLocationAndRotation(FVector::ZeroVector, Mover->DefaultRotation); // 0x1437df070
					Mover->MeshComponent->SetVisibility(true, true);
					Mover->MeshComponent->SetCollisionProfileName(FName("NoCollision"), true); // vtable +0x738
				}
				if (!Mover->bIsPaused)
				{
					WPOMovers.Add(Mover);
				}
				Mover->CurrentMode = EMoveMode::WPOMove;
			}
		}
		else
		{
			if (Mover->CurrentMode != EMoveMode::ComponentMove)
			{
				Mover->MeshComponent->SetCustomPrimitiveDataVector3(0, FVector::ZeroVector); // 0x143796660
				Mover->MeshComponent->SetVisibility(true, true);
				Mover->MeshComponent->SetCollisionProfileName(FName("BlockAllDynamic"), true);
			}
			Mover->CurrentMode = EMoveMode::ComponentMove;
			if (!Mover->bIsPaused)
			{
				ComponentMovers.Add(Mover);
			}
		}
	}
	for (AAxMover* Mover : WPOMovers)
	{
		Mover->Update(ServerWorldTime); // vtable +0x718
		Mover->UpdateByMode(ServerWorldTime); // 0x145493290
	}
	for (AAxMover* Mover : ComponentMovers)
	{
		Mover->Update(ServerWorldTime);
		Mover->UpdateByMode(ServerWorldTime); // (inlined)
	}
}

TStatId UAxMoverSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UAxMoverSubsystem, STATGROUP_Tickables);
}

