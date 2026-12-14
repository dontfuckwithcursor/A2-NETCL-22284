#include "AA2GatlingBallGun.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "ADiscEntity.h"
#include "AObjectPoolingManager.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "UA2HapticsComponent.h"
#include "UA2LODComponent.h"
#include "UA2PhysicsSync.h"
#include "UA2SoundComponent.h"
#include "UGrabComponent.h"
#include "UGrabbableComponent.h"
#include "UA2RollbackPlayer.h"
#include "URollbackGrabberRef.h"

// 0x1453b7070
AA2GatlingBallGun::AA2GatlingBallGun()
{
	AmmoCount = 1;
	LastAmmoCount = 1;
	MaxAmmoCount = 1;
	ReloadSpeedPerBullet = 0.33f;
	BulletRelativeStartLocation = FVector::ZeroVector;
	FallbackPoolingLocation = FVector::ZeroVector;
	CurrentPoolingLocation = FVector::ZeroVector;
	AmmoISMBulletOffset = FVector(0.0, 0.0, -15.0);
	PrimaryActorTick.bCanEverTick = false; // +0x3A &= 0xF9
	PrimaryActorTick.bStartWithTickEnabled = false;
	bReplicates = true;                    // +0x67 |= 8
	NetCullDistanceSquared = 10000000000.f; // +0x178
	NetUpdateFrequency = 10.f;              // +0x180

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);
	Mesh->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly); // vtable +0x730
	Mesh->bNavigationRelevant = false;      // +0x92 &= ~0x20
	Mesh->SetCanEverAffectNavigation(false); // 0x143717ce0

	GrabbableComponent = CreateDefaultSubobject<UGrabbableComponent>(TEXT("GrabbableComponent"));
	GrabbableComponent->SetupAttachment(RootComponent);

	PhysicsSync = CreateDefaultSubobject<UA2PhysicsSync>(TEXT("PhysicsSync"));

	LODComponent = CreateDefaultSubobject<UA2LODComponent>(TEXT("A2LODComponent"));
	if (LODComponent == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("LODComponent Was null in constructor!")); // :43
	}

	AmmoISM = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("AmmoISM"));
	AmmoISM->SetupAttachment(RootComponent);

	GunSoundComponent = CreateDefaultSubobject<UA2SoundComponent>(TEXT("BallSoundComponent"));
	GunSoundComponent->SetupAttachment(RootComponent);
	GunSoundComponent->isStationary = false; // +0x258
	UA2SoundComponent::RegisterWwiseGameObject(GunSoundComponent, "BallGatlingGun_GunSoundComponent"); // 0x14521f640, vtable +0x210 (inlined)
}

// slot 114, 0x1453b9b50
void AA2GatlingBallGun::BeginPlay()
{
	Super::BeginPlay(); // 0x1434e8890
	UWorld* World = GetWorld();
	if (World != nullptr && World->GetNetMode() == NM_Standalone) // 0x14402cf90 == 0
	{
		CurrentPoolingLocation = FallbackPoolingLocation;
		if (AActor* PoolingManager = UGameplayStatics::GetActorOfClass(GetWorld(), AObjectPoolingManager::StaticClass())) // 0x143909e20
		{
			CurrentPoolingLocation = PoolingManager->GetActorLocation();
		}
		FActorSpawnParameters SpawnParams; // 0x144016810
		SpawnParams.ObjectFlags |= RF_Transient;
		SpawnParams.Owner = this;
		for (int32 i = 0; i < MaxAmmoCount; ++i)
		{
			AActor* Ammo = GetWorld()->SpawnActor<AActor>(BulletClass, CurrentPoolingLocation, FRotator::ZeroRotator, SpawnParams); // 0x143aabd40
			if (Ammo != nullptr)
			{
				if (ADiscEntity* Disc = Cast<ADiscEntity>(Ammo))
				{
					Disc->Freeze(true, true); // 0x1453f9240
					Disc->SetIsPooled(true);  // 0x1454163c0
				}
				PooledAmmoActors.Add(Ammo);
			}
		}
		GrabbableComponent->OnReleasedOnServer.AddDynamic(this, &AA2GatlingBallGun::ReloadWeaponOnRelease); // +0x2E8
	}
	GrabbableComponent->OnGrabbed.AddDynamic(this, &AA2GatlingBallGun::OnGrabbedCallback);         // +0x2C8
	GrabbableComponent->OnReleased.AddDynamic(this, &AA2GatlingBallGun::OnReleasedCallback);       // +0x2D8
	GrabbableComponent->OnProcessHeld.AddDynamic(this, &AA2GatlingBallGun::OnProcessHeldCallback); // +0x328
	LastAmmoCount = MaxAmmoCount;
}

