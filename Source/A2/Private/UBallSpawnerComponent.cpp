// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x14477d6c0): cited-game function CHANGED since CL 22284 (0x1446cb640); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453e7ca0): cited-game function CHANGED since CL 22284 (0x1446cd5e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1446dc440); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447718a0): cited-game function CHANGED since CL 22284 (0x1446fa440); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14535ccb0): owned function CHANGED since CL 22284 (0x14530e5d0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14535e880): owned function CHANGED since CL 22284 (0x1453101d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453162b0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144a32730): cited-game function CHANGED since CL 22284 (0x145316850); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453801a0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453e2660): owned function CHANGED since CL 22284 (0x14538aa70); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145418530): cited-game function CHANGED since CL 22284 (0x145390550); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145391120); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453e9a80): cited-game function CHANGED since CL 22284 (0x1453934f0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453f7f10): owned function CHANGED since CL 22284 (0x14539eda0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453fbdd0): cited-game function CHANGED since CL 22284 (0x1453a2690); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453a3330); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453e7560): cited-game function CHANGED since CL 22284 (0x1453a36b0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453fdba0): cited-game function CHANGED since CL 22284 (0x1453a3af0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453fde10): cited-game function CHANGED since CL 22284 (0x1453a3cb0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453a4110); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453a66a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453aa250); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453aba10); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14540bce0): cited-game function CHANGED since CL 22284 (0x1453b2ff0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453c0dc0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14541a5f0): cited-game function CHANGED since CL 22284 (0x1453c1c30); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145414380): cited-game function CHANGED since CL 22284 (0x1453c2170); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453c23f5); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453c2b60); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145418df0): cited-game function CHANGED since CL 22284 (0x1453c2c30); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145419b10): cited-game function CHANGED since CL 22284 (0x1453c3530); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14541b7a0): cited-game function CHANGED since CL 22284 (0x1453c43c0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14541e1d0): owned function CHANGED since CL 22284 (0x1453c85e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454410f0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: first pass. Done: ctor, EndPlay, TickComponent (non-Iris path), all simple UFUNCTIONs, ResetHeartBall_Server_Implementation (slot 209),
// NOTE: SpawnBall (slot 210), SmoothResetBall (213), AddSmoothOffset (214), KillBall (215), KillPersonalBall, KillPersonalBallUsingDisc, Place*/Reset*.
// NOTE: Findings: DiscWasHit and ProcessQueuedGrounding share one folded body (bBallWasGrounded = true; OnBallGrounded.Broadcast()).
// NOTE: UFUNCTIONs AddSmoothOffset/KillBall/SmoothResetBall/SpawnBall/SpawnPersonalBall/SpawnSinglePersonalBall are virtual in shipping (slots 214/215/213/210/211/212);
// NOTE: SetCollisionEnabled in SpawnBall = UPrimitiveComponent vtable +0x730 call (args 1 then 3), name assumed.
// NOTE: Original source: A2/Private/GameModeComponents/BallSpawnerComponent.cpp. 0x14536b1f0[22284] = ADiscEntity::DisableSimulation.
// NOTE: `virtual` was added to their declarations (reflection unchanged).
#include "UBallSpawnerComponent.h"
#include "UGenericPoolingManager.h"
#include "UA2PoolingInterface.h"
#if UE_WITH_IRIS
#include "Net/Iris/ReplicationSystem/ReplicationSystemUtil.h"
#endif
FArchive& operator<<(FArchive& Ar, FBallSpawnParameters& Parameters); // net event payload, defined below
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"
#include "UNetEventsManager.h"
#include "ADiscEntity.h"
#include "AVRPawn.h"
#include "AModuleSlot.h"
#include "UPrefabComponent.h"
#include "ULoadedGameMode.h"
#include "UPropMovementComponent.h"
#include "UA2GravityComponent.h"
#include "UA2PhysicsSync.h"
#include "UGrabbableComponent.h"
#include "Components/SphereComponent.h"
#include "Engine/World.h"
#include "Engine/NetDriver.h"
#include "Engine/PackageMapClient.h"
#include "Kismet/KismetSystemLibrary.h"

// shipping category global 0x149d7b0a8 (pedis logcat)
#include "A2Log.h"
UBallSpawnerComponent::UBallSpawnerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
	bUseAttachParentBound = true;
	ComponentName = FString("ballSpawner"); // ULuauBehavior +0x360 (the Luau component type name)
}
// vtable slot 119, shipping 0x1453f7f10
void UBallSpawnerComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	if (EndPlayReason == EEndPlayReason::Destroyed)
	{
		for (AActor* Ball : SpawnedBalls)
		{
			if (Ball)
			{
				Ball->Destroy();
			}
		}
		SpawnedBalls.Empty();
	}
}
// vtable slot 121, shipping 0x14541e1d0
void UBallSpawnerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bListeningToBallRolling)
	{
		CheckForDeletedBalls();
		ADiscEntity* Ball = SpawnedBalls.Num() != 0 ? static_cast<ADiscEntity*>(SpawnedBalls[0].Get()) : nullptr;
		if (Ball && Ball->MovementComponent && Ball->MovementComponent->bIsRolling)
		{
			CheckIfBallGroundedUponHit(Ball->MovementComponent->LastRollingHit, Ball->GetVelocity());
		}
		else
		{
			bListeningToBallRolling = false;
		}
		return;
	}

	if (bSmoothlyResetting)
	{
		if (!Disc)
		{
			return;
		}
		if ((float)SmoothResetStartTime + 2.0f <= GetWorld()->TimeSeconds)
		{
			Disc->SetActorLocation(GetComponentLocation());
		}
		else
		{
			const FVector Current = Disc->GetActorLocation();
			const FVector Target = GetComponentLocation();
			if (Current != Target)
			{
				// 0x1410b4600 = UKismetMathLibrary::VInterpTo_Constant (FMath::VInterpConstantTo); speed 300 (float 0x1494d6a18[22284])
				Disc->SetActorLocation(FMath::VInterpConstantTo(Current, Target, DeltaTime, 300.f));
				return;
			}
		}
		bSmoothlyResetting = false;
		return;
	}

	if (bSmoothlyOffsetting)
	{
		if (!Disc)
		{
			return;
		}
		if ((float)SmoothOffsetStartTime + 2.0f <= GetWorld()->TimeSeconds)
		{
			Disc->SetActorLocation(SmoothOffsetDestination);
		}
		else
		{
			const FVector Current = Disc->GetActorLocation();
			if (Current != SmoothOffsetDestination)
			{
				// 0x1410b4600 = FMath::VInterpConstantTo
				Disc->SetActorLocation(FMath::VInterpConstantTo(Current, SmoothOffsetDestination, DeltaTime, 300.f));
				return;
			}
		}
		bSmoothlyOffsetting = false;
		return;
	}

	if (!bWaitingForBallNetGUID)
	{
		SetComponentTickEnabled(false);
		return;
	}

	if (!Disc)
	{
		return;
	}

	bool bHasNetGUID = false;
	UNetDriver* NetDriver = GetWorld()->GetNetDriver();
	if (NetDriver && NetDriver->IsUsingIrisReplication())
	{
#if UE_WITH_IRIS
		// Iris path (0x141e79e60): the actor bridge's ref handle; ready once valid and the ball waited more than 0.25 s
		if (UE::Net::FReplicationSystemUtil::GetActorReplicationBridge(Disc) != nullptr)
		{
			const UE::Net::FNetHandle Handle = UE::Net::FReplicationSystemUtil::GetNetHandle(Disc);
			bHasNetGUID = Handle.IsValid() && WaitingForBallNetGUIDTime > 0.25f;
		}
#endif
	}
	else if (NetDriver)
	{
		bHasNetGUID = NetDriver->GuidCache->GetNetGUID(Disc).ObjectId > 1;
	}

	if (bHasNetGUID)
	{
		DiscWasSpawned.Broadcast();
		DiscWasSpawnedWithDiscArg.Broadcast(Disc);
		if (Disc->bIsPersonalBall)
		{
			Disc->PlayerWhoSpawnedThisBall->Client_UpdatePersonalBallIndicator(!Disc->bIsFrozen, Disc);
		}
		WaitingForBallNetGUIDTime = 0.f;
		bWaitingForBallNetGUID = false;
	}
	WaitingForBallNetGUIDTime += DeltaTime;
}
// native thunk 0x14535cf60 (virtual slot 214, 0x145418530)
void UBallSpawnerComponent::AddSmoothOffset(const FVector& Offset)
{
	if (SpawnedBalls.Num() != 0 && SpawnedBalls[0])
	{
		bSmoothlyOffsetting = true;
		SetComponentTickEnabled(true);
		SmoothOffsetStartTime = (int32)GetWorld()->TimeSeconds;
		SmoothOffsetDestination = Disc->GetActorLocation() + Offset;
		PreOffsetPosition = Disc->GetActorLocation();
	}
}

