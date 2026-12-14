#include "AGatekeeperVolume.h"

// native thunk 0x145375aa0
void AGatekeeperVolume::HandleNetVarUpdate()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145375b80
bool AGatekeeperVolume::IsVolumeLocked() const
{

	// impl 0x145443430
	const uint8 Type = (uint8)GatekeeperType; // +0x314
	return Type <= 3 ? bLockedByType[Type] : false;
}

// native thunk 0x145376060
void AGatekeeperVolume::PermCheckerEndOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1453761c0
void AGatekeeperVolume::PermCheckerOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// TODO: reconstruct from IDA
}