// 0x1453ce430
void AA2GatlingBallGun::PlayHapticOneShot(TObjectPtr<UMetaXRHapticClip> Clip, UGrabComponent* Grabber, float Amplitude, float DurationScale)
{
	if (Grabber == nullptr || Grabber->Pawn == nullptr || !Grabber->Pawn->IsLocallyControlled()) // +0xC8, vtable +0x7D8
	{
		return;
	}
	const EPlayerHand Hand = Grabber->isLeftHand ? PlayerLeftHand : PlayerRightHand; // +0xEC
	Grabber->Pawn->HapticsPlayer->PlayWithInputs(Hand, Clip, Amplitude, 0.f, false, 512); // 0x145579440
	HapticStartTime = GetWorld()->TimeSeconds;
	HapticDuration = Grabber->Pawn->HapticsPlayer->GetClipDuration(Hand) * DurationScale; // 0x14556c780
	HapticState = 2;
}

// 0x1453cb3f0
void AA2GatlingBallGun::PlayTriggerFeedback(UGrabComponent* Grabber)
{
	GunSoundComponent->PostAkEvent(TriggerSound, 0, nullptr, nullptr); // vtable +0x600
	PlayHapticOneShot(HapticTriggerClip, Grabber, 10.f, 0.5f);
}

// 0x1453d2550
void AA2GatlingBallGun::UpdateMoveHaptics(TObjectPtr<UMetaXRHapticClip> Clip, UGrabComponent* Grabber)
{
	if (Grabber == nullptr || Grabber->Pawn == nullptr || !Grabber->Pawn->IsLocallyControlled())
	{
		return;
	}
	// controller +0x9C0 (OculusXR device type): no move loop on Quest 2 (2) / Quest 2 Link (103)
	const uint8 DeviceType = Grabber->Pawn->vrController->CachedDeviceType;
	if (DeviceType == 103 || DeviceType == 2)
	{
		return;
	}
	const EPlayerHand Hand = Grabber->isLeftHand ? PlayerLeftHand : PlayerRightHand;
	const FTransform& Frame = RootComponent != nullptr ? RootComponent->GetComponentTransform() : FTransform::Identity;
	const FVector Location = Frame.TransformPosition(BulletRelativeStartLocation);
	const float Elapsed = GetWorld()->TimeSeconds - HapticStartTime;
	switch (HapticState)
	{
	case 2:
		if (Elapsed <= HapticDuration)
		{
			return;
		}
		// fall through: the one-shot is over, restart the loop
	case 0:
		Grabber->Pawn->HapticsPlayer->PlayWithInputs(Hand, Clip, 0.f, 1.f, true, 512);
		HapticState = 1;
		LastHapticLocation = Location;
		LastHapticVelocity = FVector::ZeroVector;
		// fall through
	case 1:
	{
		const FVector Velocity = (Location - LastHapticLocation) * (1.0 / GetWorld()->DeltaTimeSeconds); // World +0x6E4
		const float Speed = FMath::Clamp((float)Velocity.Size() * 0.025f, 0.f, 1.f);
		const float Acceleration = FMath::Clamp((float)(Velocity - LastHapticVelocity).Size() * 0.025f, 0.f, 1.f);
		Grabber->Pawn->HapticsPlayer->SetAmplitude(Hand, Speed * 1.75f + 0.25f + Acceleration * Speed * 2.f); // 0x14557fa10
		Grabber->Pawn->HapticsPlayer->SetFrequencyShift(Hand, Speed - 1.f); // 0x1455818e0
		LastHapticLocation = Location;
		LastHapticVelocity = Velocity;
		break;
	}
	default:
		break;
	}
}

