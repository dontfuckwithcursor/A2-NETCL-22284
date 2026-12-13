// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14530e3d0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14557ebf0): cited-game function CHANGED since CL 22284 (0x1454c1b20); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14557ed30): cited-game function CHANGED since CL 22284 (0x1454c1cd0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c9680); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14558e930): cited-game function CHANGED since CL 22284 (0x1454ca270); re-reconstruct from the 31419 binary
// NOTE: done: GetLifetimeReplicatedProps, GrabBlock, OnBallThrown (impl 0x1455729e0), OnGoal, OnRep_DifficultyLevel
// NOTE: (-> UpdateDifficulty 0x145581070), ReleaseBlock.
// NOTE: ServerGrabBlock (slot 228 0x14557ebf0), ServerOnGoal (slot 227 0x14557ed30), ctor, BeginPlay 0x145563ff0, Tick 0x145590850,
// NOTE:   PlaceGoalAndGoalie 0x1454c9680[22284], RespawnBall 0x14558e930.
#include "ATrainingModeMiniGame.h"
#include "UGrabbableComponent.h"
#include "ADiscEntity.h"
#include "AAxTextRenderActor.h"
#include "UAxTextRenderComponent.h"
#include "UBallSpawnerComponent.h"
#include "UGrabComponent.h"
#include "Net/UnrealNetwork.h"

// vtable slot 62, shipping 0x1453a54d0
void ATrainingModeMiniGame::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ATrainingModeMiniGame, difficultyLevel);
}

// native thunk 0x1453aa0d0, impl 0x145570b90
void ATrainingModeMiniGame::GrabBlock(ETrainingBlock blockGrabbed)
{
	ServerGrabBlock(blockGrabbed);
}

// native thunk 0x1453aae00, impl 0x1455729e0
void ATrainingModeMiniGame::OnBallThrown(UGrabComponent* grabComponent, const FVector& throwVelocity, const FVector& throwAngularVelocity)
{
	if (!ballSpawnerComponent)
	{
		return;
	}
	AActor* Ball = ballSpawnerComponent->SpawnedBalls[0];
	if (Ball && goalie)
	{
		const FVector BallLocation = Ball->GetActorLocation();
		const FVector GoalieLocation = goalie->GetActorLocation();
		const float Distance = FMath::Abs(BallLocation.X - GoalieLocation.X);
		timeToGoal = Distance / FMath::Abs((float)throwVelocity.X);
		projectedBallLocation = BallLocation + throwVelocity * timeToGoal;
		bBallInFlight = true;
	}
}

// native thunk 0x1453ab040, impl 0x145573160
void ATrainingModeMiniGame::OnGoal()
{
	ServerOnGoal();
}

// native thunk 0x1453ab750, impl 0x145577d00
void ATrainingModeMiniGame::OnRep_DifficultyLevel()
{
	UpdateDifficulty();
}

// native thunk 0x1453ac610
void ATrainingModeMiniGame::ReleaseBlock()
{
	bBlockHeld = false;
}

// native thunk 0x1453acd60, impl vtable slot 228 0x14557ebf0: the spawner's ball goes, the next round is placed, and the held block
// sets the launch arc (degrees) and the aim point
void ATrainingModeMiniGame::ServerGrabBlock_Implementation(ETrainingBlock blockGrabbed)
{
	if (ballSpawnerComponent != nullptr)
	{
		ballSpawnerComponent->KillBall(0); // slot 215
	}
	ballRespawnTimer = 0.f; // +0x2B4
	PlaceGoalAndGoalie();   // 0x1454c9680[22284]
	bBlockHeld = true;      // +0x381
	AActor* Block = nullptr;
	switch (blockGrabbed)
	{
	case TOP_LEFT:  Block = topLeftBlock;  BlockMinAngle = 180.f; BlockMaxAngle = 270.f; break; // +0x2E8
	case TOP_RIGHT: Block = topRightBlock; BlockMinAngle = 90.f;  BlockMaxAngle = 180.f; break; // +0x2F0
	case MIDDLE:    Block = middleBlock;   BlockMinAngle = 0.f;   BlockMaxAngle = 360.f; break; // +0x2E0
	case BOT_LEFT:  Block = botLeftBlock;  BlockMinAngle = 270.f; BlockMaxAngle = 360.f; break; // +0x2F8
	case BOT_RIGHT: Block = botRightBlock; BlockMinAngle = 0.f;   BlockMaxAngle = 90.f;  break; // +0x300
	default: return;
	}
	HeldBlockLocation = Block != nullptr ? Block->GetActorLocation() : FVector::ZeroVector; // +0x390
}

