#include "AAxMover.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"

// native thunk 0x1453574d0
void AAxMover::DebugColorChangesByDistance()
{

	// impl 0x145476510: red while moving by WPO (mode 1), green-ish while moving the component (mode 2)
	if (CurrentMode == 1) // +0x2D8
	{
		WPOMaterial->SetVectorParameterValue(FName("Color"), FLinearColor(1.0f, 0.0f, 0.0f, 1.0f)); // 0x143b17cd0, 0x147408c90
	}
	if (CurrentMode == 2 && !bDisableComponentMove) // +0x330
	{
		WPOMaterial->SetVectorParameterValue(FName("Color"), FLinearColor(0.0f, 1.0f, 0.1f, 1.0f)); // 0x14866b160
	}
}

// native thunk 0x145357530
void AAxMover::FullMoveUpdate(float ServerTime)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145358970
void AAxMover::PauseMovement()
{

	// impl 0x1435fa590
	bIsPaused = true;
}

// native thunk 0x1453589d0
void AAxMover::PlayMovement()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1453589f0
void AAxMover::ResetComponentTransform()
{

	// impl 0x1454831f0
	MeshComponent->SetRelativeLocationAndRotation(FVector::ZeroVector, DefaultRotation, false, nullptr, ETeleportType::None); // 0x1437df070
}

// native thunk 0x145358a30
void AAxMover::ResetWPO()
{

	// impl 0x145483940
	MeshComponent->SetCustomPrimitiveDataVector3(0, FVector::ZeroVector); // 0x143796660
}

// native thunk 0x145358b70
void AAxMover::TimeUpdate(float ServerTime, float DeltaTime)
{

	// impl 0x1454922d0: while paused the offset grows, so CurrentTime holds still
	if (bIsPaused)
	{
		OffsetDuration = DeltaTime + OffsetDuration;
	}
	CurrentTime = ServerTime - OffsetDuration;
}

// native thunk 0x142dfabd0
void AAxMover::Update(float ServerTime)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145358c40
void AAxMover::UpdateByMode(float ServerTime)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145358d90
void AAxMover::WPOMoveUpdate(float ServerTime)
{

	// impl 0x145493b50
	if (WPOMaterial != nullptr) // +0x2C8
	{
		MeshComponent->SetCustomPrimitiveDataVector3(0, CurrentLocation); // 0x143796660, +0x2E0
		return;
	}
	UE_LOG(LogTemp, Warning, TEXT("AxMover: WPO Material is not defined")); // record 0x148666598 (:162)
}

