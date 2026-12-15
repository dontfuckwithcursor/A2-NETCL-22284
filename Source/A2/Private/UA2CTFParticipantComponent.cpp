#include "UA2CTFParticipantComponent.h"
#include "AA2CTFBase.h"
#include "ACTFBall.h"

// ctor 0x145465d10
UA2CTFParticipantComponent::UA2CTFParticipantComponent()
{
	SetIsReplicatedByDefault(true);                // 0x1437183b0
	PrimaryComponentTick.bCanEverTick = false;     // +0x42 &= 0xF9
	PrimaryComponentTick.bStartWithTickEnabled = false;
}
#include "AVRPawn.h"
#include "UA2PlayerTeamComponent.h"
#include "UGrabComponent.h"
#include "UGrabbableComponent.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"
#include "AA2CTFManager.h"
#include "UClientProgression.h"
#include "Engine/World.h"

void UA2CTFParticipantComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UA2CTFParticipantComponent, CTFGame);
}

// native thunk 0x145314780
bool UA2CTFParticipantComponent::IsCarryingEnemyFlag() const
{

	// impl 0x14547cbe0: a flag held in either hand (left first) whose base belongs to another team
	if (CTFGame == nullptr) // +0xB0
	{
		return false;
	}
	ACTFBall* Flag = nullptr;
	UGrabComponent* Left = Pawn->LeftGrabber;   // pawn +0x19E8
	UGrabComponent* Right = Pawn->RightGrabber; // +0x19F0
	if (Left->currentGrabbable != nullptr) // +0xC0
	{
		Flag = Cast<ACTFBall>(Left->currentGrabbable->GetOwner()); // 0x1437c5460
	}
	if (Flag == nullptr)
	{
		if (Right->currentGrabbable == nullptr)
		{
			return false;
		}
		Flag = Cast<ACTFBall>(Right->currentGrabbable->GetOwner());
		if (Flag == nullptr)
		{
			return false;
		}
	}
	const int8 PawnTeam = Pawn->TeamComponent->GetPawnTeamIndex(); // +0x1A28, 0x1453c74d0
	if (Flag->Base == nullptr) // +0x670
	{
		return false;
	}
	return Flag->Base->TeamIndex != (int32)PawnTeam; // +0x2CC
}

// native thunk 0x1453147b0
bool UA2CTFParticipantComponent::IsOnATeam() const
{
	return CTFGame != nullptr; // +0xB0 (read inline by the thunk)
}

// native thunk 0x1453153b0
void UA2CTFParticipantComponent::Server_JoinCTFTeam_Implementation(int32 TeamIndex, AA2CTFManager* Game)
{

	// slot 152 0x145483fc0 -> 0x14547ceb0
	if (!Game->CanJoinTeam(TeamIndex, Pawn)) // 0x1454392d0
	{
		return;
	}
	if (CTFGame != nullptr) // +0xB0
	{
		Server_LeaveCTFTeam_Implementation(); // 0x14547d0a0
	}
	CTFGame = Game;
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2CTFParticipantComponent, CTFGame, this); // rep index 2
	if (UClientProgression* Progression = GetWorld()->GetSubsystem<UClientProgression>()) // world +0x838, 0x143f709c0
	{
		if (IsValid(Progression))
		{
			Progression->StopAllActiveQuests(EQuestDelegateEndReason::Canceled);
		}
	}
	UA2PlayerTeamComponent* TeamComponent = Pawn->TeamComponent; // +0x1A28
	FTeamColor Color = AVRPawn::MakeNoPreferenceTeamColor();
	Color.Primary = Game->GetTeamColor(TeamIndex); // 0x145440bd0
	TeamComponent->SetColorAndTeamIndex(Color, (int8)TeamIndex); // 0x1453cd890
	CTFGame->AddPawnToTeam(TeamIndex, Pawn); // 0x14544f600
}

// native thunk 0x14351aa20
// CL 31419 BeginPlay override (bp1.c)
void UA2CTFParticipantComponent::BeginPlay()
{
	Super::BeginPlay();
	Pawn = Cast<AVRPawn>(GetOwner()); // +0xA8
}

// CL 31419 EndPlay override (bp1.c): a destroyed participant leaves its team on the server.
void UA2CTFParticipantComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (EndPlayReason == EEndPlayReason::Destroyed && CTFGame != nullptr)
	{
		UWorld* World = GetWorld();
		if (!(World && World->GetNetMode() == NM_Client))
		{
			Server_LeaveCTFTeam_Implementation(); // 0x14547d0a0
		}
	}
	Super::EndPlay(EndPlayReason);
}

void UA2CTFParticipantComponent::Server_LeaveCTFTeam_Implementation()
{

	// slot 151 0x145483fd0 -> 0x14547d0a0
	if (CTFGame == nullptr)
	{
		return;
	}
	AVRPawn* OwnerPawn = Pawn;
	CTFGame->RemovePawnFromTeam(OwnerPawn->TeamComponent->GetPawnTeamIndex(), OwnerPawn); // 0x1453c74d0, 0x14544f7c0
	Pawn->TeamComponent->ClearTeam(); // 0x1453beff0
	CTFGame = nullptr;
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2CTFParticipantComponent, CTFGame, this); // rep index 2
}

// native thunk 0x145315480
void UA2CTFParticipantComponent::Server_PlantFlag_Implementation(ACTFBall* Flag, const FVector& Location, const FVector& Normal)
{

	// slot 150 0x145484000
	if (Flag != nullptr)
	{
		Flag->TryPlantFlag(Pawn, Location, Normal); // 0x14544faa0
	}
}

// native thunk 0x1453155d0
void UA2CTFParticipantComponent::Server_PlantFlagInSocket_Implementation(ACTFBall* Flag, const AA2CTFBaseSocket* Socket)
{

	// slot 149 0x145483fe0
	if (Flag != nullptr)
	{
		Flag->TryPlantFlagInSocket(Pawn, Socket); // tail jump 0x14544fc00
	}
}

