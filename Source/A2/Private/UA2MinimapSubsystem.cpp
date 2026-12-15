// @reconstructed (CL 31419)
#include "UA2MinimapSubsystem.h"
#include "UAxMassEntitySystem.h"
#include "MassProcessor.h"
#include "UA2MassLocalPlayerProcessor.h"
#include "UA2MassMinimapProcessor.h"
#include "Engine/World.h"

// slot 88, 0x1454426a0. Clients and standalone only: a second UA2MassLocalPlayerProcessor (0x145424420, outer = this) and the minimap
// processor go on the AxMass post-physics list (+0x50). No Super call in shipping.
void UA2MinimapSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	UAxMassEntitySystem* AAMass = UWorld::GetSubsystem<UAxMassEntitySystem>(GetWorld()); // 0x14521af80
	if ((GetWorld() && GetWorld()->GetNetMode() == NM_Client) || (GetWorld() && GetWorld()->GetNetMode() == NM_Standalone))
	{
		AAMass->PostPhysicsProcessors.Add(NewObject<UA2MassLocalPlayerProcessor>(this)); // 0x145424420
		AAMass->PostPhysicsProcessors.Add(NewObject<UA2MassMinimapProcessor>(this));
	}
}

// slot 89, 0x14543cae0 (the same folded body as UA2PlayerEntitySubsystem::Deinitialize: 0x14544c440 on both lists). No Super call.
void UA2MinimapSubsystem::Deinitialize()
{
	if (UAxMassEntitySystem* AAMass = UWorld::GetSubsystem<UAxMassEntitySystem>(GetWorld()))
	{
		for (TArray<TObjectPtr<UMassProcessor>>* Processors : { &AAMass->PrePhysicsProcessors, &AAMass->PostPhysicsProcessors })
		{
			for (int32 Index = Processors->Num() - 1; Index >= 0; --Index)
			{
				UMassProcessor* Processor = (*Processors)[Index];
				if (Processor && Processor->GetOuter() == this)
				{
					Processors->RemoveAt(Index);
				}
			}
		}
	}
}
