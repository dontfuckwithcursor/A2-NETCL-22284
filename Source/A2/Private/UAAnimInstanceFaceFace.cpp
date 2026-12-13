// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 25 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=same).
// NOTE: complete (bin0 helper #2, 2026-12-05): ctor (0x145355e50, forwards the FObjectInitializer) and NativeUpdateAnimation (slot 101, 0x1453c9c40).
// NOTE: Every other slot in decomp/virtuals is UAnimInstance's own (engine addresses or the folded empty function), i.e. not overridden.
// NOTE: Ctor constants verified with pedis: head offset FRotator(180,-90,0), hand offsets FRotator(0,0,-90); hand offsets_LS = (-9, 0.35f, -2.95f)
// NOTE: (the Y/Z doubles are float literals widened: 0.3499999940395355 / -2.950000047683716).
// NOTE: 0x141393620 = UObjectBase::IsValidLowLevelFast(bool). Hand positions = TransformPositionNoScale (no scale term in the inlined math);
// NOTE: rotations = ComponentQuat * Offset (operand order checked on the inlined quaternion product).
#include "UAAnimInstanceFaceFace.h"
#include "APlayerRenderer.h"
#include "Components/SceneComponent.h"

UAAnimInstanceFaceFace::UAAnimInstanceFaceFace(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	leftHandOffset_LS = FVector(-9.0, 0.35f, -2.95f);
	rightHandOffset_LS = FVector(-9.0, 0.35f, -2.95f);
	playerRenderer = nullptr;
}

void UAAnimInstanceFaceFace::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	playerRenderer = Cast<APlayerRenderer>(GetOwningActor());
	if (playerRenderer->IsValidLowLevelFast() && DeltaSeconds > 0.f) // shipping calls it on a possibly-null pointer (it handles null)
	{
		lHandPos_WS = playerRenderer->lHand->GetComponentTransform().TransformPositionNoScale(leftHandOffset_LS);
		rHandPos_WS = playerRenderer->rHand->GetComponentTransform().TransformPositionNoScale(rightHandOffset_LS);
		headRot = (playerRenderer->head->GetComponentQuat() * HeadRotationOffset).Rotator();
		lHandRot = (playerRenderer->lHand->GetComponentQuat() * LeftHandRotationOffset).Rotator();
		rHandRot = (playerRenderer->rHand->GetComponentQuat() * RightHandRotationOffset).Rotator();
	}
}
