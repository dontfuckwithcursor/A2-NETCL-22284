// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14533d3b0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453ed5b0): owned function CHANGED since CL 22284 (0x145364360); re-reconstruct from the 31419 binary
// TODO(ida31419 0x141515f30): cited-game function CHANGED since CL 22284 (0x14536f0a0); re-reconstruct from the 31419 binary
// NOTE: Exec thunk 0x145397cb0 calls RequestServerTravel_Validate (vtable +0x4A8) then _Implementation (vtable +0x4B0);
// NOTE:   on failure it reports "RequestServerTravel_Validate" (RPC validation failure). Vtable 0x148625de0: slot 149 / 150.
// NOTE: BeginPlay 0x1453ed5b0 binds ALevelSwitcher::OnLevelSwitchRequested (global 0x1496fa100) to a this-capturing lambda that calls the
// NOTE:   RequestServerTravel RPC; EndPlay 0x1453f7fe0 (vtable slot 119) removes it. Handle at +0xA8.
#include "UServerSwitcherComponent.h"
#include "Engine/World.h"
#include "ALevelSwitcher.h"

// native thunk 0x145397cb0 (vtable slot 150, 0x1454139c0)
void UServerSwitcherComponent::RequestServerTravel_Implementation(const FString& map)
{
	// WorldPrivate (+0xA0) or GetWorld() 0x14370bda0, then UWorld::ServerTravel 0x144037ba0(map, false, false).
	GetWorld()->ServerTravel(map, false, false);
}

// vtable slot 149: the shared `mov al,1; ret` 0x140b9c1f0
bool UServerSwitcherComponent::RequestServerTravel_Validate(const FString& map)
{
	return true;
}

// slot 118, 0x1453ed5b0
void UServerSwitcherComponent::BeginPlay()
{
	Super::BeginPlay(); // 0x1436f9ba0
	// Lambda instance vtable 0x148659ab8 (Execute slot 0x141515f30 -> the RequestServerTravel RPC stub 0x14533d3b0[22284]), capturing this.
	// Shipping only adds it when the new instance reports IsSafeToExecute, which a raw lambda always does.
	LevelSwitchRequestedHandle = ALevelSwitcher::OnLevelSwitchRequested.AddLambda([this](const FString& Map)
	{
		RequestServerTravel(Map);
	});
}

// slot 119, 0x1453f7fe0
void UServerSwitcherComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason); // 0x143705b30
	if (LevelSwitchRequestedHandle.IsValid()) // +0xA8
	{
		ALevelSwitcher::OnLevelSwitchRequested.Remove(LevelSwitchRequestedHandle); // 0x142fed760[22284]
	}
}
