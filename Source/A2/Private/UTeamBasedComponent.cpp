// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1446b9ff0): cited-game function CHANGED since CL 22284 (0x14463fe20); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144720980): cited-game function CHANGED since CL 22284 (0x14469bab0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14477d6c0): cited-game function CHANGED since CL 22284 (0x1446cb640); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447534f0): cited-game function CHANGED since CL 22284 (0x1446e4b00); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144767990): cited-game function CHANGED since CL 22284 (0x1446e56d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14537f290); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453929e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14539f110); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453a4110); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453a8130); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453add30); re-reconstruct from the 31419 binary
// NOTE: (mc helper #15) all own code real: ctor 0x14542fe70, EndPlay 0x1453f7f40 (plain Super tail call), ULuauBehavior game-virtual overrides
// NOTE:   195 0x1453add30[22284], 199 0x1453929e0[22284] (+ lambda: delegate instance vtable 0x148557178[22284], Execute 0x14539f110[22284] -> 0x14537f290[22284]),
// NOTE:   202 0x1453a4110[22284] (jmp to ULuauBehavior 0x1447534f0 = Super), 203 0x1453a8130[22284], helper UpdateTeamColors 0x145441670.
// NOTE: dtor 0x14539adc0 is implicit (frees TeamColorsChanged's invocation list, then ULuauBehavior's dtor 0x144720980).
// NOTE: Findings: the net var "default__teamID" (FNetworkedNumber, default -1) is read from ServerDataRef (+0x2D0) in slot 195. Team colors come from
// NOTE:   ModuleSlot->TicketManager->TeamColors (slot 195) and ModuleSlot->ModuleState->OnTeamColorsChanged (slot 199). For TeamID 1 the
// NOTE:   broadcast swaps the colors (Secondary, Primary); TeamID <= 0 uses TeamColors[0] in order.
#include "UTeamBasedComponent.h"
#include "AModuleSlot.h"
#include "ATicketManager.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"
#include "UModuleState.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(ULuauBehavior) == 0x450, "ULuauBehavior shipping size 0x450");
static_assert(STRUCT_OFFSET(UTeamBasedComponent, TeamColorsChanged) == 0x450, "shipping 0x450");
static_assert(STRUCT_OFFSET(UTeamBasedComponent, TeamID) == 0x460, "shipping 0x460");
static_assert(sizeof(UTeamBasedComponent) == 0x470, "UTeamBasedComponent shipping size 0x470");
#endif

// 0x14542fe70: ULuauBehavior() 0x144748860, TeamID = -1, TeamColorsChanged zeroed (default), ComponentName (+0x360) = FString(ANSI) move-assigned.
UTeamBasedComponent::UTeamBasedComponent()
{
	TeamID = -1;
	ComponentName = FString("teamBasedComponent");
}

// slot 119, 0x1453f7f40: jmp ULuauBehavior::EndPlay.
void UTeamBasedComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}

// slot 196, 0x1453add30[22284] (no Super call).
void UTeamBasedComponent::LuauSlot196_OnGameDataChanged()
{
	float NewTeamID;
	{
		// 0x1446b9ff0 on ServerDataRef (+0x2D0), bSkipCache = false. The value is read without an IsSet check, through the node's record (inlined:
		// pool 0 -> StoreData +0x1B0, else +0x198; record +0x08 = node; FNetworkedNumber +0x38). The optional is destroyed before the compare.
		TOptional<FNetVarRef> Ref = ServerDataRef.FindLeaf(FName("default__teamID"), false);
		const FNetVarId& Id = Ref.GetValue().Id;
		NewTeamID = static_cast<FNetworkedNumber*>((Id.Local.PoolSelect == 0 ? Id.StoreData->Records0 : Id.StoreData->Records1).GetData()[Id.Local.Index]->Node)->Value;
	}
	if ((float)TeamID != NewTeamID)
	{
		TeamID = (int32)NewTeamID;
		if (ModuleSlot != nullptr)
		{
			if (ModuleSlot->TicketManager != nullptr)
			{
				UpdateTeamColors(ModuleSlot->TicketManager->TeamColors); // copied into the by-value parameter (0x141c164d0 + memcpy 28 * Num)
			}
		}
	}
}

// slot 200, 0x1453929e0[22284]
void UTeamBasedComponent::LuauSlot200_BindGameData()
{
	Super::LuauSlot200_BindGameData(); // 0x14477d6c0
	// ModuleSlot (+0x448) -> ModuleState (+0x300) -> OnTeamColorsChanged (+0x6B8), no null checks. Inlined TMulticastDelegate::Add of a lambda
	// delegate (0x20-byte instance: vtable 0x148557178[22284], handle +0x10, captured this +0x18); the handle is discarded.
	ModuleSlot->ModuleState->OnTeamColorsChanged.AddLambda([this](const TArray<FTeamColor>& TeamColors)
	{
		UpdateTeamColors(TeamColors); // 0x14537f290[22284]: copies the array, then calls 0x145441670
	});
}

// slot 203, 0x1453a4110[22284]: jmp ULuauBehavior 0x1447534f0.
void UTeamBasedComponent::LuauSlot203_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties)
{
	Super::LuauSlot203_ApplyDefaults(Defaults, Properties);
}

// slot 204, 0x1453a8130[22284]
void UTeamBasedComponent::LuauSlot204_BuildDefaults(FNetworkedObject* Defaults)
{
	Super::LuauSlot204_BuildDefaults(Defaults); // 0x144767990
	// Malloc 0x48 (null-checked new) with the FNetworkedNumber ctor inlined (0x1446c56f0 type 3, vtable 0x1480dfe50, +0x3C = 0, +0x38 = -1.0f, isnan).
	FNetworkedNumber* Node = new FNetworkedNumber(FName("default__teamID"), -1.0f);
	NetVarTrackNumberAllocation(Node); // 0x1446c1980
	const int32 Index = Defaults->Children.Add(FNetVarNodePtr(Node)); // +0x88
	Defaults->ChildIndices.Add(Node->Name, Index); // +0x38, 0x141042150
}

// 0x145441670. TeamID <= 0: Broadcast(TeamColors[0].Primary, TeamColors[0].Secondary) if Num() > 0. TeamID == 1: Broadcast(TeamColors[1].Secondary,
// TeamColors[1].Primary) if Num() > 1 (index computed from TeamID, 0x145441722). FLinearColor(FColor) inlined (sRGB table 0x1495cbde0, A / 255).
// Broadcast = 0x14539ae40 (ProcessMulticastDelegate 0x141364a70).
void UTeamBasedComponent::UpdateTeamColors(TArray<FTeamColor> TeamColors)
{
	if (TeamID <= 0)
	{
		if (TeamColors.Num() > 0)
		{
			TeamColorsChanged.Broadcast(FLinearColor(TeamColors[0].Primary), FLinearColor(TeamColors[0].Secondary));
		}
	}
	else if (TeamID == 1)
	{
		if (TeamColors.Num() > TeamID)
		{
			TeamColorsChanged.Broadcast(FLinearColor(TeamColors[TeamID].Secondary), FLinearColor(TeamColors[TeamID].Primary));
		}
	}
}
