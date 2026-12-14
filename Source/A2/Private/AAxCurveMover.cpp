#include "AAxCurveMover.h"
#include "Curves/CurveVector.h"

// native thunk 0x145357650
FVector AAxCurveMover::GetTimelineInfoAtTime(float ServerTime)
{

	// impl 0x14547a120: the curve is sampled at ServerTime wrapped into [0, LastKeyTime) (fmodf 0x140ff0770, GetVectorValue 0x143856510)
	return MovementCurve->GetVectorValue(FMath::Fmod(ServerTime, LastKeyTime)); // +0x358, +0x350
}

