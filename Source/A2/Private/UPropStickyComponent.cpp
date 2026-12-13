// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145480d70): cited-game function CHANGED since CL 22284 (0x14543a760); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454815e0): cited-game function CHANGED since CL 22284 (0x14543b020); re-reconstruct from the 31419 binary
// NOTE: complete (bin0 helper #2, 2026-12-05): MoveSafely 0x14547dd50, ReceiveCollision 0x145480d70, ReceiveRelease 0x1454815e0, StopMotion 0x145486740.
// NOTE: No ctor body / virtual overrides in shipping. Identified: AActor slot 222 FindComponentByClass, UPrimitiveComponent slots 225/227
// NOTE: (SetPhysicsLinearVelocity / SetPhysicsAngularVelocityInRadians), UPropMovementComponent slot 188 MoveInterpolationTarget,
// NOTE: 0x14350cb10 SetActorLocation, 0x14350da40 SetActorRotation, 0x1410ad310 FRotator::RotateVector, 0x1436f73b0 FCollisionQueryParams::AddIgnoredActor,
// NOTE: 0x14370e4e0 UWorld::LineTraceSingleByChannel, 0x14109a870 FQuat::FindBetween. Globals verified with pedis (ZeroVector 0x1495cc2e0,
// NOTE: ZeroRotator 0x1495cc3f8, FCollisionResponseParams::DefaultResponseParam 0x149b1ace8).
// NOTE: The "stop" blocks inside ReceiveCollision/ReceiveRelease are inlined copies of StopMotion that also clear bGravityEnabled
// NOTE: (ReceiveRelease sets it first); written out explicitly to match.
#include "UPropStickyComponent.h"
#include "UPropMovementComponent.h"
#include "GameFramework/Actor.h"
#include "Components/PrimitiveComponent.h"
#include "Engine/World.h"
#include "CollisionQueryParams.h"

// native thunk 0x14538e280, impl 0x14547dd50
void UPropStickyComponent::MoveSafely(AActor* actor, UPropMovementComponent* movement, const FVector& position, const FRotator& rotation)
{
	if (movement)
	{
		movement->MoveInterpolationTarget(position, rotation);
		return;
	}
	actor->SetActorLocation(position);
	actor->SetActorRotation(rotation);
}

// native thunk 0x14538e480, impl 0x145480d70
void UPropStickyComponent::ReceiveCollision()
{
	if (!stickOnCollision)
	{
		return;
	}

	AActor* Owner = GetOwner();
	bool bStopMotion = !directionalStickOnCollision;
	UPropMovementComponent* Movement = Owner->FindComponentByClass<UPropMovementComponent>();

	if (directionalStickOnCollision)
	{
		FHitResult Hit;
		const FVector ActorLocation = Owner->GetActorLocation();
		const FRotator ActorRotation = Owner->GetActorRotation();
		const FVector RayStart = ActorLocation + ActorRotation.RotateVector(stickyRayStartPoint.GetTranslation());
		const FVector RayEnd = ActorLocation + ActorRotation.RotateVector(stickyRayEndPoint.GetTranslation());

		FCollisionQueryParams QueryParams;
		QueryParams.AddIgnoredActor(Owner);
		GetWorld()->LineTraceSingleByChannel(Hit, RayStart, RayEnd, stickyTraceChannel, QueryParams);

		if (Hit.bBlockingHit)
		{
			const FVector AnchorLocation = ActorLocation + ActorRotation.RotateVector(stickyAnchorPoint.GetTranslation());
			if (snapRotation)
			{
				const FQuat AlignRotation = FQuat::FindBetween(RayEnd - RayStart, -Hit.ImpactNormal);
				const FRotator NewRotation = (AlignRotation * Owner->GetActorQuat()).Rotator();
				const FVector NewLocation = Hit.ImpactPoint - (AnchorLocation - ActorLocation);
				if (Movement)
				{
					Movement->MoveInterpolationTarget(NewLocation, NewRotation);
				}
				else
				{
					Owner->SetActorLocation(NewLocation);
					Owner->SetActorRotation(NewRotation);
				}
			}
			else
			{
				const FVector NewLocation = Hit.ImpactPoint - (AnchorLocation - ActorLocation);
				if (Movement)
				{
					Movement->MoveInterpolationTarget(NewLocation, ActorRotation);
				}
				else
				{
					Owner->SetActorLocation(NewLocation);
					Owner->SetActorRotation(ActorRotation);
				}
			}
			bStopMotion = true;
		}
	}

	if (bStopMotion)
	{
		if (Movement)
		{
			Movement->Velocity = FVector::ZeroVector;
			Movement->AngularVelocity = FVector::ZeroVector;
			Movement->bGravityEnabled = false;
		}
		else if (UPrimitiveComponent* Primitive = Owner->FindComponentByClass<UPrimitiveComponent>())
		{
			Primitive->SetPhysicsLinearVelocity(FVector::ZeroVector);
			Primitive->SetPhysicsAngularVelocityInRadians(FVector::ZeroVector);
		}
	}
}

