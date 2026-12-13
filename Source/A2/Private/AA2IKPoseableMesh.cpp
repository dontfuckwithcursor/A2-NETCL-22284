// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 2 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=offsets).
// NOTE: complete. ctor 0x1453b75c0 (no other overrides; slot 0 = dtor only).
// NOTE: AActor's OI/default ctors are COMDAT-folded, so the OI form is a guess from the forwarded rdx.
#include "AA2IKPoseableMesh.h"
#include "Components/SceneComponent.h"
#include "Components/PoseableMeshComponent.h"

// 0x1453b75c0
AA2IKPoseableMesh::AA2IKPoseableMesh(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = false;

	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));

	MeshComponent = CreateDefaultSubobject<UPoseableMeshComponent>(TEXT("Mesh"));
	MeshComponent->SetupAttachment(RootComponent);
	MeshComponent->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::OnlyTickPoseWhenRendered; // +0x794 = 4
	MeshComponent->bPerBoneMotionBlur = false;
	MeshComponent->CastShadow = false;
	MeshComponent->bComponentUseFixedSkelBounds = true;
	MeshComponent->bReceivesDecals = false;
}
