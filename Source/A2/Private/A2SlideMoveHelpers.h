// @reconstructed
// Slide / sweep helpers shared by the 22284-carried AVRPawn hand code and the CL 31419 rollback paddle movement
// (FA2RollbackPaddleMovement::SweepHandCollision 0x145537890). Moved out of AVRPawn.cpp unchanged (static -> inline).
#pragma once

#include "CoreMinimal.h"
#include "Engine/HitResult.h"
#include "Engine/World.h"
#include "Components/PrimitiveComponent.h"
#include "A2Types.h"

namespace AVRPawnSlide
{
	/** 0x1495DFA84[22284] (1.5): palm-stop probe depth along the contact normal at the end of the sliding path. */
	inline float PalmStopProbeDistance = 1.5f;

	inline FHitResult ClearedHit() // 0x143348260[22284] (FHitResult reset: Time 1, FaceIndex / ElementIndex -1)
	{
		return FHitResult(1.0f);
	}

	inline FVector FacingImpactNormal(const FHitResult& Hit)
	{
		const FVector Normal = Hit.ImpactNormal;
		return (Normal | Hit.Normal) < 0.0 ? Normal * -1.0 : Normal;
	}

	/** 0x145567a50 (UMovementComponent::ComputeSlideVector without the hit): (Delta - N * (Delta|N)) * Time. */
	inline FVector ComputeSlideVector(const FVector& Delta, float Time, const FVector& Normal)
	{
		return (Delta - Normal * (Normal | Delta)) * (double)Time;
	}

	/** 0x145567b10 (UMovementComponent::TwoWallAdjust form; OldNormal = a5, HitNormal = a6). */
	inline FVector TwoWallAdjust(const FVector& InDelta, float Time, const FVector& OldNormal, const FVector& HitNormal)
	{
		FVector Delta = InDelta;
		const double Dot = OldNormal | HitNormal;
		if (Dot > 0.0)
		{
			Delta = (Delta - HitNormal * (Delta | HitNormal)) * (double)Time;
			if ((Delta | InDelta) > 0.0)
			{
				if (FMath::Abs(Dot - 1.0) < 1e-4)
				{
					Delta += HitNormal * 0.01f;
				}
			}
			else
			{
				Delta = FVector::ZeroVector;
			}
			return Delta;
		}
		FVector Crease = HitNormal ^ OldNormal;
		const double CreaseSizeSquared = Crease.SizeSquared();
		if (CreaseSizeSquared != 1.0)
		{
			Crease = CreaseSizeSquared >= 1e-8 ? Crease * (1.0 / FMath::Sqrt(CreaseSizeSquared)) : FVector::ZeroVector;
		}
		Delta = Crease * ((Crease | Delta) * (double)Time);
		if ((Delta | InDelta) < 0.0)
		{
			Delta = -Delta;
		}
		return Delta;
	}

	inline void MarkNoHit(FHitResult& Hit)
	{
		Hit.bBlockingHit = false; // +0xAD bit 0
		Hit.Time = 1.0f;          // qword +0x04 = 0x3F800000: Time 1, Distance 0
		Hit.Distance = 0.0f;
	}

	/** 0x1455861a0 (SlideAlongSurface form): slide along Normal, swept with the component's current rotation. */
	inline FVector SlideAlongSurface(FSafeMoveUtil& MoveUtil, const FVector& Delta, float Time, const FVector& Normal, FHitResult& Hit)
	{
		const FVector Slide = ComputeSlideVector(Delta, Time, Normal);
		if ((Slide | Delta) <= 0.0)
		{
			MarkNoHit(Hit);
		}
		else
		{
			MoveUtil.SafeMoveUpdatedComponent(Slide, MoveUtil.UpdatedPrimitive->GetComponentQuat(), true, Hit, ETeleportType::None);
		}
		return Slide;
	}

