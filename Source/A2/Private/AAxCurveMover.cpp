#include "AAxCurveMover.h"
#include "Curves/CurveVector.h"

// shipping 0x145355e00
AAxCurveMover::AAxCurveMover()
{
	LastKeyTime = 0.f;
}

// slot 114, shipping 0x14546c680: the curve loops over its first channel's key range.
void AAxCurveMover::BeginPlay()
{
	Super::BeginPlay(); // 0x14546c700
	if (MovementCurve != nullptr) // +0x358
	{
		LastKeyTime = 1.0f;
		if (MovementCurve->FloatCurves[0].Keys.Num() <= 1) // +0x30 / +0xA8
		{
			UE_LOG(LogTemp, Warning, TEXT("AxCurveMover: Not enough keys")); // record 0x1486662e0
		}
		else
		{
			LastKeyTime = MovementCurve->FloatCurves[0].GetLastKey().Time; // 0x143854ee0
		}
	}
}

// slot 227, shipping 0x145493010 (ServerTime unused; CurrentTime is the paused-adjusted time)
void AAxCurveMover::Update(float ServerTime)
{
	if (MovementCurve != nullptr && !bIsPaused)
	{
		const FVector Value = MovementCurve->GetVectorValue(FMath::Fmod(CurrentTime, LastKeyTime)); // 0x140ff0770, 0x143856510
		CurrentLocation = DefaultRotation.RotateVector(Value); // 0x1410ad310
	}
}

// native thunk 0x145357650
FVector AAxCurveMover::GetTimelineInfoAtTime(float ServerTime)
{

	// impl 0x14547a120: the curve is sampled at ServerTime wrapped into [0, LastKeyTime) (fmodf 0x140ff0770, GetVectorValue 0x143856510)
	return MovementCurve->GetVectorValue(FMath::Fmod(ServerTime, LastKeyTime)); // +0x358, +0x350
}