// native thunk 0x14535cff0
void UBallSpawnerComponent::AddSmoothOffsetFromClient(ADiscEntity* LocalDisc, const FVector& Offset)
{

	// impl 0x1453e7690
	Disc = LocalDisc; // +0x580
	if (!IsValid(LocalDisc))
	{
		return;
	}
	if (Disc->physicsSync != nullptr && Disc->physicsSync->IsOwner()) // 0x14547cd30
	{
		bSmoothlyOffsetting = true; // +0x58C
		SmoothOffsetStartTime = (int32)GetWorld()->TimeSeconds; // World +0x6C0
		SmoothOffsetDestination = Disc->GetActorLocation() + Offset; // +0x598
		SmoothOffsetStartPosition = Disc->GetActorLocation();        // +0x5B0
		SetComponentTickEnabled(true);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("UBallSpawnerComponent::AddSmoothOffsetFromClient -- client who called this is not the owner of the ball")); // :887
	}
}

// native thunk 0x14535d0d0
// vslot 217, 0x1453e77f0
void UBallSpawnerComponent::AddSmoothOffsetOverTime(const FVector& Offset, float Seconds)
{
	if (SpawnedBalls.Num() != 0 && SpawnedBalls[0])
	{
		const FVector StartPosition = Disc->GetActorLocation(); // +0x580, no null check
		SmoothOffsetLength = Seconds;                           // +0x590
		bSmoothlyOffsetting = true;                             // +0x58C
		SmoothOffsetStartPosition = StartPosition;              // +0x5B0
		SmoothOffsetStartTime = (int32)GetWorld()->TimeSeconds; // +0x650
		SmoothOffsetDestination = Disc->GetActorLocation() + Offset; // +0x598
		SetComponentTickEnabled(true);                          // vslot +0x3D8
	}
}

// native thunk 0x14535d1b0
void UBallSpawnerComponent::AddSmoothSpinOverTime(float SpinSpeed, float Seconds)
{

	// impl 0x1453e7920
	if (SpawnedBalls.Num() != 0 && SpawnedBalls[0] != nullptr)
	{
		SmoothSpinLength = Seconds;    // +0x5CC
		bSmoothlySpinning = true;      // +0x5C8
		SmoothSpinSpeed = SpinSpeed;   // +0x5D0
		SmoothSpinStartTime = (int32)GetWorld()->TimeSeconds; // World +0x6C0 (cvttsd2si)
		SetComponentTickEnabled(true); // vtable +0x3D8
	}
}

// native thunk 0x14535d2b0
// impl 0x1453e9a80
void UBallSpawnerComponent::BeginListeningForBallGrounded()
{
	ListenForBallGrounded = true;
	CheckForDeletedBalls();
	if (SpawnedBalls.Num() != 0)
	{
		if (ADiscEntity* Ball = static_cast<ADiscEntity*>(SpawnedBalls[0].Get()))
		{
			if (Ball->MovementComponent->bIsRolling)
			{
				bListeningToBallRolling = true;
				SetComponentTickEnabled(true);
			}
			Ball->MovementComponent->OnBounce.AddUniqueDynamic(this, &UBallSpawnerComponent::CheckIfBallGroundedUponHit);
			if (!Ball->bIsFrozen)
			{
				Ball->ForceUpdate();
			}
		}
	}
}

// native thunk 0x14535d2d0
// impl 0x1453ef350
void UBallSpawnerComponent::CheckForDeletedBalls()
{
	for (int32 i = 0; i < SpawnedBalls.Num(); ++i)
	{
		if (!SpawnedBalls[i])
		{
			SpawnedBalls.Remove(nullptr);
		}
	}
}

// native thunk 0x14535d2f0
// impl 0x1453ef580
void UBallSpawnerComponent::CheckIfBallGroundedUponHit(const FHitResult& Hit, const FVector& OldVelocity)
{
	UWorld* World = GetWorld();
	if (!World || World->GetNetMode() != NM_Standalone || !ListenForBallGrounded || bHasQueuedGrounding)
	{
		return;
	}

	if (Hit.GetActor() && Cast<AVRPawn>(Hit.GetActor()))
	{
		return;
	}

	if (GetOwner())
	{
		if (AModuleSlot* Slot = Cast<AModuleSlot>(GetOwner()))
		{
			if (Disc)
			{
				const float UpDot = Slot->GetActorUpVector() | Hit.Normal;
				const FVector LocalDiscLocation = Slot->GetActorTransform().InverseTransformPosition(Disc->GetActorLocation());
				if (FMath::Abs(LocalDiscLocation.Z) <= 350.0 && UpDot > 0.8)
				{
					bBallWasGrounded = true;
					OnBallGrounded.Broadcast();
				}
			}
		}
	}
}