void AA2GatlingBallGun::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AA2GatlingBallGun, AmmoCount);
	DOREPLIFETIME(AA2GatlingBallGun, bGunReloading);
}

// native thunk 0x14531d9e0
AActor* AA2GatlingBallGun::LoadBulletBeforeShooting(const FVector& BulletLocation)
{

	// impl 0x1453c9860
	UWorld* World = GetWorld();
	if (World != nullptr && World->GetNetMode() == NM_Client)
	{
		UE_LOG(LogTemp, Error, TEXT("Can't call AA2GatlingBallGun::RequestFiringBullet without World Authority!")); // :149
		return nullptr;
	}
	const double Now = GetWorld()->TimeSeconds;
	if (PooledAmmoActors.Num() <= 0 || (float)(Now - TimeLastBulletFired) <= FireRate)
	{
		return nullptr;
	}
	AActor* Bullet = PooledAmmoActors[0];
	PooledAmmoActors.RemoveAtSwap(0);
	ActiveAmmoActors.Add(Bullet);
	AmmoCount = PooledAmmoActors.Num();
	MARK_PROPERTY_DIRTY_FROM_NAME(AA2GatlingBallGun, AmmoCount, this); // rep index 10
	OnRep_AmmoCount();
	if (ADiscEntity* Disc = Cast<ADiscEntity>(Bullet))
	{
		Disc->SetOwnerServer();     // 0x1454166e0
		Disc->DisableSimulation();  // 0x1453f3f70
		TimeLastBulletFired = Now;
		Disc->TimeLastUsedByPoolingManager = Now;
		const FRotator Rotation = RootComponent != nullptr ? RootComponent->GetComponentRotation() : FRotator::ZeroRotator;
		Disc->SetActorLocationAndRotation(BulletLocation, Rotation, false, nullptr, ETeleportType::TeleportPhysics); // 0x14350ce60
		Disc->SetActorEnableCollision(true); // 0x14350c900
		Disc->EnterAllOneillGravityVolumes(); // 0x1453ef490
		Disc->SetActorTickEnabled(true); // vtable +0x480
		Disc->SetIsPooled(false);
		Disc->UnFreeze(true); // 0x145420330
	}
	return Bullet;
}

// native thunk 0x14531dfa0
void AA2GatlingBallGun::OnGrabbedCallback(UGrabComponent* GrabComponent)
{

	// impl 0x1453ca4c0
	if (GrabComponent != nullptr && GrabComponent->Pawn != nullptr && GrabComponent->Pawn->IsLocallyControlled())
	{
		LastGrabber = GrabComponent;
		GrabComponent->Pawn->OnTriggerAction.AddUniqueDynamic(this, &AA2GatlingBallGun::OnTriggerActionCallback); // +0x16E0
	}
}

// native thunk 0x14531e030
void AA2GatlingBallGun::OnProcessHeldCallback(UGrabComponent* GrabComponent)
{

	// impl 0x1453ca7d0
	if (GrabComponent != nullptr && GrabComponent->Pawn != nullptr && GrabComponent->Pawn->IsLocallyControlled())
	{
		UpdateMoveHaptics(HapticMoveLoop, GrabComponent);
	}
}

