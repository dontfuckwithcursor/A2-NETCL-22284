// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 4 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=offsets).
// NOTE: done: GetLifetimeReplicatedProps (0x1453fa530, TargetPlayer) and PossessedBy (0x14540d260, a tail call to APawn::PossessedBy).
// NOTE: The InternalConstructor (0x145320dd0) only zeroes the non-reflected bool at +0x328 (bUnknown328).
// NOTE: OnTick/WantAddLoadingStage are BlueprintImplementableEvents, called from elsewhere (not from this class's vtable).
#include "A2LoadingPlayer.h"
#include "Net/UnrealNetwork.h"

void A2LoadingPlayer::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(A2LoadingPlayer, TargetPlayer);
}

void A2LoadingPlayer::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
}
