#include "ABallRenderer.h"
#include "UA2BatchableStaticMeshComponent.h"
#include "UA2GameObjectSceneManagerComponent.h"
#include "Components/StaticMeshComponent.h"

// slot 114, shipping 0x145525790
void ABallRenderer::BeginPlay()
{
	Super::BeginPlay(); // 0x1434e8890
	bool bHideOutline;
	if (LatestData.bActorHidden) // +0x2E1
	{
		UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(BallMeshComponent); // 0x145492c70 (+0x2F8)
		bHideOutline = true;
	}
	else
	{
		UA2GameObjectSceneManagerComponent::RegisterGameObjectNoManager(BallMeshComponent, true); // 0x1454824b0
		bHideOutline = !LatestData.bOutlineEnabled; // +0x2E0
	}
	OutlineMeshComponent->SetHiddenInGame(bHideOutline); // 0x1437dd010 (+0x300)
}


// CL 31419 0x145523bd0
void ABallRenderer::ApplyRenderData(const FBallRendererData& Data, bool bMove)
{
	LatestData = Data; // +0x2A0
	if (!Data.bActorHidden && bMove)
	{
		SetActorLocationAndRotation(Data.Position, Data.Rotation, false, nullptr, ETeleportType::None); // 0x14350ccc0
	}
	bool bHideOutline;
	if (LatestData.bActorHidden) // +0x2E1
	{
		UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(BallMeshComponent); // 0x145492c70 (+0x2F8)
		bHideOutline = true;
	}
	else
	{
		UA2GameObjectSceneManagerComponent::RegisterGameObjectNoManager(BallMeshComponent, true); // 0x1454824b0
		bHideOutline = !LatestData.bOutlineEnabled; // +0x2E0
	}
	OutlineMeshComponent->SetHiddenInGame(bHideOutline); // 0x1437dd010 (+0x300)
	// Shipping compares the new scale with the length of the mesh's relative scale.
	const double Scale = (double)Data.CalculatedScale;
	if (Scale != BallMeshComponent->GetRelativeScale3D().Size()) // +0x160
	{
		BallMeshComponent->SetRelativeScale3D(FVector(Scale)); // 0x1437df8b0
		OutlineMeshComponent->SetRelativeScale3D(FVector(Scale + 0.009999999776482582));
	}
}
