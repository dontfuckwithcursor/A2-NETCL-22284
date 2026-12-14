#include "AA2GatlingBallGun.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"
#include "Engine/World.h"
#include "TimerManager.h"

void AA2GatlingBallGun::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AA2GatlingBallGun, AmmoCount);
	DOREPLIFETIME(AA2GatlingBallGun, bGunReloading);
}

// native thunk 0x14531d9e0
AActor* AA2GatlingBallGun::LoadBulletBeforeShooting(const FVector& BulletLocation)
{
	// TODO: reconstruct from IDA
	return nullptr;
}

// native thunk 0x14531dfa0
void AA2GatlingBallGun::OnGrabbedCallback(UGrabComponent* GrabComponent)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14531e030
void AA2GatlingBallGun::OnProcessHeldCallback(UGrabComponent* GrabComponent)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14531e150
void AA2GatlingBallGun::OnReleasedCallback(UGrabComponent* GrabComponent)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14531e1e0
void AA2GatlingBallGun::OnRep_AmmoCount()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14531e2a0
void AA2GatlingBallGun::OnTriggerActionCallback(AVRPawn* OwnerPawn, UGrabComponent* Grabber, bool bActionState, EControllerHand Hand)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14531e4d0
void AA2GatlingBallGun::PutAmmoActorBackInMagazine(AActor* AmmoActor)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14531e670
void AA2GatlingBallGun::ReloadOneBullet()
{

	// impl 0x1453cbc60
	if (ActiveAmmoActors.Num() != 0) // +0x2E8
	{
		PutAmmoActorBackInMagazine(ActiveAmmoActors[0]);
	}
	if (ActiveAmmoActors.Num() == 0)
	{
		GetWorld()->GetTimerManager().ClearTimer(ServerReloadTimerHandle); // +0x380 (FindTimer 0x143fada60, 0x143fb8fa0, then invalidated)
		bGunReloading = false; // +0x36E
		MARK_PROPERTY_DIRTY_FROM_NAME(AA2GatlingBallGun, bGunReloading, this); // rep index 11
	}
}

// native thunk 0x14531e690
void AA2GatlingBallGun::ReloadWeapon()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14531e6b0
void AA2GatlingBallGun::ReloadWeaponOnRelease(UGrabComponent* GrabComponent)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14531ec40
void AA2GatlingBallGun::UpdateServerTriggerStateOnServer(bool bNewTriggerState, const FVector& Start, const FVector& AimDirection)
{
	// TODO: reconstruct from IDA
}

