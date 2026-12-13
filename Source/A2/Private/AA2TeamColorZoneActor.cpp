// @reconstructed (CL 31419)
// NOTE: done: ctor (0x14542c180), BeginPlay (slot 114, 0x1454350c0), all 6 native UFUNCTIONs (SetPlayerColor impl 0x145451d70,
// NOTE: PawnLeftTeamBounds 0x14544aa40, Team1..4ButtonHitOnClient 0x145455580/630/6e0/790 -> team index 0..3).
// NOTE: CL 31419: the buttons bind BeginOverlap (impl 0x145433b10 -> HandleTeamButtonOverlap 0x145442bf0); the colour and the clear go
// NOTE: through the pawn's UA2PlayerTeamComponent (+0x1A28) and are followed by Server_SetPawnTeamIndex (index, or -1 on leaving).
// NOTE: Button colors (ctor 0x14542c180): Team1 Purple (CL 31419), Team2 Blue, Team3 Green, Team4 Yellow (FColor constants). The team color passed is
// NOTE: {Primary = Secondary = TeamNColor, TeamLogoIndex 0, TeamName "NoPreference", TeamRowId None}.
// NOTE: 0x143796410 = UPrimitiveComponent::SetCullDistance.
#include "AA2TeamColorZoneActor.h"
#include "AVRPawn.h"
#include "UA2PlayerTeamComponent.h"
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

	Team1Color = FColor::Purple; // CL 31419: 0x147408d14 = (169,7,228) (was FColor::Red)
	Team2Color = FColor::Blue;
	Team3Color = FColor::Green;
	Team4Color = FColor::Yellow;
}
// slot 114, 0x1454350c0
void AA2TeamColorZoneActor::BeginPlay()
{
	Super::BeginPlay(); // 0x1434e8890
	GetWorld();
	CooldownBetweenUses = 1.f; // +0x2DC
	// CL 31419: the four buttons share BeginOverlap (0x1453e7240); TeamBounds end overlap as before (0x1453e72e0)
	TeamBounds->OnComponentEndOverlap.AddDynamic(this, &AA2TeamColorZoneActor::PawnLeftTeamBounds);
	Team1Button->OnComponentBeginOverlap.AddDynamic(this, &AA2TeamColorZoneActor::BeginOverlap);
	Team2Button->OnComponentBeginOverlap.AddDynamic(this, &AA2TeamColorZoneActor::BeginOverlap);
	Team3Button->OnComponentBeginOverlap.AddDynamic(this, &AA2TeamColorZoneActor::BeginOverlap);
	Team4Button->OnComponentBeginOverlap.AddDynamic(this, &AA2TeamColorZoneActor::BeginOverlap);
}
// native thunk 0x14534cae0, impl 0x145433b10
void AA2TeamColorZoneActor::BeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld()); // 0x1455b2040
	if (LocalPawn != nullptr && LocalPawn == OtherActor)
	{
		HandleTeamButtonOverlap(LocalPawn, OverlappedComponent); // 0x145442bf0
	}
}

// 0x145442bf0
void AA2TeamColorZoneActor::HandleTeamButtonOverlap(AVRPawn* LocalPawn, UPrimitiveComponent* OverlappedComponent)
{
	if (Team1Button == OverlappedComponent)
	{
		SetPlayerColor(LocalPawn, MakeZoneTeamColor(Team1Color), 0);
	}
	else if (Team2Button == OverlappedComponent)
	{
		SetPlayerColor(LocalPawn, MakeZoneTeamColor(Team2Color), 1);
	}
	else if (Team3Button == OverlappedComponent)
	{
		SetPlayerColor(LocalPawn, MakeZoneTeamColor(Team3Color), 2);
	}
	else if (Team4Button == OverlappedComponent)
	{
		SetPlayerColor(LocalPawn, MakeZoneTeamColor(Team4Color), 3);
	}
}

// native thunk 0x14534d8b0, impl 0x14544aa40
void AA2TeamColorZoneActor::PawnLeftTeamBounds(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!bPawnHadColorsSet)
	{
		return;
	}
	AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld()); // 0x1455b2040
	if (LocalPawn != nullptr && LocalPawn == OtherActor && LocalPawn->GetRootComponent() == OtherComp) // CL 31419: root component check
	{
		LocalPawn->TeamComponent->ClearTeam(); // +0x1A28, 0x1453beff0
		bPawnHadColorsSet = false;
		EmitLockSoundAtLocation(LocalPawn->GetActorLocation()); // 0x14534be00
		LocalPawn->TeamComponent->Server_SetPawnTeamIndex(-1); // CL 31419: RPC caller 0x14532d6a0
	}
}

// native thunk 0x14534de00, impl 0x145451d70
void AA2TeamColorZoneActor::SetPlayerColor(const AVRPawn* Pawn, const FTeamColor& TeamColor, const int8 TeamIndex)
{
	const double Now = GetWorld()->TimeSeconds;
	if ((float)(Now - LastTimeUsed) > CooldownBetweenUses) // +0x2D8, +0x2DC
	{
		LastTimeUsed = Now;
		bPawnHadColorsSet = true; // +0x2E0
		Pawn->TeamComponent->SetColorAndTeamIndex(TeamColor, TeamIndex); // CL 31419: team component +0x1A28, 0x1453cd890
		EmitLockSoundAtLocation(GetActorLocation()); // 0x14534be00
		Pawn->TeamComponent->Server_SetPawnTeamIndex(TeamIndex); // CL 31419: RPC caller 0x14532d6a0
	}
}

// native thunk 0x14534e250, impl 0x145455580
void AA2TeamColorZoneActor::Team1ButtonHitOnClient(const AVRPawn* LocalPawn)
{
	// CL 31419: takes the local pawn directly (the overlap checks moved to BeginOverlap)
	SetPlayerColor(LocalPawn, MakeZoneTeamColor(Team1Color), 0); // 0x145451d70
}

// native thunk 0x14534e2e0, impl 0x145455630
void AA2TeamColorZoneActor::Team2ButtonHitOnClient(const AVRPawn* LocalPawn)
{
	// CL 31419: takes the local pawn directly (the overlap checks moved to BeginOverlap)
	SetPlayerColor(LocalPawn, MakeZoneTeamColor(Team2Color), 1); // 0x145451d70
}

// native thunk 0x14534e370, impl 0x1454556e0
void AA2TeamColorZoneActor::Team3ButtonHitOnClient(const AVRPawn* LocalPawn)
{
	// CL 31419: takes the local pawn directly (the overlap checks moved to BeginOverlap)
	SetPlayerColor(LocalPawn, MakeZoneTeamColor(Team3Color), 2); // 0x145451d70
}

// native thunk 0x14534e400, impl 0x145455790
void AA2TeamColorZoneActor::Team4ButtonHitOnClient(const AVRPawn* LocalPawn)
{
	// CL 31419: takes the local pawn directly (the overlap checks moved to BeginOverlap)
	SetPlayerColor(LocalPawn, MakeZoneTeamColor(Team4Color), 3); // 0x145451d70
}
