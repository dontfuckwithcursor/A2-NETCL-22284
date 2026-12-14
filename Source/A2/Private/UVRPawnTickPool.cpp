#include "UVRPawnTickPool.h"
#include "AVRPawn.h"

// 0x1453a2c30
UClass* UVRPawnTickPool::GetActorClass() const
{
	return AVRPawn::StaticClass();
}
