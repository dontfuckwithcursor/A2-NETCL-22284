// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x14539a920): cited-game function CHANGED since CL 22284 (0x145341b40); re-reconstruct from the 31419 binary
// NOTE: done: ctor, BeginPlay (all of it). mc helper #2, offline capstone.
// NOTE: InternalConstructor 0x14539a500 -> ctor 0x14542e0c0 (default ctor). Primary vtable 0x14862faa0 (227 slots) vs AActor
// NOTE: 0x147cc0cc8 differs only in slot 0 (compiler dtor 0x14539a920) and 114 BeginPlay = 0x14302f0a0 (shared ICF body: tail-jump
// NOTE: to AActor::BeginPlay 0x1434e8890, i.e. Super-only). No interfaces, no UFUNCTIONs, no tick settings.
// NOTE: Ctor: 3x CreateDefaultSubobject<UStaticMeshComponent> with ANSI names (FName ctor 0x141149d20), SetRootComponent 0x143510cc0,
// NOTE: SetupAttachment 0x1437e2330 (socket NAME_None) of both buttons to TerminalMesh (re-read from +0x298).
// NOTE: Not found in any cooked map/BP (grep of Extracted), so there are no CDO deltas to compare.
#include "ATackleballMatchmakingTerminal.h"
#include "Components/StaticMeshComponent.h"

// 0x14542e0c0
ATackleballMatchmakingTerminal::ATackleballMatchmakingTerminal()
{
	TerminalMesh = CreateDefaultSubobject<UStaticMeshComponent>("TerminalMesh");
	SetRootComponent(TerminalMesh);

	JoinQueueButton = CreateDefaultSubobject<UStaticMeshComponent>("JoinQueueButton");
	JoinQueueButton->SetupAttachment(TerminalMesh);

	LeaveQueueButton = CreateDefaultSubobject<UStaticMeshComponent>("LeaveQueueButton");
	LeaveQueueButton->SetupAttachment(TerminalMesh);
}

// slot 114, 0x14302f0a0
void ATackleballMatchmakingTerminal::BeginPlay()
{
	Super::BeginPlay();
}

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(ATackleballMatchmakingTerminal, TerminalMesh) == 0x2A0, "ATackleballMatchmakingTerminal::TerminalMesh +0x2A0");
static_assert(STRUCT_OFFSET(ATackleballMatchmakingTerminal, JoinQueueButton) == 0x2A8, "ATackleballMatchmakingTerminal::JoinQueueButton +0x2A8");
static_assert(STRUCT_OFFSET(ATackleballMatchmakingTerminal, LeaveQueueButton) == 0x2B0, "ATackleballMatchmakingTerminal::LeaveQueueButton +0x2B0");
static_assert(sizeof(ATackleballMatchmakingTerminal) == 0x2B8, "ATackleballMatchmakingTerminal size 0x2B8");
#endif
