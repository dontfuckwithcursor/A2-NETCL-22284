// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145464530): owned function CHANGED since CL 22284 (0x1453d46c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453dca70); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Complete: ctor (0x145464530, default ctor via ictor 0x14532c100), BeginPlay (slot 114, 0x1453dca70[22284]),
// NOTE:   OnOverlapBegin (0x14547e1e0), OnOverlapEnd (0x14547e7d0). Real vtable 0x14849ee58[22284] (only slots 0/114 differ from AActor).
// NOTE: Findings: Bounds ShapeColor = FColor(169,7,228) (0x14735cc14[22284]), LineThickness 10 via SetLineThickness (0x1437dd610);
// NOTE:   Volume = box extents product * 0.125 from GetComponentsBoundingBox (AActor slot +0x628).
#include "AA2PresenceZone.h"
#include "AAxPlayerState.h"
#include "AVRPlayerController.h"
#include "UA2FriendsSubsystem.h"
#include "Engine/GameInstance.h"
#include "GameFramework/Pawn.h"
#include "Components/PrimitiveComponent.h"
#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"

// shipping 0x145464530
AA2PresenceZone::AA2PresenceZone()
{
	ZoneName = TEXT("Space");
	PrimaryActorTick.bCanEverTick = false;
	Volume = 0.f;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("DefaultSceneRoot"));
	SetRootComponent(Root);
	RootComponent->SetMobility(EComponentMobility::Static);

	Bounds = CreateDefaultSubobject<UBoxComponent>(TEXT("Module Bounds"));
	Bounds->SetMobility(EComponentMobility::Static);
	Bounds->SetupAttachment(Root);
	Bounds->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Bounds->ShapeColor = FColor(169, 7, 228, 255);
	Bounds->SetLineThickness(10.0f);
	Bounds->SetCollisionProfileName(TEXT("OverlapOnlyPawn"), true);
	Bounds->SetHiddenInGame(true);
}

// slot 114, shipping 0x1453dca70[22284]
void AA2PresenceZone::BeginPlay()
{
	Super::BeginPlay();

	Bounds->OnComponentBeginOverlap.AddUniqueDynamic(this, &AA2PresenceZone::OnOverlapBegin);
	Bounds->OnComponentEndOverlap.AddUniqueDynamic(this, &AA2PresenceZone::OnOverlapEnd);

	const FBox Box = GetComponentsBoundingBox(false, false);
	Volume = static_cast<float>((Box.Max.Y - Box.Min.Y) * (Box.Max.X - Box.Min.X) * ((Box.Max.Z - Box.Min.Z) * 0.125));
}

// native thunk 0x14532ef90
// impl 0x14547e1e0
void AA2PresenceZone::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || !OtherComp)
	{
		return;
	}
	APawn* Pawn = Cast<APawn>(OtherActor);
	if (!Pawn || !Pawn->IsLocallyControlled() || OtherComp != Pawn->GetRootComponent()) // CL 31419: local pawn only (vtable +0x7D8)
	{
		return;
	}
	AVRPlayerController* PC = Cast<AVRPlayerController>(Pawn->GetController()); // pawn +0x2D8
	if (!PC || !PC->PlayerState || !PC->PlayerState->IsA<AAxPlayerState>()) // controller +0x2A8
	{
		return;
	}
	AAxPlayerState* PlayerState = static_cast<AAxPlayerState*>(PC->PlayerState.Get());
	PlayerState->Server_SetPresenceString(ZoneName); // 0x14532d7a0, +0x2B0
	PlayerState->Server_SetDistrict(District);       // 0x14532d660, +0x2E0
	if (UA2FriendsSubsystem* Friends = GetGameInstance()->GetSubsystem<UA2FriendsSubsystem>()) // 0x1434f8f10 + 0x100
	{
		if (DestinationID.Len() > 0) // +0x2C0
		{
			Friends->SetPresenceDestination(DestinationID); // vtable +0x2D0
		}
		if (DeeplinkMessage.Len() > 0) // +0x2D0
		{
			Friends->SetPresenceDeeplinkMessage(DeeplinkMessage); // vtable +0x2D8
		}
	}
}

// native thunk 0x14532f1f0
// impl 0x14547e7d0
void AA2PresenceZone::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!OtherActor || !OtherComp)
	{
		return;
	}
	APawn* Pawn = Cast<APawn>(OtherActor);
	if (!Pawn || !Pawn->IsLocallyControlled()) // CL 31419: local pawn only (vtable +0x7D8)
	{
		return;
	}
	AVRPlayerController* PC = Cast<AVRPlayerController>(Pawn->GetController());
	if (OtherComp != Pawn->GetRootComponent() || !PC || !PC->PlayerState || !PC->PlayerState->IsA<AAxPlayerState>())
	{
		return;
	}
	AAxPlayerState* PlayerState = static_cast<AAxPlayerState*>(PC->PlayerState.Get());

	TArray<AActor*> OverlappingZones;
	OtherActor->GetOverlappingActors(OverlappingZones, AA2PresenceZone::StaticClass());
	if (OverlappingZones.Num() == 0)
	{
		PlayerState->Server_SetPresenceString(FString("Space"));
		PlayerState->Server_SetDistrict(0);
		return;
	}
	if (OverlappingZones.Num() == 1)
	{
		AA2PresenceZone* OnlyZone = Cast<AA2PresenceZone>(OverlappingZones[0]);
		if (OnlyZone == this)
		{
			PlayerState->Server_SetPresenceString(FString("Space"));
			PlayerState->Server_SetDistrict(0);
		}
		else
		{
			PlayerState->Server_SetPresenceString(OnlyZone->ZoneName);
			PlayerState->Server_SetDistrict(OnlyZone->District);
		}
		return;
	}

	// Pick the smallest other zone the player is still inside.
	AA2PresenceZone* BestZone = Cast<AA2PresenceZone>(OverlappingZones[0]);
	for (AActor* Actor : OverlappingZones)
	{
		AA2PresenceZone* Zone = Cast<AA2PresenceZone>(Actor);
		if (BestZone->Volume > Zone->Volume && Zone != this) // +0x2E4
		{
			BestZone = Zone;
		}
	}
	if (IsValid(BestZone))
	{
		PlayerState->Server_SetPresenceString(BestZone->ZoneName);
		PlayerState->Server_SetDistrict(BestZone->District);
	}
}
