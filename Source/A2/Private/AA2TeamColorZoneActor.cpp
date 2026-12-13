// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x14534e250): owned function CHANGED since CL 22284 (0x145304d30); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14534e2e0): owned function CHANGED since CL 22284 (0x145304f90); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14534e370): owned function CHANGED since CL 22284 (0x1453051f0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14534e400): owned function CHANGED since CL 22284 (0x145305450); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14542c180): owned function CHANGED since CL 22284 (0x1453d5240); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454350c0): owned function CHANGED since CL 22284 (0x1453dcfd0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453dd38a); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14544aa40): cited-game function CHANGED since CL 22284 (0x1453f1e90); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145451d70): cited-game function CHANGED since CL 22284 (0x1453f5680); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453f8a10); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453f8af0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453f8bd0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453f8cb0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: done: ctor (0x14542c180), BeginPlay (slot 114, 0x1454350c0), all 6 native UFUNCTIONs (SetPlayerColor impl 0x145451d70,
// NOTE: PawnLeftTeamBounds 0x14544aa40, Team1..4ButtonHitOnClient 0x1453f8a10[22284]/af0/bd0/cb0 -> team index 0..3).
// NOTE: Button colors: Team1 Red, Team2 Blue, Team3 Green, Team4 Yellow (FColor constants). The team color passed is
// NOTE: {Primary = Secondary = TeamNColor, TeamLogoIndex 0, TeamName "NoPreference", TeamRowId None}.
// NOTE: 0x143796410 = UPrimitiveComponent::SetCullDistance. The rest of BeginPlay after the five overlap binds (0x1453dd38a[22284]) is
// NOTE: the end of the function; the code after it belongs to the next function.
#include "AA2TeamColorZoneActor.h"
#include "AVRPawn.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"

namespace
{
	FTeamColor MakeZoneTeamColor(const FColor& Color)
	{
		FTeamColor TeamColor;
		TeamColor.Primary = Color;
		TeamColor.Secondary = Color;
		TeamColor.TeamLogoIndex = 0;
		TeamColor.TeamName = FName("NoPreference");
		TeamColor.TeamRowId = NAME_None;
		return TeamColor;
	}
}
// ctor 0x14542c180
AA2TeamColorZoneActor::AA2TeamColorZoneActor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	LastTimeUsed = 0.f;
	CooldownBetweenUses = 0.f;
	bPawnHadColorsSet = false;

	RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene"));
	SetRootComponent(RootScene);
	RootScene->SetMobility(EComponentMobility::Static);

	RootMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RootMesh"));
	RootMesh->SetupAttachment(RootScene);
	RootMesh->SetCollisionProfileName(FName("BlockAll"), false);
	RootMesh->SetCullDistance(2500.f);
	RootMesh->SetMobility(EComponentMobility::Static);

	TObjectPtr<UStaticMeshComponent>* Buttons[] = { &Team1Button, &Team2Button, &Team3Button, &Team4Button };
	const TCHAR* ButtonNames[] = { TEXT("Team1Button"), TEXT("Team2Button"), TEXT("Team3Button"), TEXT("Team4Button") };
	for (int32 Index = 0; Index < 4; ++Index)
	{
		UStaticMeshComponent* Button = CreateDefaultSubobject<UStaticMeshComponent>(ButtonNames[Index]);
		*Buttons[Index] = Button;
		Button->SetupAttachment(RootScene);
		Button->SetCollisionProfileName(FName("OverlapOnlyPawn"), false);
		Button->SetGenerateOverlapEvents(true);
		Button->SetCullDistance(500.f);
		Button->SetMobility(EComponentMobility::Static);
	}

	TeamBounds = CreateDefaultSubobject<UBoxComponent>(TEXT("TeamBounds"));
	TeamBounds->SetupAttachment(RootScene);
	TeamBounds->SetCollisionProfileName(FName("OverlapOnlyPawn"), false);
	TeamBounds->SetGenerateOverlapEvents(true);
	TeamBounds->SetMobility(EComponentMobility::Static);

	Team1Color = FColor::Red;
	Team2Color = FColor::Blue;
	Team3Color = FColor::Green;
	Team4Color = FColor::Yellow;
}
// slot 114, 0x1454350c0
void AA2TeamColorZoneActor::BeginPlay()
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
	Super::BeginPlay();
}
// native thunk 0x14534cae0
void AA2TeamColorZoneActor::BeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14534d8b0, impl 0x14544aa40
void AA2TeamColorZoneActor::PawnLeftTeamBounds(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}

