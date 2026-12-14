// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x14532d880): owned function CHANGED since CL 22284 (0x1452f5ba0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1452f5c30); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14532ec30): owned function CHANGED since CL 22284 (0x1452f5e70); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14532ec70): owned function CHANGED since CL 22284 (0x1452f5eb0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1452f5f10); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1452f70a0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14555cae0): owned function CHANGED since CL 22284 (0x145495b10); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1454a5130); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1454aee00); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454b5fc0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14520e310): owned function CHANGED since CL 22284 (0x1454ba1e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1454badb0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1454c0d80); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c7e60); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: all UFUNCTIONs done. ctor (0x14555cae0) only default-initialises members: TeamIndex/TeamSlotIndex = -1 (in-class), native
// NOTE:   multicast delegates at +0x350 (OnPlayerNameChanged, broadcast by OnRep_PlayerName) and +0x368 (OnPlayerStateUpdated).
// NOTE: setters use the COMPARE_ASSIGN pattern (no push-model dirty call in shipping, so push model is compiled out).
// NOTE: the three NotifyReplicated* exec thunks share one folded body: broadcast the static and the per-instance delegate.
#include "AAxPlayerState.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"

AAxPlayerState::FOnAxPlayerStateUpdated AAxPlayerState::OnAnyPlayerStateUpdated;

// vtable slot 62, shipping 0x1454aee00[22284]
void AAxPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AAxPlayerState, TeamIndex);
	DOREPLIFETIME(AAxPlayerState, TeamSlotIndex);
	DOREPLIFETIME(AAxPlayerState, PresenceString);
	DOREPLIFETIME(AAxPlayerState, District);
	DOREPLIFETIME(AAxPlayerState, NameDecoration);
}

// native thunk 0x14532e8c0
void AAxPlayerState::DoSetPlayerNameDecoration(const FString& InNameDecoration, EA2NameTagDecoration DecorationType)
{

	// impl 0x14556a1a0
	if ((int32)DecorationType < NameDecoration.Num()) // +0x3D8
	{
		NameDecoration[(int32)DecorationType] = InNameDecoration;
		MARK_PROPERTY_DIRTY_FROM_NAME(AAxPlayerState, NameDecoration, this); // rep index 25
		OnDecoratedPlayerNameChanged.Broadcast(GetDecoratedPlayerName());
		OnAnyPlayerStateUpdated.Broadcast(this);
		OnPlayerStateUpdated.Broadcast(this);
	}
}

// native thunk 0x14532e9a0
// impl 0x14556ca30: GetPlayerName (0x143d69880), then NameDecoration[0] and [1] appended when present (0x140fd13c0).
FString AAxPlayerState::GetDecoratedPlayerName() const
{
	FString Name = GetPlayerName();
	if (NameDecoration.Num() > 0)
	{
		Name += NameDecoration[0];
	}
	if (NameDecoration.Num() > 1)
	{
		Name += NameDecoration[1];
	}
	return Name;
}

// native thunk 0x14532ea20
uint8 AAxPlayerState::GetDistrict() const
{

	// impl 0x1434190c0
	return District;
}

// native thunk 0x14532eb50
FString AAxPlayerState::GetPlayerNameDecoration(EA2NameTagDecoration DecorationType) const
{

	// impl 0x14556fb50
	FString Decoration(TEXT(""));
	if ((int32)DecorationType < NameDecoration.Num()) // +0x3D8
	{
		Decoration = NameDecoration[(int32)DecorationType];
	}
	return Decoration;
}

// native thunk 0x14532ec30
FString AAxPlayerState::GetPresenceString() const
{
	return PresenceString;
}

// native thunk 0x14532ec70
int32 AAxPlayerState::GetTeamIndex() const
{
	return TeamIndex;
}

// native thunk 0x14532eca0
int32 AAxPlayerState::GetTeamSlotIndex() const
{
	return TeamSlotIndex;
}

// native thunk 0x14532ef70
void AAxPlayerState::NotifyReplicatedDistrict()
{

	// impl 0x145572950
	OnAnyPlayerStateUpdated.Broadcast(this); // 0x1496fa750
	OnPlayerStateUpdated.Broadcast(this);    // +0x388
}

// native thunk 0x14532ef70
void AAxPlayerState::NotifyReplicatedPresenceString()
{
	// impl 0x1454b5fc0[22284] (shared by all three OnRep handlers)
	OnAnyPlayerStateUpdated.Broadcast(this);
	OnPlayerStateUpdated.Broadcast(this);
}

// native thunk 0x14532ef70
void AAxPlayerState::NotifyReplicatedTeamIndex()
{
	// impl 0x1454b5fc0[22284] (shared by all three OnRep handlers)
	OnAnyPlayerStateUpdated.Broadcast(this);
	OnPlayerStateUpdated.Broadcast(this);
}

// native thunk 0x14532ef70
void AAxPlayerState::NotifyReplicatedTeamSlotIndex()
{
	// impl 0x1454b5fc0[22284] (shared by all three OnRep handlers)
	OnAnyPlayerStateUpdated.Broadcast(this);
	OnPlayerStateUpdated.Broadcast(this);
}

// native thunk 0x14532f370
void AAxPlayerState::OnRep_NameDecoration()
{

	// impl 0x145577d60
	OnDecoratedPlayerNameChanged.Broadcast(GetDecoratedPlayerName()); // +0x370, 0x14556ca30
	OnAnyPlayerStateUpdated.Broadcast(this);
	OnPlayerStateUpdated.Broadcast(this);
}