	/** 0x145586280: slide in the plane of NormalA adjusted against NormalB (the second wall), swept. */
	inline FVector TwoWallSlide(FSafeMoveUtil& MoveUtil, const FVector& Delta, float Time, const FVector& NormalA, const FVector& NormalB, FHitResult& Hit)
	{
		const FQuat Rotation = MoveUtil.UpdatedPrimitive->GetComponentQuat();
		const FVector Projected = Delta - NormalA * (NormalA | Delta);
		const FVector Slide = TwoWallAdjust(Projected, Time, NormalA, NormalB);
		if ((FMath::Abs(Slide.X) <= 0.001 && FMath::Abs(Slide.Y) <= 0.001 && FMath::Abs(Slide.Z) <= 0.001) || (Slide | Delta) <= 0.0)
		{
			MarkNoHit(Hit);
		}
		else
		{
			MoveUtil.SafeMoveUpdatedComponent(Slide, Rotation, true, Hit, ETeleportType::None);
		}
		return Slide;
	}

	/** 0x14558f5d0: step out along Normal by Distance, apply Move, step back in. Keeps the result (and returns the inward hit) only when
	 *  nothing started penetrating, Move was unobstructed and the hand ended up less than Distance out; otherwise teleports back. */
	inline bool PushOutAndMove(FSafeMoveUtil& MoveUtil, float Distance, const FVector& Move, const FVector& Normal, FHitResult& OutHit)
	{
		UPrimitiveComponent* Component = MoveUtil.UpdatedPrimitive;
		const FVector StartLocation = Component->GetComponentLocation();
		const FQuat Rotation = Component->GetComponentQuat();
		FHitResult OutwardHit(1.0f);
		MoveUtil.SafeMoveUpdatedComponent(Normal * (double)Distance, Rotation, true, OutwardHit, ETeleportType::None);
		bool bKeep = false;
		FHitResult InwardHit(1.0f);
		if (!OutwardHit.bStartPenetrating)
		{
			FHitResult MoveHit(1.0f);
			MoveUtil.SafeMoveUpdatedComponent(Move, Rotation, true, MoveHit, ETeleportType::None);
			if (!MoveHit.bStartPenetrating && MoveHit.Time >= 1.0f)
			{
				MoveUtil.SafeMoveUpdatedComponent(-(Normal * (double)Distance), Rotation, true, InwardHit, ETeleportType::None);
				const float Out = (float)((Component->GetComponentLocation() - StartLocation) | Normal);
				bKeep = Out < Distance;
			}
		}
		if (!bKeep)
		{
			Component->SetWorldLocation(StartLocation, false, nullptr, ETeleportType::None); // 0x1437e1670
			return false;
		}
		OutHit = InwardHit;
		return true;
	}

	/** 0x14558fe20: component multi-sweep Start -> End ("MoveComponent" query, ignoring touches); OutHit takes the earliest blocking hit
	 *  that is earlier than its current Time. Returns the sweep's result. */
	inline bool PalmStopSweep(FSafeMoveUtil& MoveUtil, const FVector& Start, const FVector& End, const FQuat& Rotation, FHitResult& OutHit)
	{
		UPrimitiveComponent* Component = MoveUtil.UpdatedPrimitive;
		FComponentQueryParams Params(SCENE_QUERY_STAT(MoveComponent), Component->GetOwner());
		FCollisionResponseParams ResponseParams;
		Component->InitSweepCollisionParams(Params, ResponseParams); // vtable +0x850
		Params.bIgnoreTouches = true;
		Params.bReturnPhysicalMaterial = Component->bReturnMaterialOnMove;
		TArray<FHitResult> Hits;
		const bool bResult = Component->GetWorld()->ComponentSweepMulti(Hits, Component, Start, End, Rotation, Params);
		if (bResult)
		{
			for (const FHitResult& Candidate : Hits)
			{
				if (Candidate.bBlockingHit && OutHit.Time > Candidate.Time)
				{
					OutHit = Candidate;
				}
			}
		}
		return bResult;
	}
}
