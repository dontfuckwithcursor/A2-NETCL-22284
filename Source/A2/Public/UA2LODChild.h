// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UObject/Interface.h"
#include "UA2LODChild.generated.h"


// shipping size 0x28
UINTERFACE(BlueprintType)
class A2_API UA2LODChild : public UInterface
{
	GENERATED_BODY()
};

// mc helper #23: native-side layout from the implementers' IA2LODChild subobjects (vptr + 0x8 data = 0x10: UA2PlayerEntity +0xD0,
// ADiscEntity +0x2B8 (next base at +0x2C8), UPropMovementComponent +0x110) and their slot-2 overrides, which all receive
// (UA2LODComponent +0xAC float, +0xB0 bool) from UA2LODComponent::RegisterChild 0x14557ab50. Vtable: 0 dtor, 1 _getUObject, 2 OnLODUpdated.
class A2_API IA2LODChild
{
	GENERATED_BODY()

public:
	/** vtable slot 2 (name inferred). Default body = shipping 0x145328280 (the slot UPropMovementComponent's IA2LODChild vtable
	 *  0x148665268 keeps): stores both values. Overridden by UA2PlayerEntity 0x1454c95a0, APlayerRenderer 0x1454c91d0, ADiscEntity 0x1453793b8. */
	virtual void OnLODUpdated(float Distance, bool bInView);

	// Non-reflected (shipping offsets relative to the IA2LODChild subobject; ctor defaults from UA2PlayerEntity ctor 0x1454a8580 +0xD8/+0xDC)
	float LODDistance = 0.f;   // +0x8
	bool bLODInView = true;    // +0xC
};