// native thunk 0x1434525e0, impl vtable slot 227 0x14557ed30: the scored ball freezes; scaling (non-challenge) mode moves up one level (1..10)
void ATrainingModeMiniGame::ServerOnGoal_Implementation()
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}

// slot 114, 0x145563ff0
void ATrainingModeMiniGame::BeginPlay()
{
	Super::BeginPlay(); // 0x1434e8890
	const FVector Location = GetActorLocation();
	SpawnerBase = Location; // +0x350
	GoalBase = Location;    // +0x368
	UpdateDifficulty();     // 0x145581070
	NetModeAtBeginPlay = (int32)GetNetMode(); // +0x3A8, 0x1434fdb90
}

// slot 158, 0x145590850
void ATrainingModeMiniGame::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds); // 0x143511db0
	if (ballSpawnerComponent == nullptr)
	{
		return;
	}
	AActor* Ball = ballSpawnerComponent->SpawnedBalls.Num() > 0 ? ballSpawnerComponent->SpawnedBalls[0].Get() : nullptr;
	if (Ball == nullptr || !IsValid(Ball))
	{
		// no ball: after ballRespawnDuration with a block held, a new ball is launched
		bBallInFlight = false;
		if (bBlockHeld)
		{
			ballRespawnTimer += DeltaSeconds;           // +0x2B4
			if (ballRespawnTimer >= ballRespawnDuration) // +0x2B0
			{
				RespawnBall(); // 0x14558e930
			}
		}
	}
	else if (bBallInFlight && bGoalieActive)
	{
		// the goalie jumps at the projected ball position once the ball is close enough to the goal
		timeToGoal -= DeltaSeconds; // +0x328
		if (timeToGoal <= maximumGoalieJumpTime && goalie != nullptr) // +0x2B8, +0x2D0
		{
			const FVector GoalieLocation = goalie->GetActorLocation();
			if (FVector::Dist(projectedBallLocation, GoalieLocation) > goalieJumpAcceptance) // +0x310, +0x2C0
			{
				const FVector Direction = (projectedBallLocation - GoalieLocation).GetSafeNormal();
				goalie->SetActorLocation(GoalieLocation + Direction * goalieSpeed * DeltaSeconds, false, nullptr, ETeleportType::None); // +0x2BC
			}
		}
	}
	// the ball spawner circles SpawnerBase in the Y/Z plane
	const float Radians = SpawnerOrbitAngle * (UE_PI / 180.f);
	const FVector SpawnerLocation(SpawnerBase.X, FMath::Sin(Radians) * SpawnerOrbitRadius + SpawnerBase.Y, FMath::Cos(Radians) * SpawnerOrbitRadius + SpawnerBase.Z);
	ballSpawnerComponent->SetWorldLocation(SpawnerLocation, false, nullptr, ETeleportType::None); // 0x1437e1670
	SpawnerOrbitAngle = FMath::Fmod(DeltaSeconds * SpawnerOrbitSpeed + SpawnerOrbitAngle, 360.f); // 0x14303af50
}