// native thunk 0x14535d530
// impl 0x1453f3700
void UBallSpawnerComponent::DestroyBall(ADiscEntity* Entity)
{
	if (!Entity)
	{
		return;
	}
	UWorld* World = GetWorld();
	if (World && World->GetNetMode() == NM_Client) // 0x14402cf90 == 3
	{
		UNetEventsManager* NetEventsManager = GetWorld() ? GetWorld()->GetSubsystem<UNetEventsManager>() : nullptr;
		if (NetEventsManager) // shipping calls SendEvent<FGuid, ADiscEntity*> 0x1453db640 unchecked
		{
			NetEventsManager->SendEvent(ObjectPrefabComponent->NetworkGUId.ID.ToString(EGuidFormats::DigitsWithHyphens)
				+ FString("_BallSpawner_DestroyBall_Server"), FGuid(), Entity);
		}
	}
	else
	{
		HandleDestroyBallServer(FGuid(), Entity); // 0x1453f3870
	}
}

// native thunk 0x14535d5e0 (same folded body as ProcessQueuedGrounding)
void UBallSpawnerComponent::DiscWasHit()
{
	bBallWasGrounded = true;
	OnBallGrounded.Broadcast();
}

// native thunk 0x1434ab1c0 (thunk calls USceneComponent::K2_GetComponentLocation directly)
FVector UBallSpawnerComponent::GetActorLocationLuau()
{
	return GetComponentLocation();
}

// native thunk 0x14535d6c0
// impl 0x1453fa020
FVector UBallSpawnerComponent::GetForwardVectorLuau()
{
	return GetForwardVector();
}

// native thunk 0x14535d780
// impl 0x1453fb280
ADiscEntity* UBallSpawnerComponent::GetSpawnedBall()
{
	CheckForDeletedBalls();
	return SpawnedBalls.Num() != 0 ? static_cast<ADiscEntity*>(SpawnedBalls[0].Get()) : nullptr;
}

// native thunk 0x14535d7b0
FVector UBallSpawnerComponent::GetUpVectorLuau()
{

	// impl 0x1453fbc60
	return GetUpVector(); // 0x1437cfec0
}

// native thunk 0x14535d870
// impl 0x1453fbdd0
void UBallSpawnerComponent::GravitateBall()
{
	if (SpawnedBalls.Num() != 0)
	{
		if (AActor* Ball = SpawnedBalls[0])
		{
			const FVector OwnerLocation = GetOwner()->GetActorLocation();
			const FVector BallLocation = Ball->GetActorLocation();
			Cast<ADiscEntity>(Ball)->SetVelocity(OwnerLocation - BallLocation);
		}
	}
}

// native thunk 0x14535d890 (virtual slot 215, 0x1453e7560)
void UBallSpawnerComponent::KillBall(int32 Index)
{
	if (SpawnedBalls.Num() != 0)
	{
		AActor* Ball = SpawnedBalls[Index];
		if (Ball)
		{
			SpawnedBalls.RemoveAt(Index);
			Ball->Destroy();
			if (ObjectPrefabComponent && ObjectPrefabComponent->Gamemode)
			{
				ObjectPrefabComponent->Gamemode->SpawnedBalls.Remove(Ball);
			}

			const TWeakObjectPtr<AActor> WeakBall(Ball);
			TArray<int32> EmptiedKeys;
			for (TPair<int32, TArray<TWeakObjectPtr<AActor>>>& Pair : PersonalBalls)
			{
				const int32 OldNum = Pair.Value.Num();
				if (OldNum != 0)
				{
					Pair.Value.Remove(WeakBall);
					if (OldNum != Pair.Value.Num())
					{
						EmptiedKeys.Add(Pair.Key);
					}
				}
			}
			for (int32 Key : EmptiedKeys)
			{
				PersonalBalls.Remove(Key);
			}
		}
	}
	if (SpawnedBalls.Num() == 0)
	{
		Disc = nullptr;
	}
}

// native thunk 0x14535d920
// impl 0x1453fdba0
void UBallSpawnerComponent::KillPersonalBall(int32 PlayerIndex)
{
	if (TArray<TWeakObjectPtr<AActor>>* Balls = PersonalBalls.Find(PlayerIndex))
	{
		AVRPawn* Pawn = AVRPawn::GetPlayerByID(GetWorld(), PlayerIndex);
		if (Pawn && Pawn->PersonalBallSpawner == this)
		{
			Pawn->PersonalBallSpawner = nullptr;
		}
		const TArray<TWeakObjectPtr<AActor>> BallsCopy = *Balls;
		for (const TWeakObjectPtr<AActor>& Ball : BallsCopy)
		{
			if (Ball.IsValid())
			{
				Ball.Get()->Destroy();
			}
		}
		PersonalBalls.Remove(PlayerIndex);
	}
}

// native thunk 0x14535d9b0
// impl 0x1453fde10
void UBallSpawnerComponent::KillPersonalBallUsingDisc(ADiscEntity* DiscToDestroy)
{
	if (!SpawnedBalls.Contains(DiscToDestroy))
	{
		return;
	}

	TArray<int32> OwnerKeys;
	for (TPair<int32, TArray<TWeakObjectPtr<AActor>>>& Pair : PersonalBalls)
	{
		const TWeakObjectPtr<AActor> WeakDisc(DiscToDestroy);
		const int32 OldNum = Pair.Value.Num();
		if (OldNum != 0)
		{
			Pair.Value.Remove(WeakDisc);
			if (OldNum != Pair.Value.Num())
			{
				OwnerKeys.Add(Pair.Key);
			}
		}
	}
	for (int32 Key : OwnerKeys)
	{
		AVRPawn* Pawn = AVRPawn::GetPlayerByID(GetWorld(), Key);
		if (Pawn && Pawn->PersonalBallSpawner == this)
		{
			Pawn->PersonalBallSpawner = nullptr;
		}
	}
	DiscToDestroy->Destroy();
	SpawnedBalls.Remove(DiscToDestroy);
	if (ObjectPrefabComponent && ObjectPrefabComponent->Gamemode)
	{
		ObjectPrefabComponent->Gamemode->SpawnedBalls.Remove(DiscToDestroy);
	}
	for (int32 Key : OwnerKeys)
	{
		PersonalBalls.Remove(Key);
	}
}

// native thunk 0x14535dbb0
// impl 0x14540c0e0
void UBallSpawnerComponent::PlaceBallOneUnitAboveFloor()
{
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(Disc);
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldStatic)); // 0x1438c3a90

	const FVector End = Disc->GetActorLocation() + Disc->gravityComponent->GetGravityDir() * 5000.0; // 0x1453c6ed0
	FHitResult Hit;
	// trace colors 0x147408c90 = (1,0,0,1) and 0x147408ca0 = (0,1,0,1): FLinearColor::Red / Green
	if (UKismetSystemLibrary::LineTraceSingleForObjects(GetWorld(), Disc->GetActorLocation(), End, ObjectTypes, true, ActorsToIgnore,
		EDrawDebugTrace::None, Hit, true, FLinearColor::Red, FLinearColor::Green, 5.0f)) // 0x143a139a0
	{
		const FVector GravityDir = Disc->gravityComponent->GetGravityDir();
		const float Radius = Disc->sphereComponent->GetScaledSphereRadius();
		Disc->SetActorLocation(Hit.Location - GravityDir * Radius);
		Disc->SetVelocity(FVector::ZeroVector); // inlined
		Disc->Freeze(true, true); // 0x1453f9240
	}
}