// native thunk 0x14531e150
void AA2GatlingBallGun::OnReleasedCallback(UGrabComponent* GrabComponent)
{

	// impl 0x1453ca8c0
	if (GrabComponent == nullptr || GrabComponent->Pawn == nullptr || !GrabComponent->Pawn->IsLocallyControlled())
	{
		bLocalTriggerState = false;
		return;
	}
	if (GrabComponent->Pawn->OnTriggerAction.IsAlreadyBound(this, &AA2GatlingBallGun::OnTriggerActionCallback))
	{
		GrabComponent->Pawn->OnTriggerAction.RemoveDynamic(this, &AA2GatlingBallGun::OnTriggerActionCallback);
	}
	if (LastGrabber != nullptr)
	{
		LastGrabber = nullptr;
	}
	if (GrabComponent->Pawn != nullptr && GrabComponent->Pawn->IsLocallyControlled())
	{
		GrabComponent->Pawn->HapticsPlayer->Stop(GrabComponent->isLeftHand ? PlayerLeftHand : PlayerRightHand); // 0x14558f980
		HapticState = 0;
	}
	if (bLocalTriggerState)
	{
		bLocalTriggerState = false;
		GrabComponent->Pawn->Server_SendTriggerStateDataWithStartLocAndDir(this, false, FVector::ZeroVector, FVector::ZeroVector); // 0x1453a60f0
	}
	GrabComponent->Server_BroadcastReleased(GrabbableComponent); // 0x14537eab0
}

// native thunk 0x14531e1e0
void AA2GatlingBallGun::OnRep_AmmoCount()
{

	// impl 0x1453cab50
	GetWorld();
	if (!bInstancedAmmoInitialized) // +0x2A0
	{
		TArray<FTransform> Transforms;
		const FQuat Rotation = FRotator::ZeroRotator.Quaternion(); // 0x1410a9780
		FVector Location = FVector::ZeroVector;
		for (int32 i = 0; i < MaxAmmoCount; ++i)
		{
			Transforms.Add(FTransform(Rotation, Location, FVector::OneVector));
			Location += AmmoISMBulletOffset; // +0x3A0
		}
		AmmoISM->AddInstances(Transforms, false, false, false); // vtable +0xAF0
		bInstancedAmmoInitialized = true;
	}
	if (LastAmmoCount < AmmoCount)
	{
		GunSoundComponent->PostAkEvent(ReloadSound, 0, nullptr, nullptr); // vtable +0x600
		PlayHapticOneShot(HapticBallReloadClip, LastGrabber, 10.f, 0.75f);
	}
	else if (LastAmmoCount > AmmoCount)
	{
		GunSoundComponent->PostAkEvent(ShootingSound, 0, nullptr, nullptr);
		PlayHapticOneShot(HapticShootClip, LastGrabber, 10.f, 0.5f);
	}
	int32 Missing = MaxAmmoCount - AmmoCount;
	LastAmmoCount = AmmoCount;
	for (int32 i = MaxAmmoCount - 1; i >= 0; --i)
	{
		FTransform Transform;
		AmmoISM->GetInstanceTransform(i, Transform, false); // 0x1439b3600
		if (Missing > 0)
		{
			Transform.SetScale3D(FVector::ZeroVector);
			AmmoISM->UpdateInstanceTransform(i, Transform, false, i == 0, false); // vtable +0xB20
			--Missing;
		}
		else
		{
			Transform.SetScale3D(FVector::OneVector);
			AmmoISM->UpdateInstanceTransform(i, Transform, false, i == 0, false);
		}
	}
}

// native thunk 0x14531e2a0
void AA2GatlingBallGun::OnTriggerActionCallback(AVRPawn* OwnerPawn, UGrabComponent* Grabber, bool bActionState, EControllerHand Hand)
{

	// impl 0x1453cb120
	if (bGunReloading) // +0x36E
	{
		bLocalTriggerState = bActionState;
		PlayTriggerFeedback(Grabber);
		return;
	}
	URollbackGrabberRef* GrabberRef = Grabber->isLeftHand ? OwnerPawn->RollbackPlayerComponent->LeftGrabberRef : OwnerPawn->RollbackPlayerComponent->RightGrabberRef; // +0x7B0 -> +0xFF0/+0xFF8
	if (GrabberRef == nullptr)
	{
		return;
	}
	UGrabbableComponent* Held = GrabberRef->GrabberState->CurrentGrabbable; // +0x38 -> +0x08
	if (Held == nullptr || GrabbableComponent == nullptr || GrabbableComponent != Held || bActionState == bLocalTriggerState)
	{
		return;
	}
	bLocalTriggerState = bActionState;
	const FVector Direction = RootComponent != nullptr ? RootComponent->GetRightVector() : FVector::RightVector; // 0x1437cd4e0
	const FTransform& Frame = RootComponent != nullptr ? RootComponent->GetComponentTransform() : FTransform::Identity;
	OwnerPawn->Server_SendTriggerStateDataWithStartLocAndDir(this, bActionState, Frame.TransformPosition(BulletRelativeStartLocation), Direction);
	if (bLocalTriggerState && AmmoCount == 0)
	{
		PlayTriggerFeedback(Grabber);
	}
}

