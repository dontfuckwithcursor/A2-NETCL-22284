// @reconstructed (CL 31419)
// Stand-in for the CL 31419 engine-fork actor hidden-bit setter (deviation D-31419-FORK-HIDDENBITS).
#pragma once

#include "CoreMinimal.h"

class AActor;
class USceneComponent;

namespace A2Fork
{
	/**
	 * Shipping 0x14350e1f0 (engine fork, AActor): sets or clears Mask in the fork's AActor::AxHiddenBits (+0x60), refreshes the actor's
	 * visibility (0x143512b40) and, when bPropagate is set, repeats it for the actor's components. UE_A2 has no AxHiddenBits (D-31419-ENGINE),
	 * so this does nothing: objects the shipping game hides by hidden bit stay visible in the editor build.
	 */
	inline void SetActorHiddenBit(AActor* Actor, uint32 Mask, bool bHidden, bool bPropagate)
	{
	}
	/**
	 * Shipping 0x1437dca40 (engine fork, USceneComponent): the same for a component's AxHiddenBits (+0x190), refreshed through 0x14370f8b0
	 * and, when bPropagate is set, repeated for the attached children. Does nothing here for the same reason (D-31419-FORK-HIDDENBITS).
	 */
	inline void SetComponentHiddenBit(USceneComponent* Component, uint32 Mask, bool bHidden, bool bPropagate)
	{
	}
}