// native thunk 0x14535db90
// impl 0x14540bce0
void UBallSpawnerComponent::PlaceBallOnFloor()
{
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(Disc);
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldStatic));

	const FVector End = Disc->GetActorLocation() + Disc->gravityComponent->GetGravityDir() * 5000.0;
	FHitResult Hit;
	// trace colors 0x147408c90 = (1,0,0,1) and 0x147408ca0 = (0,1,0,1): FLinearColor::Red / Green
	if (UKismetSystemLibrary::LineTraceSingleForObjects(GetWorld(), Disc->GetActorLocation(), End, ObjectTypes, true, ActorsToIgnore,
		EDrawDebugTrace::None, Hit, true, FLinearColor::Red, FLinearColor::Green, 5.0f))
	{
		const FVector GravityDir = Disc->gravityComponent->GetGravityDir();
		const float Radius = Disc->sphereComponent->GetScaledSphereRadius();
		Disc->SetActorLocation(Hit.Location - GravityDir * Radius * 0.8);
		Disc->SetVelocity(FVector::ZeroVector);
	}
}

// native thunk 0x14535d5e0 (same folded body as DiscWasHit)
void UBallSpawnerComponent::ProcessQueuedGrounding()
{
	bBallWasGrounded = true;
	OnBallGrounded.Broadcast();
}

// native thunk 0x14535dea0
// impl 0x145413c60
void UBallSpawnerComponent::ResetBall()
{
	if (Disc)
	{
		Disc->SetOwnerServer(); // inlined: physicsSync->SetOwnershipData(nullptr, false, false, TimeSeconds) (0x145484cd0)
		if (bShouldFreezeBallUponReset)
		{
			Disc->Freeze(true, true); // 0x1453f9240
		}
		Disc->TeleportTo(GetComponentLocation(), GetComponentQuat().Rotator(), false, true); // vtable +0x5C8
		Disc->SetVelocity(FVector::ZeroVector); // inlined (Velocity and AngularVelocity +0x4E8 cleared)
	}
}

// native thunk 0x14535dec0
// impl 0x145413db0
void UBallSpawnerComponent::ResetBallTo(const FVector& Position)
{
	if (Disc)
	{
		Disc->SetOwnerServer(); // inlined (0x145484cd0)
		if (bShouldFreezeBallUponReset)
		{
			Disc->Freeze(true, true); // 0x1453f9240
		}
		USceneComponent* SlotRoot = ObjectPrefabComponent->Gamemode->AttachedSlot->GetRootComponent();
		const FTransform& SlotTransform = SlotRoot ? SlotRoot->GetComponentTransform() : FTransform::Identity;
		Disc->SetActorLocation(SlotTransform.TransformPosition(Position)); // 0x14350cb10
	}
}

// native thunk 0x14535df50
void UBallSpawnerComponent::ResetHeartBall()
{

	// impl 0x145414180 (ResetHeartBall_Server_Implementation, slot 210 0x145414380, tail-jumps here)
	if (Disc) // +0x580
	{
		if (Disc->physicsSync) // +0x598
		{
			Disc->physicsSync->SleepDestroyTimer = 0.f; // +0xC0
		}
		// the simulation flag is sampled before it is cleared and becomes the pawn's bShouldPlaySound
		const bool bWasSimulating = Disc->MovementComponent->bSimulationEnabled; // +0x568 -> +0x25C mask 0x04
		Disc->MovementComponent->bSimulationEnabled = false;
		Disc->MovementComponent->bShouldUpdate = false;
		if (Disc->bIsHeartBall)
		{
			Disc->SetActorHiddenInGame(true); // vtable +0x360
			Disc->bOutlineVisible = false; // +0x305
		}
		Disc->GetWorld(); // shipping calls it and drops the result
		Disc->MovementComponent->Velocity = FVector::ZeroVector;
		Disc->MovementComponent->AngularVelocity = FVector::ZeroVector;
		if (!Disc->TeleportTo(GetComponentLocation(), GetComponentQuat().Rotator(), false, true)) // vtable +0x5C8
		{
			UE_LOG(LogTemp, Warning, TEXT("Heartball failed to teleport during reset.")); // LOGREC 0x148657800 (BallSpawnerComponent.cpp:320)
		}
		Disc->Freeze(true, true); // 0x1453f9240
		if (Disc->NewGrabbableComponent) // +0x588
		{
			Disc->NewGrabbableComponent->SetGrabbingDisabled(false); // 0x145581d20
		}
		if (AVRPawn* Pawn = Cast<AVRPawn>(GetOwner()))
		{
			Pawn->Client_OnHeartBallReset(bWasSimulating); // 0x1453a4a70
		}
	}
}

// native thunk 0x14535df70 (virtual slot 210, 0x145414380 -> jmp 0x145414180)
void UBallSpawnerComponent::ResetHeartBall_Server_Implementation()
{

	ResetHeartBall(); // slot 210 0x145414380: jmp 0x145414180
}

// native thunk 0x14535dfb0
// impl 0x145416280
void UBallSpawnerComponent::SetIfShouldFreezeBallUponReset(bool bShould)
{
	bShouldFreezeBallUponReset = bShould;
}

// native thunk 0x14535e400 (virtual slot 213, 0x14541a5f0)
void UBallSpawnerComponent::SmoothResetBall()
{
	if (SpawnedBalls.Num() != 0 && SpawnedBalls[0])
	{
		bSmoothlyResetting = true;
		SetComponentTickEnabled(true);
		SmoothResetStartTime = (int32)GetWorld()->TimeSeconds;
		PreResetPosition = Disc->GetActorLocation();
	}
}

// native thunk 0x14535e420
// vslot 216, 0x145418630: the start rotation goes to +0x630 (the field reflection names SmoothSpinStartRotation).
void UBallSpawnerComponent::SmoothResetBallOverTime(float Seconds)
{
	if (SpawnedBalls.Num() != 0 && SpawnedBalls[0])
	{
		SmoothResetStartPosition = Disc->GetActorLocation();                  // +0x618
		SmoothSpinStartRotation = Disc->GetActorRotation().Quaternion();      // +0x630 (0x1410ad8b0, 0x1410a9780)
		SmoothResetLength = Seconds;                                          // +0x594
		bSmoothlyResetting = true;                                            // +0x58B
		SmoothResetStartTime = (int32)GetWorld()->TimeSeconds;                // +0x610
		PreResetPosition = Disc->GetActorLocation();                          // +0x550
		SetComponentTickEnabled(true);
	}
}