// native thunk 0x14531e4d0
void AA2GatlingBallGun::PutAmmoActorBackInMagazine(AActor* AmmoActor)
{

	// impl 0x1453cb650
	UWorld* World = GetWorld();
	if (World != nullptr && World->GetNetMode() == NM_Client)
	{
		UE_LOG(LogTemp, Error, TEXT("Can't call AA2GatlingBallGun::PutAmmoActorBackInPool without World Authority!")); // :109
		return;
	}
	if (AmmoActor == nullptr || !IsValid(AmmoActor)) // 0x1413935b0
	{
		UE_LOG(LogTemp, Error, TEXT("Calling AA2GatlingBallGun::PutAmmoActorBackInPool with a nullptr! returning...")); // :115
		return;
	}
	if (!ActiveAmmoActors.Contains(AmmoActor))
	{
		return;
	}
	if (ADiscEntity* Disc = Cast<ADiscEntity>(AmmoActor))
	{
		Disc->SetActorEnableCollision(false);
		Disc->SetOwnerServer();
		Disc->SetActorLocationAndRotation(CurrentPoolingLocation, FRotator::ZeroRotator, false, nullptr, ETeleportType::TeleportPhysics);
		Disc->Freeze(true, true);
		Disc->DisableSimulation();
		Disc->StopBallSound();               // 0x14541b9b0
		Disc->EnterAllOneillGravityVolumes();
		Disc->ModuleSlot = nullptr;          // +0x3A0
		Disc->SetIsPooled(true);
	}
	ActiveAmmoActors.Remove(AmmoActor);
	PooledAmmoActors.Add(AmmoActor);
	AmmoCount = PooledAmmoActors.Num();
	MARK_PROPERTY_DIRTY_FROM_NAME(AA2GatlingBallGun, AmmoCount, this);
	OnRep_AmmoCount();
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

	// impl 0x1453cbd00
	if (AmmoCount == MaxAmmoCount || bGunReloading)
	{
		return;
	}
	GetWorld()->GetTimerManager().SetTimer(ServerReloadTimerHandle, FTimerDelegate::CreateUObject(this, &AA2GatlingBallGun::ReloadOneBullet), ReloadSpeedPerBullet, true, -1.f); // 0x143fb9430
	bGunReloading = true;
	MARK_PROPERTY_DIRTY_FROM_NAME(AA2GatlingBallGun, bGunReloading, this);
}

// native thunk 0x14531e6b0
void AA2GatlingBallGun::ReloadWeaponOnRelease(UGrabComponent* GrabComponent)
{

	// impl 0x1453cbf00: jmp ReloadWeapon
	ReloadWeapon();
}

// native thunk 0x14531ec40
void AA2GatlingBallGun::UpdateServerTriggerStateOnServer(bool bNewTriggerState, const FVector& Start, const FVector& AimDirection)
{

	// impl 0x1453d2a00
	if (bNewTriggerState == bServerTriggerState)
	{
		UE_LOG(LogTemp, Error, TEXT("AA2GatlingBallGun::Server_UpdateServerTriggerState was called with an identical state, there was a desync.")); // :387
		return;
	}
	bServerTriggerState = bNewTriggerState;
	if (!bNewTriggerState)
	{
		return;
	}
	if (AActor* Bullet = LoadBulletBeforeShooting(Start))
	{
		if (ADiscEntity* Disc = Cast<ADiscEntity>(Bullet))
		{
			Disc->SetVelocity(AimDirection * ShotSpeed); // 0x145415910
		}
	}
	else if (ActiveAmmoActors.Num() == MaxAmmoCount)
	{
		ReloadWeapon();
		bServerTriggerState = false;
	}
}