// native thunk 0x14532f6b0
// TODO(ida31419 stub): impl = vslot 254 0x14557ee10. Needs AVRPlayerController (permission 0x2D, global) and UAxAuthSubsystem checks,
// the anonymous-name generator 0x14556bd90 (seeded) and the controller refresh 0x1455d60a0, none reconstructed yet. Server RPC behind the
// station dashboard permission; not reached in offline PIE.
void AAxPlayerState::Server_SetAnonymousMode_Implementation(const bool bSetAnonymousModeEnabled, const int32 RandomSeed)
{
}

// native thunk 0x14532f780
void AAxPlayerState::Server_SetDistrict_Implementation(const uint8 NewDistrict)
{

	// impl 0x14557eff0
	if (District != NewDistrict) // +0x3B8
	{
		District = NewDistrict;
		MARK_PROPERTY_DIRTY_FROM_NAME(AAxPlayerState, District, this); // 0x141e31d10, rep index 24
	}
}

// native thunk 0x14532f880
void AAxPlayerState::Server_SetPlayerNameDecoration_Implementation(const FString& InNameDecoration, EA2NameTagDecoration DecorationType)
{

	// impl 0x140faaeb0: an empty (ICF-shared) body in CL 31419; the decoration is applied by SetPlayerNameDecoration
}

bool AAxPlayerState::Server_SetPlayerNameDecoration_Validate(const FString& InNameDecoration, EA2NameTagDecoration DecorationType)
{
	return true;
}

// native thunk 0x14532f990
void AAxPlayerState::Server_SetPresenceString_Implementation(const FString& NewPresenceString)
{

	// impl 0x14557f020: spectators get a "Spectator - " prefix
	if (IsSpectator()) // +0x2AA bit 1
	{
		PresenceString = FString(TEXT("Spectator - ")) + NewPresenceString; // +0x3A8
	}
	else
	{
		PresenceString = NewPresenceString;
	}
	MARK_PROPERTY_DIRTY_FROM_NAME(AAxPlayerState, PresenceString, this); // 0x141e31d10, rep index 23
}

// native thunk 0x14532fe10
void AAxPlayerState::SetPlatformPlayerName(const FString& NewPlatformPlayerName)
{

	// impl 0x1455846f0
	PlatformPlayerName = NewPlatformPlayerName; // +0x3E8
	if (!bAnonymousModeEnabled) // +0x3D0
	{
		SetPlayerName(NewPlatformPlayerName); // vtable +0x760
		OnPlayerNameChanged.Broadcast(NewPlatformPlayerName); // +0x358
		OnDecoratedPlayerNameChanged.Broadcast(GetDecoratedPlayerName());
		OnAnyPlayerStateUpdated.Broadcast(this);
		OnPlayerStateUpdated.Broadcast(this);
	}
}

// native thunk 0x14532feb0
void AAxPlayerState::SetPlayerNameDecoration(const FString& InNameDecoration, EA2NameTagDecoration DecorationType)
{

	// impl 0x145584790: the server RPC (0x14532d6e0), then the local apply
	Server_SetPlayerNameDecoration(InNameDecoration, DecorationType);
	DoSetPlayerNameDecoration(InNameDecoration, DecorationType);
}

// native thunk 0x145330020
void AAxPlayerState::SetTeamIndex(int32 NewTeamIndex)
{
	COMPARE_ASSIGN_AND_MARK_PROPERTY_DIRTY(AAxPlayerState, TeamIndex, NewTeamIndex, this);
}

// native thunk 0x1453300b0
void AAxPlayerState::SetTeamSlotIndex(int32 NewTeamSlotIndex)
{
	COMPARE_ASSIGN_AND_MARK_PROPERTY_DIRTY(AAxPlayerState, TeamSlotIndex, NewTeamSlotIndex, this);
}


// slot 214, 0x1454c0d80[22284]: APlayerState::Reset (0x143d7b410), then TeamIndex / TeamSlotIndex = -1 (one qword store).
void AAxPlayerState::Reset()
{
	Super::Reset();
	TeamIndex = -1;
	TeamSlotIndex = -1;
}

// slot 228, 0x14520e310: APlayerState::OnRep_PlayerName (0x143d76360), then the name listeners (+0x350) get GetPlayerName(), then the
// static and per-instance update notifications.
void AAxPlayerState::OnRep_PlayerName()
{
	Super::OnRep_PlayerName();
	OnPlayerNameChanged.Broadcast(GetPlayerName());
	OnAnyPlayerStateUpdated.Broadcast(this);
	OnPlayerStateUpdated.Broadcast(this);
}

// slot 248, 0x1454badb0[22284]: APlayerState::OverrideWith (0x143d76470); from another AAxPlayerState the team indices and the presence
// string are taken over.
void AAxPlayerState::OverrideWith(APlayerState* PlayerState)
{
	Super::OverrideWith(PlayerState);
	if (AAxPlayerState* Other = Cast<AAxPlayerState>(PlayerState))
	{
		TeamIndex = Other->TeamIndex;
		TeamSlotIndex = Other->TeamSlotIndex;
		PresenceString = Other->PresenceString;
	}
}

// slot 249, 0x1454a5130[22284]: APlayerState::CopyProperties (0x143d59820); the team indices are copied into another AAxPlayerState.
void AAxPlayerState::CopyProperties(APlayerState* PlayerState)
{
	Super::CopyProperties(PlayerState);
	if (AAxPlayerState* Other = Cast<AAxPlayerState>(PlayerState))
	{
		Other->TeamIndex = TeamIndex;
		Other->TeamSlotIndex = TeamSlotIndex;
	}
}
