// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x14475c9f0): cited-game function CHANGED since CL 22284 (0x1446d9fc0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14475e3a0): cited-game function CHANGED since CL 22284 (0x1446dbec0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144760130): cited-game function CHANGED since CL 22284 (0x1446ddab0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144760a00): cited-game function CHANGED since CL 22284 (0x1446de740); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447617b0): cited-game function CHANGED since CL 22284 (0x1446df260); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447619a0): cited-game function CHANGED since CL 22284 (0x1446df470); re-reconstruct from the 31419 binary
// NOTE: done: all 8 UFUNCTIONs. Set{Bool,Number,String}ConfigVariable are empty in shipping (readonly external API; the impls only
// NOTE:   destroy their by-value args). Get*ConfigVariable forward to UModuleState native accessors (stubs, see UModuleState.cpp).
// NOTE: left: GetTeamRoundsWon/GetTeamScore native team-value table snapshot (same helpers as UModuleState::GetScore).
// NOTE: finding: unlike UModuleState::GetScore these use Find (no insert) and return the float value, 0 if missing or no ModuleState.
#include "UModuleStateExternalLuaAPI.h"
#include "ULoadedGameMode.h"
#include "UModuleState.h"

// native thunk 0x14472b490
// impl 0x14475c9f0
bool UModuleStateExternalLuaAPI::GetBoolConfigVariable(const FString& VariableName)
{
	return TargetGamemode->ModuleState.Get()->GetBoolConfigVariable(VariableName);
}

// native thunk 0x14472b6b0
// impl 0x144760130
float UModuleStateExternalLuaAPI::GetNumberConfigVariable(const FString& VariableName)
{
	return TargetGamemode->ModuleState.Get()->GetNumberConfigVariable(VariableName);
}

// native thunk 0x14472b8b0
// impl 0x144760a00
FString UModuleStateExternalLuaAPI::GetStringConfigVariable(const FString& VariableName)
{
	return TargetGamemode->ModuleState.Get()->GetStringConfigVariable(VariableName);
}

// native thunk 0x14472bbb0
// impl 0x1447617b0
float UModuleStateExternalLuaAPI::GetTeamRoundsWon(int32 TeamNum)
{
	if (TargetGamemode == nullptr || !TargetGamemode->ModuleState.IsValid())
	{
		return 0.0f;
	}
	TMap<FName, float> TeamValues = UModuleState::ReadTeamValues(TargetGamemode->ModuleState.Get()->RoundsWatcher.Get()); // +0x248, as GetRoundsWon
	const float* Value = TeamValues.Find(FName(*FString::FromInt(TeamNum)));
	return Value ? *Value : 0.0f;
}

// native thunk 0x14472bc50
// impl 0x1447619a0
float UModuleStateExternalLuaAPI::GetTeamScore(float TeamNum)
{
	if (TargetGamemode == nullptr || !TargetGamemode->ModuleState.IsValid())
	{
		return 0.0f;
	}
	TMap<FName, float> TeamValues = UModuleState::ReadTeamValues(TargetGamemode->ModuleState.Get()->ScoresWatcher.Get()); // +0x240, as GetScore
	const float* Value = TeamValues.Find(FName(*FString::FromInt((int32)TeamNum)));
	return Value ? *Value : 0.0f;
}

// native thunk 0x14472be00 (impl 0x1413a31c0: empty)
void UModuleStateExternalLuaAPI::SetBoolConfigVariable(const FString& VariableName, bool Value)
{
}

// native thunk 0x14472c0f0 (impl 0x1413a31c0: empty, shared with SetBoolConfigVariable)
void UModuleStateExternalLuaAPI::SetNumberConfigVariable(const FString& VariableName, float Value)
{
}

// native thunk 0x14472c4f0 (impl 0x14477ca80: empty)
void UModuleStateExternalLuaAPI::SetStringConfigVariable(const FString& VariableName, const FString& Value)
{
}