// native thunk 0x14535e560 (virtual slot 210, 0x145414380)
void UBallSpawnerComponent::SpawnBall(bool CanSpawnMany, const FVector& OverrideSpawnLocation)
{
	if (SpawnedBalls.Num() != 0)
	{
		CheckForDeletedBalls();
	}

	if (SpawnedBalls.Num() == 0 || CanSpawnMany)
	{
		const FVector SpawnLocation = (OverrideSpawnLocation == FVector::ZeroVector) ? GetComponentLocation() : OverrideSpawnLocation;
		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		const FRotator SpawnRotation = GetComponentQuat().Rotator();
		AActor* Ball = GetWorld()->SpawnActor(DiscClass.Get(), &SpawnLocation, &SpawnRotation, SpawnParams);
		if (Ball)
		{
			if (ObjectPrefabComponent && ObjectPrefabComponent->Gamemode)
			{
				ObjectPrefabComponent->Gamemode->SpawnedBalls.Add(Ball);
			}
			SpawnedBalls.Add(Ball);
			Disc = Cast<ADiscEntity>(Ball);
			if (bShouldSpawnBallFrozen)
			{
				Disc->DisableSimulation();
			}
			Disc->AttachToActor(GetAttachParentActor(), FAttachmentTransformRules::KeepWorldTransform, NAME_None);
			Disc->Spawner = this;
			Disc->SpawnerIndex = SpawnedBalls.Num() - 1;
			Disc->ModuleSlot = ModuleSlot;
			Disc->SetVelocity(FVector::ZeroVector);
			Disc->SetVisibilityOfDiscComponents(false);
			if (ModuleSlot)
			{
				Disc->GetGameSoundManagerEvent(FName(*ModuleSlot->SlotID));
			}
			DiscWasSpawned.Broadcast();
		}
	}
	else
	{
		ADiscEntity* Ball = Cast<ADiscEntity>(SpawnedBalls[0]);
		if (!Ball)
		{
			Disc = nullptr;
			return;
		}
		Disc = Ball;
		Ball->Spawner = this;
		Disc->ModuleSlot = ModuleSlot;
		// 0x1453801a0[22284] = FindComponentByClass<UA2PhysicsSync>; a non-heart ball has its ownership cleared (SetOwnershipData 0x1454410f0[22284])
		if (UA2PhysicsSync* Sync = Disc->FindComponentByClass<UA2PhysicsSync>())
		{
			if (!Disc->bIsHeartBall) // disc +0x518
			{
				Sync->SetOwnershipData(nullptr, false, false, GetWorld()->TimeSeconds);
			}
		}
		FHitResult Hit;
		Disc->sphereComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		if (!Disc->SetActorLocationAndRotation(GetComponentLocation(), GetComponentQuat().Rotator(), true, &Hit, ETeleportType::ResetPhysics))
		{
			UE_LOG(LogA2, Warning, TEXT("UBallSpawnerComponent::SpawnBall: Ball %s failed to teleport."), *GetNameSafe(Disc));
		}
		Disc->sphereComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		Disc->UnFreeze(true); // 0x1453c23f5[22284]: dl = 1 (re-enable simulation)
	}
}

// native thunk 0x14535e650
// impl 0x14535b370
void UBallSpawnerComponent::SpawnBallTest(const TArray<FBallSpawnParameters>& Parameters)
{
	// Inline in BallSpawnerComponent.h:196 in shipping: copies the parameters and logs.
	TArray<FBallSpawnParameters> Copy = Parameters;
	UE_LOG(LogTemp, Error, TEXT("SpawnedMany"));
}

// native thunk 0x14535e770
// impl 0x1454194f0
ADiscEntity* UBallSpawnerComponent::SpawnBallWithParameters(FBallSpawnParameters Parameters)
{
	if (Parameters.TargetPlayerIndex == -1)
	{
		// no first player controller (0x144027d40): shipping resolves a fresh promise (0x1453df350/0x145414da0) to null and returns its value
		if (GetWorld()->GetFirstPlayerController() == nullptr)
		{
			return nullptr;
		}
		Parameters.TargetPlayerIndex = AVRPawn::GetLocalPlayerIndex(GetWorld()); // 0x1455b2170 -> local pawn +0x16FB
	}
	const FGuid RequestId = FGuid::NewGuid(); // 0x1410fb490; promise (0x1453df350) stored under it (+0x6A8, 0x1453d63c0)
	SpawnRequests.Add(RequestId, nullptr);
	UNetEventsManager* NetEventsManager = GetWorld() ? GetWorld()->GetSubsystem<UNetEventsManager>() : nullptr; // vtable +0x188, 0x14473bc00
	if (NetEventsManager != nullptr) // shipping passes it to SendEvent<FGuid, FBallSpawnParameters> 0x1453db970 unchecked
	{
		NetEventsManager->SendEvent(ObjectPrefabComponent->NetworkGUId.ID.ToString(EGuidFormats::DigitsWithHyphens)
			+ FString("_BallSpawner_SpawnBallWithParameters_Server"), RequestId, Parameters);
	}
	// the future's value (0x145415120)
	TWeakObjectPtr<ADiscEntity> Result;
	SpawnRequests.RemoveAndCopyValue(RequestId, Result);
	return Result.Get();
}

// native thunk 0x14535e880
// impl 0x1453c2b60[22284]
ADiscEntity* UBallSpawnerComponent::SpawnHeartBall(const FVector& HandLocation)
{
	SpawnBall(false, HandLocation);
	if (Disc)
	{
		Disc->bIsHeartBall = true;
		Disc->SetPlayerWhoSpawnedThisBall(Cast<AVRPawn>(GetOwner()));
		Disc->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
		return Disc;
	}
	return nullptr;
}

