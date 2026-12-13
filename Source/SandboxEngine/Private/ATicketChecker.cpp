// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: done: BeginPlay. Ctor 0x1447a2720 is a default ctor that only initializes the native ILuauPlugin/ImGui bookkeeping
// NOTE:   (plugin name "ticketChecker" at +0x2C8, native containers +0x2D8..+0x330), not modeled; no ctor declared.
#include "ATicketChecker.h"
#include "UPrefabComponent.h"

// slot 114, 0x1447afca0
void ATicketChecker::BeginPlay()
{
	Super::BeginPlay();
	objectPrefabComponent = FindComponentByClass<UPrefabComponent>();
}
