#include "AGatekeeperVolume.h"
#include "UA2Config.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"
#include "UA2OnlineCommunicationsComponent.h"
#include "UA2AuthSubsystem.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/GameInstance.h"
#include "A2Log.h"
#include "A2NetVarUtils.h"

AGatekeeperVolume::AGatekeeperVolume()
{
	// 0x14542d600
	RootSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene")); // +0x2E0
	RootComponent = RootSceneComponent;
	GateCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("GateCollider")); // +0x2A8
	GateCollider->SetupAttachment(RootComponent);
	PermCheckerCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("PermCheckerCollider")); // +0x2C0
	PermCheckerCollider->SetupAttachment(RootComponent);
	PrimaryActorTick.bCanEverTick = false;           // +0x3A &= 0xF9
	PrimaryActorTick.bStartWithTickEnabled = false;
}

void AGatekeeperVolume::BeginPlay()
{
	// slot 114, 0x1454360b0
	Super::BeginPlay(); // 0x1434e8890
	PermCheckerCollider->OnComponentBeginOverlap.AddDynamic(this, &AGatekeeperVolume::PermCheckerOverlapped);
	PermCheckerCollider->OnComponentEndOverlap.AddDynamic(this, &AGatekeeperVolume::PermCheckerEndOverlapped);
	TArray<USceneComponent*> Children;
	GateCollider->GetChildrenComponents(true, Children); // 0x1437c9c50
	GateColliders.Add(GateCollider);
	for (USceneComponent* Child : Children)
	{
		if (UBoxComponent* Box = Cast<UBoxComponent>(Child))
		{
			GateColliders.Add(Box);
		}
	}
	CollectLockedIndicators(); // 0x14543ec90
	// 0x145427d90: config.gateKeeperVolumes object subscription (FNames 0x149d70ad8 / 0x149d712b8), handle kept at +0x2F0
	UNetVarSystem* NetVarSystem = UNetVarsManager::Get(GetWorld())->netVarSystem;
	static const FName NAME_Config(TEXT("config"));
	static const FName NAME_GateKeeperVolumes(TEXT("gateKeeperVolumes"));
	const FNetVarRef Group = FNetVarRef::FindOrAddObject(NetVarSystem->GetRootRef(), NAME_Config, NAME_GateKeeperVolumes);
	GateKeeperSubscription = NetVarSystem->SubscriptionManager->Subscribe(Group, this, FString(TEXT("AGatekeeperVolume::HandleNetVarUpdate")), &AGatekeeperVolume::HandleNetVarUpdate);
}

void AGatekeeperVolume::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// slot 115, 0x14543d9b0
	Super::EndPlay(EndPlayReason); // 0x1434f09d0
	if (EndPlayReason != EEndPlayReason::Quit)
	{
		A2UnsubscribeNetVar(this, GateKeeperSubscription); // 0x14545b3b0 (copy)
	}
}

void AGatekeeperVolume::CollectLockedIndicators()
{
	// 0x14543ec90
	LockedIndicators.Empty(); // +0x2D0
	TArray<UStaticMeshComponent*> Meshes;
	GetComponents<UStaticMeshComponent>(Meshes);
	for (UStaticMeshComponent* Mesh : Meshes)
	{
		if (Mesh->GetName().StartsWith(FString("LockedIndicator"))) // 0x140fde250, IgnoreCase
		{
			LockedIndicators.Add(Mesh);
		}
	}
}

// native thunk 0x145375aa0
void AGatekeeperVolume::HandleNetVarUpdate()
{

	// 0x145441a90: one config.gateKeeperVolumes lock per EGatekeeperType; a set lock switches the required permission
	bLockedByType[0] = *reinterpret_cast<const bool*>(UA2Config::GetConfigValuePtr(this, A2ConfigKeys::circuitLoungeLocked));
	if (bLockedByType[0])
	{
		PermissionName = (EStationDashboardPermission)39;
	}
	bLockedByType[1] = *reinterpret_cast<const bool*>(UA2Config::GetConfigValuePtr(this, A2ConfigKeys::driftplexLocked));
	if (bLockedByType[1])
	{
		PermissionName = (EStationDashboardPermission)40;
	}
	bLockedByType[2] = *reinterpret_cast<const bool*>(UA2Config::GetConfigValuePtr(this, A2ConfigKeys::complexLocked));
	if (bLockedByType[2])
	{
		PermissionName = (EStationDashboardPermission)41;
	}
	bLockedByType[3] = *reinterpret_cast<const bool*>(UA2Config::GetConfigValuePtr(this, A2ConfigKeys::officeLocked));
	if (bLockedByType[3])
	{
		PermissionName = (EStationDashboardPermission)42;
	}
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

