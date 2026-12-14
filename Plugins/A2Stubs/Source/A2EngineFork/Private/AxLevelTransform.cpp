// @reconstructed
#include "AxLevelTransform.h"
#include "Engine/Level.h"
#include "Engine/LevelStreaming.h"
#include "Engine/World.h"
#include "Components/SceneComponent.h"

void AAxLevelTransform::OnLevelAboutToBeAdded(ULevelStreaming* LevelStreaming)
{
	ULevel* LoadedLevel = LevelStreaming->GetLoadedLevel();
	UWorld* World = LevelStreaming->GetWorld();
	if (!World || !LoadedLevel)
	{
		return;
	}

	const FString LevelName = FPaths::GetBaseFilename(LoadedLevel->GetOuter()->GetName());

	for (AActor* Actor : World->PersistentLevel->Actors)
	{
		AAxLevelTransform* Transform = Cast<AAxLevelTransform>(Actor);
		if (!Transform)
		{
			continue;
		}
		for (const FString& Pattern : Transform->LevelNamePatterns)
		{
			if (LevelName.Find(*Pattern, ESearchCase::IgnoreCase, ESearchDir::FromStart, -1) == INDEX_NONE)
			{
				continue;
			}
			for (const FAppliedLevel& Applied : Transform->AppliedLevels)
			{
				if (Applied.LevelStreaming == LevelStreaming)
				{
					return;
				}
			}
			FAppliedLevel& Entry = Transform->AppliedLevels.AddDefaulted_GetRef();
			Entry.LevelStreaming = LevelStreaming;
			Entry.Unused = 0;
			Transform->ApplyTo(Entry);
			return;
		}
	}
}

void AAxLevelTransform::ApplyTo(FAppliedLevel& Entry)
{
	if (RootComponent)
	{
		RootComponent->UpdateComponentToWorld();
	}
	if (GetWorld()->IsGameWorld() && !Entry.LevelStreaming->GetLoadedLevel()->bAlreadyMovedActors)
	{
		Entry.LevelStreaming->LevelTransform = RootComponent ? RootComponent->GetComponentTransform() : FTransform::Identity;
	}
}