// 0x1454c9680[22284]: places the goalie and the goal for the current level around GoalBase (+0x368). Levels 2..4 sink the goalie (Z - 670) and
// put the goal on a ring of 2 * CurrentLaunchRadius; levels 5..10 activate the goalie at the base and put the goal at random radii in
// [goalMinRad, goalMaxRad]; other levels sink the goalie and put the goal straight in front (X - 200). Challenge scaling then levels up.
void ATrainingModeMiniGame::PlaceGoalAndGoalie()
{
	// rand order as shipping: ring angle (2pi / 32767 per step), then the Y and Z radii in [goalMinRad, goalMaxRad]
	const float Angle = (float)(FMath::Rand() & 0x7FFF) * 0.00019175345f;
	const float RadiusY = (float)(FMath::Rand() & 0x7FFF) * (1.f / 32767.f) * (goalMaxRad - goalMinRad) + goalMinRad; // +0x2C4 / +0x2C8
	const float RadiusZ = (float)(FMath::Rand() & 0x7FFF) * (1.f / 32767.f) * (goalMaxRad - goalMinRad) + goalMinRad;
	const float Sin = FMath::Sin(Angle);
	const float Cos = FMath::Cos(Angle);
	const FVector SunkGoalie(GoalBase.X, GoalBase.Y, GoalBase.Z - 670.0); // 0x148575200[22284] = 670
	FVector GoalLocation(GoalBase.X - 200.0, GoalBase.Y, GoalBase.Z);
	switch (difficultyLevel) // +0x2A4
	{
	case 2: case 3: case 4:
		if (goalie != nullptr) { goalie->SetActorLocation(SunkGoalie, false, nullptr, ETeleportType::None); } // +0x2D0
		bGoalieActive = false;
		GoalLocation.Y = (Sin * CurrentLaunchRadius) + (Sin * CurrentLaunchRadius) + GoalBase.Y; // +0x348
		GoalLocation.Z = (Cos * CurrentLaunchRadius) + (Cos * CurrentLaunchRadius) + GoalBase.Z;
		break;
	case 5: case 6: case 7: case 8: case 9: case 10:
		if (goalie != nullptr) { goalie->SetActorLocation(GoalBase, false, nullptr, ETeleportType::None); }
		bGoalieActive = true;
		GoalLocation.Y = Sin * RadiusY + GoalBase.Y;
		GoalLocation.Z = Cos * RadiusZ + GoalBase.Z;
		break;
	default:
		if (goalie != nullptr) { goalie->SetActorLocation(SunkGoalie, false, nullptr, ETeleportType::None); }
		bGoalieActive = false;
		break;
	}
	if (goal != nullptr) // +0x2D8
	{
		goal->SetActorLocation(GoalLocation, false, nullptr, ETeleportType::None); // 0x14350cb10
	}
	if (bChallengeMode && bScalingDifficulty) // +0x2A1 / +0x2A0
	{
		difficultyLevel = FMath::Max((difficultyLevel + 1) % 11, 1);
		UpdateDifficulty();
	}
}

