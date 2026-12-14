#include "UAxMothershipTransactionComponent.h"
#include "A2Log.h"
#include "GameFramework/Pawn.h"

// shipping global 0x149d7c188, static initializer 0x140f18a20 (file-static category)
DEFINE_LOG_CATEGORY_STATIC(LogAxMothershipTransactionComponent, Log, All);

// native thunk 0x143cabc60
void UAxMothershipTransactionComponent::Server_GrantFeaturedCosmetic_Implementation(const APawn* TargetPlayer)
{

	// impl 0x1454d4450 (CL 31419): an inlined owning-pawn check, then only logging (both messages are copied from other classes)
	APawn* OwningPawn = Cast<APawn>(GetOwner()); // +0x98
	if (OwningPawn != nullptr && IsValid(OwningPawn))
	{
		UE_LOG(LogA2Moderation, Error, TEXT("UA2ModerationSubsystem::KickPlayerServer: Not running on the server.")); // record 0x148670108 (:33)
	}
	else
	{
		UE_LOG(LogAxMothershipTransactionComponent, Error, TEXT("UA2PlayerModerationComponent::GetOwningPawn: Owner is not a valid Pawn")); // record 0x1486701c0 (:131)
	}
}

