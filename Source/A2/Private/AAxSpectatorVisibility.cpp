#include "AAxSpectatorVisibility.h"
#include "Engine/Level.h"

// ctor 0x14551f130
AAxSpectatorVisibility::AAxSpectatorVisibility()
{
	PrimaryActorTick.bCanEverTick = false;          // +0x3A &= 0xF9
	PrimaryActorTick.bStartWithTickEnabled = false;
	bEditorTestMode = false;                        // +0x2A0
}

// slot 114, shipping 0x145525710: every actor of this actor's level (spectator-only content) is hidden and loses collision.
void AAxSpectatorVisibility::BeginPlay()
{
	Super::BeginPlay(); // 0x1434e8890
	if (ULevel* Level = GetLevel()) // 0x1434fa140
	{
		for (AActor* Actor : Level->Actors) // +0xA0
		{
			if (Actor != nullptr)
			{
				Actor->SetActorHiddenInGame(true); // vtable +0x360
				Actor->SetActorEnableCollision(false); // 0x14350c900
			}
		}
	}
}