// 0x14558e930: a new ball is spawned and launched from the spawner at the held block's arc, reaching it after ballLaunchTimeToPlayer;
// OnBallThrown is bound to its grabbable and OnBallLaunched is broadcast with the spawn location
void ATrainingModeMiniGame::RespawnBall()
{
	if (ballSpawnerComponent == nullptr)
	{
		return;
	}
	ballSpawnerComponent->KillBall(0);                       // slot 215
	ballSpawnerComponent->SpawnBall(false, FVector::ZeroVector); // slot 210
	if (ballSpawnerComponent->SpawnedBalls.Num() == 0 || ballSpawnerComponent->SpawnedBalls[0] == nullptr)
	{
		return;
	}
	AActor* Ball = ballSpawnerComponent->SpawnedBalls[0];
	float Angle = 0.f;
	float Radius = scalingBallLaunchRadius; // +0x2AC at level 1
	if (difficultyLevel != 1)
	{
		// (min + rand01 * (max - min)) degrees -> radians (0x14733d7e8[22284], 0x148557598[22284] = 1/32767 * pi/180)
		Angle = (float)(FMath::Rand() & 0x7FFF) * (UE_PI / 180.f / 32767.f) * (BlockMaxAngle - BlockMinAngle) + BlockMinAngle * (UE_PI / 180.f);
		Radius = CurrentLaunchRadius; // +0x348
	}
	const FVector Target(HeldBlockLocation.X, FMath::Sin(Angle) * Radius + HeldBlockLocation.Y, FMath::Cos(Angle) * Radius + HeldBlockLocation.Z);
	const FVector BallLocation = Ball->GetActorLocation();
	if (ADiscEntity* Disc = ballSpawnerComponent->GetSpawnedBall())
	{
		Disc->SetVelocity((Target - BallLocation) * (1.0 / ballLaunchTimeToPlayer)); // 0x145415910, +0x2A8
	}
	if (UGrabbableComponent* Grabbable = Ball->FindComponentByClass<UGrabbableComponent>()) // vtable +0x6F0
	{
		Grabbable->OnThrown.AddUniqueDynamic(this, &ATrainingModeMiniGame::OnBallThrown); // +0x2D0
	}
	OnBallLaunched.Broadcast(Ball->GetActorLocation()); // +0x330, 0x14530e3d0[22284]
}

// 0x145581070
void ATrainingModeMiniGame::UpdateDifficulty()
{
	CurrentLaunchRadius = (float)(difficultyLevel - 1) * scalingBallLaunchRadius;
	if (levelRenderActor)
	{
		FString LevelText(TEXT("Level: "));
		LevelText.AppendInt(difficultyLevel);
		if (UAxTextRenderComponent* TextRender = levelRenderActor->TextRender)
		{
			TextRender->SetText(FText::FromString(LevelText));
		}
	}
}

// 0x14555dab0 (+0x340 = 300, +0x344 = 60, +0x388 = 360: the SpawnerOrbitRadius / SpawnerOrbitSpeed / BlockMaxAngle member defaults)
ATrainingModeMiniGame::ATrainingModeMiniGame()
{
	PrimaryActorTick.bCanEverTick = true; // +0x3A |= 2
	bScalingDifficulty = true;            // word +0x2A0 = 1
	bChallengeMode = false;
	difficultyLevel = 1;                  // +0x2A4
	ballLaunchTimeToPlayer = 2.f;         // +0x2A8
	scalingBallLaunchRadius = 65.f;       // +0x2AC
	ballRespawnDuration = 2.f;            // +0x2B0
	ballRespawnTimer = 0.f;               // +0x2B4
	maximumGoalieJumpTime = 2.f;          // +0x2B8
	goalieSpeed = 550.f;                  // +0x2BC
	goalieJumpAcceptance = 25.f;          // +0x2C0
	goalMinRad = 600.f;                   // +0x2C4
	goalMaxRad = 700.f;                   // +0x2C8
	ballSpawnerComponent = CreateDefaultSubobject<UBallSpawnerComponent>(TEXT("BallSpawner")); // +0x298
}


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// native thunk 0x1434525e0, impl vtable slot 227 0x14557ed30: the scored ball freezes; scaling (non-challenge) mode moves up one level (1..10)
void ATrainingModeMiniGame::ServerOnGoal_Implementation()
{
	if (ballSpawnerComponent != nullptr && ballSpawnerComponent->SpawnedBalls.Num() > 0)
	{
		if (ADiscEntity* Ball = Cast<ADiscEntity>(ballSpawnerComponent->SpawnedBalls[0])) // +0x4F0
		{
			Ball->Freeze(true);
		}
	}
	if (bScalingDifficulty && !bChallengeMode) // +0x2A0 / +0x2A1
	{
		difficultyLevel = FMath::Max((difficultyLevel + 1) % 11, 1); // +0x2A4
		UpdateDifficulty();
	}
}
#endif // CL 22284 reference (stubbed)
