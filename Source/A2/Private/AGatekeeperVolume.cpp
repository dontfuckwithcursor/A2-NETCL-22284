#include "AGatekeeperVolume.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"
#include "UA2OnlineCommunicationsComponent.h"
#include "UA2AuthSubsystem.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/GameInstance.h"
#include "A2Log.h"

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

	// impl 0x14544ab10
	if (OtherActor == nullptr || !OtherActor->IsA<AVRPawn>() || !bPawnOverlapping)
	{
		return;
	}
	bool bLocked;
	switch (GatekeeperType) // +0x314; bLockedByType +0x310
	{
	case (EGatekeeperType)0: bLocked = bLockedByType[0]; break;
	case (EGatekeeperType)1: bLocked = bLockedByType[1]; break;
	case (EGatekeeperType)2: bLocked = bLockedByType[2]; break;
	case (EGatekeeperType)3: bLocked = bLockedByType[3]; break;
	default: bLocked = false; break;
	}
	if (!bLocked)
	{
		for (UBoxComponent* Collider : GateColliders)
		{
			Collider->SetCollisionProfileName(UCollisionProfile::BlockAllDynamic_ProfileName, true); // 0x149b1ac88
		}
		for (UStaticMeshComponent* Indicator : LockedIndicators)
		{
			Indicator->SetVisibility(false, true);
		}
		return;
	}
	for (UStaticMeshComponent* Indicator : LockedIndicators)
	{
		Indicator->SetVisibility(true, true);
	}
	if (!static_cast<APawn*>(OtherActor)->IsLocallyControlled())
	{
		return;
	}
	SavedPawn = Cast<AVRPawn>(OtherActor);
	bPawnOverlapping = PermCheckerCollider->IsOverlappingActor(OtherActor);
	if (GateCollider->GetCollisionProfileName() == UCollisionProfile::NoCollision_ProfileName) // +0x2A8, 0x143d67640
	{
		UE_LOG(LogTemp, Display, TEXT("GATEKEEPER: Pawn has left, re-locking gates")); // :175
		for (UBoxComponent* Collider : GateColliders)
		{
			Collider->SetCollisionProfileName(UCollisionProfile::BlockAllDynamic_ProfileName, true);
		}
	}
}

// native thunk 0x1453761c0
void AGatekeeperVolume::PermCheckerOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{

	// impl 0x14544ad30
	if (OtherActor == nullptr || !OtherActor->IsA<AVRPawn>() || bPawnOverlapping)
	{
		return;
	}
	bool bLocked;
	switch (GatekeeperType) // +0x314; bLockedByType +0x310
	{
	case (EGatekeeperType)0: bLocked = bLockedByType[0]; break;
	case (EGatekeeperType)1: bLocked = bLockedByType[1]; break;
	case (EGatekeeperType)2: bLocked = bLockedByType[2]; break;
	case (EGatekeeperType)3: bLocked = bLockedByType[3]; break;
	default: bLocked = false; break;
	}
	if (!bLocked)
	{
		for (UBoxComponent* Collider : GateColliders) // +0x2B0
		{
			if (Collider != nullptr)
			{
				Collider->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName, true); // vtable +0x738, 0x149b1ac70
			}
			else
			{
				UE_LOG(LogTemp, Error, TEXT("GateCollider is invalid")); // GatekeeperVolume.cpp:76
			}
		}
		for (UStaticMeshComponent* Indicator : LockedIndicators) // +0x2D0
		{
			if (Indicator != nullptr)
			{
				Indicator->SetVisibility(false, true); // 0x1437e13f0
			}
			else
			{
				UE_LOG(LogTemp, Error, TEXT("LockedIndicator is invalid")); // :87
			}
		}
		return;
	}
	for (UStaticMeshComponent* Indicator : LockedIndicators)
	{
		Indicator->SetVisibility(true, true);
	}
	if (!static_cast<APawn*>(OtherActor)->IsLocallyControlled()) // vtable +0x7D8 (OtherActor is an AVRPawn here)
	{
		return;
	}
	SavedPawn = Cast<AVRPawn>(OtherActor); // +0x2A0
	bPawnOverlapping = PermCheckerCollider->IsOverlappingActor(OtherActor); // 0x14378daa0
	if (SavedPawn->vrController->HasStationDashboardPermission(PermissionName, false, false)) // 0x1455d4af0
	{
		UE_LOG(LogTemp, Display, TEXT("User has correct permission")); // :107
		for (UBoxComponent* Collider : GateColliders)
		{
			Collider->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName, true);
		}
		if (AVRPlayerController* PC = Cast<AVRPlayerController>(SavedPawn->Controller))
		{
			CommunicationsComponent = PC->FindComponentByClass<UA2OnlineCommunicationsComponent>(); // vtable +0x6F0
			if (CommunicationsComponent != nullptr)
			{
				if (UA2AuthSubsystem* AuthSubsystem = GetGameInstance()->GetSubsystem<UA2AuthSubsystem>()) // 0x1454256d0
				{
					// TODO(ida31419 0x14544b01e): shipping copies the FString at AuthSubsystem+0xF0 (0x14520e470), appends
					// "WINDOWS" to the copy and discards it; no accessor for that member exists yet, and the result is unused.
					ActiveChannelId = VolumeChannelId; // +0x320 <- +0x330
				}
			}
		}
	}
}