// native thunk 0x14534de00, impl 0x145451d70
void AA2TeamColorZoneActor::SetPlayerColor(const AVRPawn* Pawn, const FTeamColor& TeamColor, const int8 TeamIndex)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}

// native thunk 0x14534e250, impl 0x1453f8a10[22284]
void AA2TeamColorZoneActor::Team1ButtonHitOnClient(const AVRPawn* LocalPawn)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}

// native thunk 0x14534e2e0, impl 0x1453f8af0[22284]
void AA2TeamColorZoneActor::Team2ButtonHitOnClient(const AVRPawn* LocalPawn)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}

// native thunk 0x14534e370, impl 0x1453f8bd0[22284]
void AA2TeamColorZoneActor::Team3ButtonHitOnClient(const AVRPawn* LocalPawn)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}

// native thunk 0x14534e400, impl 0x1453f8cb0[22284]
void AA2TeamColorZoneActor::Team4ButtonHitOnClient(const AVRPawn* LocalPawn)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}



#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// slot 114, 0x1454350c0
void AA2TeamColorZoneActor::BeginPlay()
{
	Super::BeginPlay();
	GetWorld();
	CooldownBetweenUses = 1.f;
	Team1Button->OnComponentBeginOverlap.AddDynamic(this, &AA2TeamColorZoneActor::Team1ButtonHitOnClient);
	Team2Button->OnComponentBeginOverlap.AddDynamic(this, &AA2TeamColorZoneActor::Team2ButtonHitOnClient);
	Team3Button->OnComponentBeginOverlap.AddDynamic(this, &AA2TeamColorZoneActor::Team3ButtonHitOnClient);
	Team4Button->OnComponentBeginOverlap.AddDynamic(this, &AA2TeamColorZoneActor::Team4ButtonHitOnClient);
	TeamBounds->OnComponentEndOverlap.AddDynamic(this, &AA2TeamColorZoneActor::PawnLeftTeamBounds);
}
// native thunk 0x14534d8b0, impl 0x14544aa40
void AA2TeamColorZoneActor::PawnLeftTeamBounds(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!bPawnHadColorsSet)
	{
		return;
	}
	AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld());
	if (LocalPawn != nullptr && LocalPawn == OtherActor)
	{
		LocalPawn->ClearTeam();
		bPawnHadColorsSet = false;
		EmitLockSoundAtLocation(LocalPawn->GetActorLocation());
	}
}
// native thunk 0x14534de00, impl 0x145451d70
void AA2TeamColorZoneActor::SetPlayerColor(const AVRPawn* Pawn, const FTeamColor& TeamColor, const int8 TeamIndex)
{
	const double Now = GetWorld()->TimeSeconds;
	if ((float)(Now - LastTimeUsed) > CooldownBetweenUses)
	{
		LastTimeUsed = Now;
		bPawnHadColorsSet = true;
		Pawn->SetColorAndTeamIndex(TeamColor, TeamIndex);
		EmitLockSoundAtLocation(GetActorLocation());
	}
}
// native thunk 0x14534e250, impl 0x1453f8a10[22284]
void AA2TeamColorZoneActor::Team1ButtonHitOnClient(const AVRPawn* LocalPawn)
{
	AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld());
	if (LocalPawn != nullptr && LocalPawn == OtherActor)
	{
		SetPlayerColor(LocalPawn, MakeZoneTeamColor(Team1Color), 0);
	}
}
// native thunk 0x14534e2e0, impl 0x1453f8af0[22284]
void AA2TeamColorZoneActor::Team2ButtonHitOnClient(const AVRPawn* LocalPawn)
{
	AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld());
	if (LocalPawn != nullptr && LocalPawn == OtherActor)
	{
		SetPlayerColor(LocalPawn, MakeZoneTeamColor(Team2Color), 1);
	}
}
// native thunk 0x14534e370, impl 0x1453f8bd0[22284]
void AA2TeamColorZoneActor::Team3ButtonHitOnClient(const AVRPawn* LocalPawn)
{
	AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld());
	if (LocalPawn != nullptr && LocalPawn == OtherActor)
	{
		SetPlayerColor(LocalPawn, MakeZoneTeamColor(Team3Color), 2);
	}
}
// native thunk 0x14534e400, impl 0x1453f8cb0[22284]
void AA2TeamColorZoneActor::Team4ButtonHitOnClient(const AVRPawn* LocalPawn)
{
	AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld());
	if (LocalPawn != nullptr && LocalPawn == OtherActor)
	{
		SetPlayerColor(LocalPawn, MakeZoneTeamColor(Team4Color), 3);
	}
}
#endif // CL 22284 reference (stubbed)
