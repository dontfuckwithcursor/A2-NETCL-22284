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