// native thunk 0x14535e920 (virtual slot 211, 0x145418df0)
// Reuses the player's existing personal ball (teleported back here and unfrozen) unless bCanSpawnMany; otherwise spawns one (an
// AlternateDiscClasses entry when Parameters.Type is set), registers it as that player's personal ball and hands its ownership to the
// player. With bShouldKillOtherPersonalBalls, another spawner's personal ball of the player is killed first.
ADiscEntity* UBallSpawnerComponent::SpawnPersonalBall(const FBallSpawnParameters& Parameters, bool bShouldKillOtherPersonalBalls, bool bCanSpawnMany)
{
	const int32 PlayerIndex = Parameters.TargetPlayerIndex;
	auto ClaimPlayer = [this, PlayerIndex, bShouldKillOtherPersonalBalls](AVRPawn* Pawn)
	{
		if (bShouldKillOtherPersonalBalls && Pawn->PersonalBallSpawner != nullptr) // pawn +0x1C18
		{
			if (Pawn->PersonalBallSpawner == this)
			{
				return;
			}
			Pawn->PersonalBallSpawner->KillPersonalBall(PlayerIndex);
		}
		Pawn->PersonalBallSpawner = this;
	};

	if (!bCanSpawnMany)
	{
		if (TArray<TWeakObjectPtr<AActor>>* Existing = PersonalBalls.Find(PlayerIndex)) // +0x500
		{
			AVRPawn* Pawn = AVRPawn::GetPlayerByID(GetWorld(), PlayerIndex);
			if (Pawn == nullptr)
			{
				return nullptr;
			}
			ADiscEntity* Ball = Cast<ADiscEntity>((*Existing)[0].Get());
			Disc = Ball; // +0x580
			if (Ball == nullptr)
			{
				return nullptr;
			}
			Ball->Spawner = this;
			Ball->ModuleSlot = ModuleSlot; // +0x448
			UA2PhysicsSync* Sync = Ball->FindComponentByClass<UA2PhysicsSync>(); // 0x1453801a0[22284]
			Ball->bIsPersonalBall = true; // +0x2DA
			Ball->SetPlayerWhoSpawnedThisBall(Pawn);
			ClaimPlayer(Pawn);
			if (Sync != nullptr)
			{
				Sync->SetOwnershipData(nullptr, false, false, GetWorld()->TimeSeconds); // 0x1454410f0[22284]
			}
			Ball->SetVelocity(FVector::ZeroVector); // 0x145415910
			Ball->SetActorLocationAndRotation(GetComponentLocation(), GetComponentQuat(), false, nullptr, ETeleportType::TeleportPhysics);
			Ball->UnFreeze(true);
			return Disc;
		}
	}

	AVRPawn* Pawn = AVRPawn::GetPlayerByID(GetWorld(), PlayerIndex);
	if (Pawn == nullptr)
	{
		return nullptr;
	}
	UClass* BallClass = DiscClass.Get(); // +0x498
	if (Parameters.Type.Len() > 0) // FString Num > 1
	{
		if (const TSubclassOf<AActor>* Alternate = AlternateDiscClasses.Find(FName(*Parameters.Type))) // +0x4A0
		{
			BallClass = Alternate->Get();
		}
	}
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	const FVector SpawnLocation = GetComponentLocation();
	const FRotator SpawnRotation = GetComponentQuat().Rotator();
	AActor* Spawned = GetWorld()->SpawnActor(BallClass, &SpawnLocation, &SpawnRotation, SpawnParams);
	if (Spawned == nullptr)
	{
		return nullptr;
	}
	if (ObjectPrefabComponent && ObjectPrefabComponent->Gamemode) // +0x438 -> +0x440
	{
		ObjectPrefabComponent->Gamemode->SpawnedBalls.Add(Spawned);
	}
	SpawnedBalls.Add(Spawned); // +0x4F0
	PersonalBalls.FindOrAdd(PlayerIndex).Add(Spawned);
	Disc = Cast<ADiscEntity>(Spawned);
	Disc->bIsPersonalBall = true;
	Disc->SetPlayerWhoSpawnedThisBall(Pawn);
	if (UA2PhysicsSync* Sync = Disc->FindComponentByClass<UA2PhysicsSync>())
	{
		Sync->SetOwnershipData(Pawn, false, false, GetWorld()->TimeSeconds); // the new ball starts owned by its player
	}
	ClaimPlayer(Pawn);
	Disc->Spawner = this;
	Disc->SpawnerIndex = SpawnedBalls.Num() - 1; // +0x330
	Disc->SetVelocity(FVector::ZeroVector);
	Disc->ModuleSlot = ModuleSlot;
	Disc->SetVisibilityOfDiscComponents(false); // 0x144a32730
	if (ModuleSlot)
	{
		Disc->GetGameSoundManagerEvent(FName(*ModuleSlot->SlotID)); // 0x1453162b0[22284] (SlotID +0x390)
	}
	if (GetWorld() == nullptr || GetWorld()->GetNetMode() != NM_Standalone) // 0x1440a0990[22284]
	{
		SetComponentTickEnabled(true);
		bWaitingForBallNetGUID = true; // +0x5A8
	}
	return Disc;
}

// native thunk 0x14535eac0 (virtual slot 212, 0x145419b10)
// Same as SpawnPersonalBall with bShouldKillOtherPersonalBalls and without bCanSpawnMany, Type or the ownership hand-over for new balls.
void UBallSpawnerComponent::SpawnSinglePersonalBall(int32 PlayerIndex)
{
	auto ClaimPlayer = [this, PlayerIndex](AVRPawn* Pawn)
	{
		if (Pawn->PersonalBallSpawner != nullptr)
		{
			if (Pawn->PersonalBallSpawner == this)
			{
				return;
			}
			Pawn->PersonalBallSpawner->KillPersonalBall(PlayerIndex);
		}
		Pawn->PersonalBallSpawner = this;
	};

	if (TArray<TWeakObjectPtr<AActor>>* Existing = PersonalBalls.Find(PlayerIndex))
	{
		AVRPawn* Pawn = AVRPawn::GetPlayerByID(GetWorld(), PlayerIndex);
		if (Pawn == nullptr)
		{
			return;
		}
		ADiscEntity* Ball = Cast<ADiscEntity>((*Existing)[0].Get());
		Disc = Ball;
		if (Ball == nullptr)
		{
			return;
		}
		Ball->Spawner = this;
		Ball->ModuleSlot = ModuleSlot;
		UA2PhysicsSync* Sync = Ball->FindComponentByClass<UA2PhysicsSync>();
		Ball->bIsPersonalBall = true;
		Ball->SetPlayerWhoSpawnedThisBall(Pawn);
		ClaimPlayer(Pawn);
		if (Sync != nullptr)
		{
			Sync->SetOwnershipData(nullptr, false, false, GetWorld()->TimeSeconds);
		}
		Ball->SetVelocity(FVector::ZeroVector);
		Ball->SetActorLocationAndRotation(GetComponentLocation(), GetComponentQuat(), false, nullptr, ETeleportType::TeleportPhysics);
		Ball->UnFreeze(true);
		return;
	}

	AVRPawn* Pawn = AVRPawn::GetPlayerByID(GetWorld(), PlayerIndex);
	if (Pawn == nullptr)
	{
		return;
	}
	PersonalBalls.FindOrAdd(PlayerIndex);
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	const FVector SpawnLocation = GetComponentLocation();
	const FRotator SpawnRotation = GetComponentQuat().Rotator();
	AActor* Spawned = GetWorld()->SpawnActor(DiscClass.Get(), &SpawnLocation, &SpawnRotation, SpawnParams);
	if (Spawned == nullptr)
	{
		return;
	}
	if (ObjectPrefabComponent && ObjectPrefabComponent->Gamemode)
	{
		ObjectPrefabComponent->Gamemode->SpawnedBalls.Add(Spawned);
	}
	SpawnedBalls.Add(Spawned);
	PersonalBalls.FindOrAdd(PlayerIndex).Add(Spawned);
	Disc = Cast<ADiscEntity>(Spawned);
	Disc->bIsPersonalBall = true;
	Disc->SetPlayerWhoSpawnedThisBall(Pawn);
	ClaimPlayer(Pawn);
	Disc->Spawner = this;
	Disc->SpawnerIndex = SpawnedBalls.Num() - 1;
	Disc->SetVelocity(FVector::ZeroVector);
	Disc->ModuleSlot = ModuleSlot;
	Disc->SetVisibilityOfDiscComponents(false);
	if (ModuleSlot)
	{
		Disc->GetGameSoundManagerEvent(FName(*ModuleSlot->SlotID));
	}
	if (GetWorld() == nullptr || GetWorld()->GetNetMode() != NM_Standalone)
	{
		SetComponentTickEnabled(true);
		bWaitingForBallNetGUID = true;
	}
}