// native thunk 0x14538e500, impl 0x1454815e0
void UPropStickyComponent::ReceiveRelease()
{
	AActor* Owner = GetOwner();
	UPropMovementComponent* Movement = Owner->FindComponentByClass<UPropMovementComponent>();
	if (Movement)
	{
		Movement->bGravityEnabled = true;
	}

	if (!stickOnRelease)
	{
		return;
	}

	FHitResult Hit;
	const FVector ActorLocation = Owner->GetActorLocation();
	const FRotator ActorRotation = Owner->GetActorRotation();
	const FVector RayStart = ActorLocation + ActorRotation.RotateVector(stickyRayStartPoint.GetTranslation());
	const FVector RayEnd = ActorLocation + ActorRotation.RotateVector(stickyRayEndPoint.GetTranslation());

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(Owner);
	GetWorld()->LineTraceSingleByChannel(Hit, RayStart, RayEnd, stickyTraceChannel, QueryParams);

	if (!Hit.bBlockingHit)
	{
		return;
	}

	const FVector AnchorLocation = ActorLocation + ActorRotation.RotateVector(stickyAnchorPoint.GetTranslation());
	const FVector NewLocation = Hit.ImpactPoint - (AnchorLocation - ActorLocation);
	FRotator NewRotation = ActorRotation;
	if (snapRotation)
	{
		const FQuat AlignRotation = FQuat::FindBetween(RayEnd - RayStart, -Hit.ImpactNormal);
		NewRotation = (AlignRotation * Owner->GetActorQuat()).Rotator();
	}

	if (Movement)
	{
		Movement->MoveInterpolationTarget(NewLocation, NewRotation);
		Movement->Velocity = FVector::ZeroVector;
		Movement->AngularVelocity = FVector::ZeroVector;
		Movement->bGravityEnabled = false;
		return;
	}

	Owner->SetActorLocation(NewLocation);
	Owner->SetActorRotation(NewRotation);
	if (UPrimitiveComponent* Primitive = Owner->FindComponentByClass<UPrimitiveComponent>())
	{
		Primitive->SetPhysicsLinearVelocity(FVector::ZeroVector);
		Primitive->SetPhysicsAngularVelocityInRadians(FVector::ZeroVector);
	}
}

// native thunk 0x14538ec90, impl 0x145486740
void UPropStickyComponent::StopMotion(AActor* actor, UPropMovementComponent* movement)
{
	if (movement)
	{
		movement->Velocity = FVector::ZeroVector;
		movement->AngularVelocity = FVector::ZeroVector;
		return;
	}
	if (UPrimitiveComponent* Primitive = actor->FindComponentByClass<UPrimitiveComponent>())
	{
		Primitive->SetPhysicsLinearVelocity(FVector::ZeroVector);
		Primitive->SetPhysicsAngularVelocityInRadians(FVector::ZeroVector);
	}
}

// ctor 0x1454672c0 (shipping; USceneComponent() first)
UPropStickyComponent::UPropStickyComponent()
{
	PrimaryComponentTick.bCanEverTick = false; // byte +0x42 &= ~2
	stickOnRelease = true;               // +0x230..+0x233 = 0x01000101
	stickOnCollision = true;
	directionalStickOnCollision = false;
	snapRotation = true;
	stickyAnchorPoint = FTransform(FQuat::Identity, FVector(0.0, 0.0, -10.0), FVector::OneVector);   // +0x240, translation Z (+0x270) = -10
	stickyRayStartPoint = FTransform::Identity;                                                     // +0x2A0
	stickyRayEndPoint = FTransform(FQuat::Identity, FVector(0.0, 0.0, -20.0), FVector::OneVector);   // +0x300, translation Z (+0x330) = -20
	stickyTraceChannel = ECC_WorldStatic; // +0x360 = 0
}
