// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453036d0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453e0030): owned function CHANGED since CL 22284 (0x1453893b0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453bdc80); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453bdd30); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done: ctor 0x1453e0030, Server_ClientLeaving_Implementation (slot 227, 0x1453bdc80[22284]),
// NOTE:   Server_ClientRequestingTicket_Implementation (slot 228, 0x1453bdd30[22284]).
// NOTE: Both RPCs reach the ticket manager through ObjectPrefabComp->Gamemode->AttachedSlot->TicketManager, not the
// NOTE:   TicketManager UPROPERTY (+0x2E8); that is what the binary does.
#include "AArenaSignUpActor.h"
#include "AModuleSlot.h"
#include "ATicketManager.h"
#include "AVRPawn.h"
#include "UArenaSignUpComponent.h"
#include "UAxTextRenderComponent.h"
#include "ULoadedGameMode.h"
#include "UPrefabComponent.h"

AArenaSignUpActor::AArenaSignUpActor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	ObjectPrefabComp = CreateDefaultSubobject<UPrefabComponent>(TEXT("ObjectPrefabComponent"));
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("SphereComp"))); // CL 31419 0x1453e0030: new native root, 0x143510cc0

	ArenaSignUpComponent = CreateDefaultSubobject<UArenaSignUpComponent>(TEXT("ArenaSignUpComponent"));
	ArenaSignUpComponent->SetupAttachment(RootComponent);

	DisplayText = CreateDefaultSubobject<UAxTextRenderComponent>(TEXT("DisplayText"));
	DisplayText->SetMobility(EComponentMobility::Movable);
	DisplayText->SetupAttachment(RootComponent);
}
// native thunk 0x143936e10, slot 227 0x1453bdc80[22284]
void AArenaSignUpActor::Server_ClientLeaving_Implementation(AVRPawn* Pawn)
{
	if (GetWorld() && GetWorld()->GetNetMode() == NM_Client)
	{
		return;
	}
	if (ObjectPrefabComp && ObjectPrefabComp->Gamemode && ObjectPrefabComp->Gamemode->AttachedSlot)
	{
		ATicketManager* Manager = ObjectPrefabComp->Gamemode->AttachedSlot->TicketManager;
		Manager->HandleClearTeam(Pawn, true, false, false, true);
	}
}

// native thunk 0x145353390
// native thunk 0x1453036d0[22284], slot 228 0x1453bdd30[22284]
void AArenaSignUpActor::Server_ClientRequestingTicket_Implementation(AVRPawn* Pawn)
{
	if (GetWorld() && GetWorld()->GetNetMode() == NM_Client)
	{
		return;
	}
	if (ObjectPrefabComp && ObjectPrefabComp->Gamemode && ObjectPrefabComp->Gamemode->AttachedSlot)
	{
		ATicketManager* Manager = ObjectPrefabComp->Gamemode->AttachedSlot->TicketManager;
		Manager->GiveTicket(Pawn, false);
	}
}