// native thunk 0x14535eb50
// impl 0x14541b7a0
void UBallSpawnerComponent::StopListeningForBallGrounded()
{
	ListenForBallGrounded = false;
	bBallWasGrounded = false;
	bListeningToBallRolling = false;
	CheckForDeletedBalls();
	ADiscEntity* Ball = SpawnedBalls.Num() != 0 ? static_cast<ADiscEntity*>(SpawnedBalls[0].Get()) : nullptr;
	if (Ball->MovementComponent->OnBounce.IsAlreadyBound(this, &UBallSpawnerComponent::CheckIfBallGroundedUponHit))
	{
		Ball->MovementComponent->OnBounce.RemoveDynamic(this, &UBallSpawnerComponent::CheckIfBallGroundedUponHit);
	}
}


// Registers Ball with this behavior's module slot (AModuleSlot::DiscEntities +0x2A0, unique) and its sound-manager event, as slots 195
// and 199 inline it.
static void RegisterBallWithSlot(AModuleSlot* Slot, AActor* Ball, ADiscEntity* Disc)
{
	Slot->DiscEntities.AddUnique(Ball); // +0x2A0
	if (Disc != nullptr)
	{
		Disc->GetGameSoundManagerEvent(FName(*Slot->SlotID)); // 0x1453162b0[22284], SlotID +0x390
	}
}
// slot 196, 0x1453aa250[22284] (no Super call): every spawned ball is re-announced (DiscWasSpawned) and re-attached to the module slot.
void UBallSpawnerComponent::LuauSlot196_OnGameDataChanged()
{
	for (AActor* Ball : SpawnedBalls) // +0x4F0
	{
		if (Ball == nullptr)
		{
			continue;
		}
		ADiscEntity* BallDisc = Cast<ADiscEntity>(Ball);
		DiscWasSpawned.Broadcast(); // +0x5B8
		BallDisc->ModuleSlot = ModuleSlot; // +0x320 <- +0x448 (no null check in shipping)
		if (ModuleSlot != nullptr)
		{
			RegisterBallWithSlot(ModuleSlot, Ball, BallDisc);
		}
	}
}
// slot 198, 0x1453c0dc0[22284]: Super, cache the gamemode's slot ID, then (not on a client) spawn the ball now when "spawnOnStart" is set
// and park it (simulation off) until it is used.
void UBallSpawnerComponent::LuauSlot198_BindServerData()
{
	Super::LuauSlot198_BindServerData(); // 0x1447718a0
	TOptional<FNetVarRef> SpawnOnStartRef = ServerDataRef.FindLeaf(FName("spawnOnStart"), false); // +0x2D0
	if (AttachedSlotID.Len() == 0) // Num <= 1
	{
		AttachedSlotID = ObjectPrefabComponent->Gamemode->AttachedSlot->SlotID; // +0x438 -> +0x440 -> +0x320 -> +0x390
	}
	if (SpawnOnStartRef.IsSet())
	{
		const FNetVarId& Id = SpawnOnStartRef.GetValue().Id;
		const bool bSpawnOnStart = static_cast<FNetworkedBool*>((Id.Local.PoolSelect == 0 ? Id.StoreData->Records0 : Id.StoreData->Records1).GetData()[Id.Local.Index]->Node)->Value;
		UWorld* World = GetWorld();
		if (bSpawnOnStart && (World == nullptr || World->GetNetMode() != NM_Client))
		{
			SpawnBall(false, FVector::ZeroVector); // vtable +0x690 (slot 210)
			Disc->DisableSimulation();             // 0x14536b1f0[22284]
		}
	}
}
// slot 200, 0x145391120[22284]: Super; off clients the spawn / destroy request listeners; the after-spawn listener; the slot ID cache; then an
// existing ball is re-bound to this spawner and its slot and forced to update.
// The three listeners: SpawnBallWithParameters_Server 0x1453c29b0[22284] (0x145382d60[22284]), DestroyBall_Server 0x14539ab20[22284] (0x145382b10[22284]), both off
// clients, and AfterSpawnBall 0x1453b3b10[22284] (0x145381c70[22284]).
void UBallSpawnerComponent::LuauSlot200_BindGameData()
{
	Super::LuauSlot200_BindGameData(); // 0x144751f70
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>(); // 0x14473bc00 (used unchecked below)
	UWorld* World = GetWorld();
	if (World == nullptr || World->GetNetMode() != NM_Client) // 0x14402cf90 != 3
	{
		NetEventsManager->AddListener<FGuid, FBallSpawnParameters>(this, &UBallSpawnerComponent::HandleSpawnBallWithParametersServer,
			ObjectPrefabComponent->NetworkGUId.ID.ToString(EGuidFormats::DigitsWithHyphens) + FString("_BallSpawner_SpawnBallWithParameters_Server")); // 0x1453d9fe0 -> 0x1454197d0
		NetEventsManager->AddListener<FGuid, ADiscEntity*>(this, &UBallSpawnerComponent::HandleDestroyBallServer,
			ObjectPrefabComponent->NetworkGUId.ID.ToString(EGuidFormats::DigitsWithHyphens) + FString("_BallSpawner_DestroyBall_Server")); // 0x1453d9e10 -> 0x1453f3870
	}
	NetEventsManager->AddListener<FGuid, ADiscEntity*>(this, &UBallSpawnerComponent::HandleAfterSpawnBall,
		ObjectPrefabComponent->NetworkGUId.ID.ToString(EGuidFormats::DigitsWithHyphens) + FString("_BallSpawner_AfterSpawnBall")); // 0x1453d9430 -> 0x14540d9b0
	AttachedSlotID = ObjectPrefabComponent->Gamemode->AttachedSlot->SlotID; // +0x720 <- slot +0x3A0 (0x140fd16e0)
	if (Disc != nullptr) // +0x580
	{
		Disc->Spawner = this; // +0x3A8
		if (ModuleSlot != nullptr) // +0x448
		{
			Disc->ModuleSlot = ModuleSlot; // +0x3A0
			ModuleSlot->DiscEntities.AddUnique(Disc); // +0x2A8
			ModuleSlot->BroadcastBallSettings(); // CL 31419: 0x144782150
		}
		Disc->ForceUpdate(); // inlined (MovementComponent +0x568: +0x25C |= 4, +0x122 = 1; heart ball: vtable +0x360(false); 0x1434fbf50)
	}
}
// slot 201, 0x1453e7cb0: Super, drop this object's net-event listeners, destroy the current ball (when it is not one of the spawned
// balls) and every spawned ball, then forget them all.
void UBallSpawnerComponent::LuauSlot201_UnbindNetVars()
{
	Super::LuauSlot201_UnbindNetVars(); // 0x1453e7ca0
	GetWorld()->GetSubsystem<UNetEventsManager>()->RemoveObjectListeners(this); // 0x1446dc440[22284]
	if (Disc != nullptr && !SpawnedBalls.Contains(Disc))
	{
		Disc->Destroy(false, true); // 0x1434eda20
	}
	for (AActor* Ball : SpawnedBalls)
	{
		if (Ball != nullptr)
		{
			Ball->Destroy(false, true);
		}
	}
	SpawnedBalls.Empty();
	PersonalBalls.Empty(); // +0x500 (shrinks to the inline hash when it had more than one bucket)
	Disc = nullptr;
}
// slot 204, 0x1453a66a0[22284] (no Super call): the "spawnOnStart" default (no "default__" prefix in shipping) = true.
void UBallSpawnerComponent::LuauSlot204_BuildDefaults(FNetworkedObject* Defaults)
{
	FNetworkedBool* SpawnOnStartNode = new FNetworkedBool(FName("spawnOnStart"), true); // Malloc 0x40, type 2
	NetVarTrackBoolAllocation(SpawnOnStartNode);
	const int32 Index = Defaults->Children.Add(FNetVarNodePtr(SpawnOnStartNode));
	Defaults->ChildIndices.Add(SpawnOnStartNode->Name, Index);
}
// Net event payload of the spawn request (fields in declaration order).
FArchive& operator<<(FArchive& Ar, FBallSpawnParameters& Parameters)
{
	Ar << Parameters.IsPersonalBall << Parameters.TargetPlayerIndex << Parameters.Position << Parameters.Type;
	return Ar;
}
// 0x1454197d0: off clients the ball is spawned (personal: slot 211 with kill-others; else slot 210 and the spawner's current ball), then
// "<prefab GUID>_BallSpawner_AfterSpawnBall" carries (RequestId, ball) back to every instance.
void UBallSpawnerComponent::HandleSpawnBallWithParametersServer(FGuid RequestId, FBallSpawnParameters Parameters)
{
	UWorld* World = GetWorld();
	if (World && World->GetNetMode() == NM_Client) // 0x14402cf90 == 3
	{
		return;
	}
	ADiscEntity* Ball = nullptr;
	if (Parameters.IsPersonalBall)
	{
		Ball = SpawnPersonalBall(Parameters, true, false); // vtable +0x6A0
	}
	else
	{
		SpawnBall(false, FVector::ZeroVector); // vtable +0x698
		Ball = Disc; // +0x580
	}
	UNetEventsManager* NetEventsManager = GetWorld() ? GetWorld()->GetSubsystem<UNetEventsManager>() : nullptr;
	if (NetEventsManager) // shipping calls SendEvent<FGuid, ADiscEntity*> 0x1453db640 unchecked
	{
		NetEventsManager->SendEvent(ObjectPrefabComponent->NetworkGUId.ID.ToString(EGuidFormats::DigitsWithHyphens)
			+ FString("_BallSpawner_AfterSpawnBall"), RequestId, Ball);
	}
}
// 0x14540d9b0 (shipping name PostSpawnBall, from its log text): resolves a pending request with the spawned ball (registered with the module slot, owned by this spawner)
void UBallSpawnerComponent::HandleAfterSpawnBall(FGuid RequestId, ADiscEntity* Entity)
{
	if (Entity == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("UBallSpawnerComponent::PostSpawnBall -- Entity Is null")); // LOGREC 0x148657768 (BallSpawnerComponent.cpp:271)
		return;
	}
	TWeakObjectPtr<ADiscEntity>* Pending = SpawnRequests.Find(RequestId); // +0x6A8 (0x1410e24e0)
	if (Pending == nullptr)
	{
		return;
	}
	if (ModuleSlot != nullptr) // +0x448
	{
		ModuleSlot->DiscEntities.AddUnique(Entity); // slot +0x2A8
		ModuleSlot->BroadcastBallSettings(); // CL 31419: 0x144782150
	}
	Entity->Spawner = this; // +0x3A8
	// shipping: the promise is set (0x145414da0) and the request removed here (0x14540e9a0); in this reconstruction the requester reads and
	// removes the entry (SpawnRequests, see the header), so only the value is stored.
	*Pending = Entity;
	DiscSpawnedFromLocal.Broadcast(Entity); // CL 31419: +0x678 (0x14348f090)
}
// 0x14539ab20[22284]: off clients, the ball leaves this spawner (DiscBeingDestroyed, spawned list, module slot, personal ball lists) and is destroyed
// CL 31419 0x1453f3cf0 (name INFERRED): pooled balls go back to the generic pool (UGenericPoolingManager, world subsystem 0x1453d7a30),
// others are destroyed (0x1434eda20); either way the ball leaves SpawnedBalls (+0x4F0, 0x141207070).
void UBallSpawnerComponent::ReleaseBall(ADiscEntity* Entity)
{
	UGenericPoolingManager* PoolingManager = GetWorld()->GetSubsystem<UGenericPoolingManager>();
	if (PoolingManager->HasPoolFor(TScriptInterface<IA2PoolingInterface>(Entity))) // 0x1455714e0
	{
		PoolingManager->PutTrainingBallBackInPool(TScriptInterface<IA2PoolingInterface>(Entity)); // 0x145579c00
	}
	else
	{
		Entity->Destroy(false, true); // 0x1434eda20
	}
	SpawnedBalls.Remove(Entity);
}

void UBallSpawnerComponent::HandleDestroyBallServer(FGuid RequestId, ADiscEntity* Entity)
{
	UWorld* World = GetWorld();
	if (World && World->GetNetMode() == NM_Client) // 0x14402cf90 == 3
	{
		return;
	}
	DiscBeingDestroyed.Broadcast(Entity); // +0x668 (0x14348f090)
	if (!SpawnedBalls.Contains(Entity)) // +0x4F0
	{
		return;
	}
	SpawnedBalls.Remove(Entity); // 0x141207070
	if (ObjectPrefabComponent != nullptr && ObjectPrefabComponent->Gamemode != nullptr) // +0x438 -> +0x2B8
	{
		ObjectPrefabComponent->Gamemode->SpawnedBalls.Remove(Entity); // CL 31419: gamemode +0x2C0 (was AttachedSlot->DiscEntities)
	}
	if (Entity != nullptr)
	{
		UE_LOG(LogGenericPooling, Error, TEXT("PoolingDebug: UBallSpawnerComponent::DestroyBall_Server %s"), *GetOwner()->GetFName().ToString()); // LOGREC 0x148657668 (BallSpawnerComponent.cpp:245)
		ReleaseBall(Entity); // 0x1453f3cf0 (CL 31419; was Destroy(false, true))
	}
	TArray<int32> EmptiedPlayers;
	for (TPair<int32, TArray<TWeakObjectPtr<AActor>>>& Pair : PersonalBalls) // +0x500
	{
		const int32 Before = Pair.Value.Num();
		Pair.Value.RemoveAll([Entity](const TWeakObjectPtr<AActor>& Ball) { return Ball.Get() == Entity; });
		if (Pair.Value.Num() != Before)
		{
			EmptiedPlayers.Add(Pair.Key);
		}
	}
	for (const int32 Player : EmptiedPlayers)
	{
		PersonalBalls.Remove(Player); // 0x1453aba10[22284]
	}
}
