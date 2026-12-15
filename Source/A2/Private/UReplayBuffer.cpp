// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145371030); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453d73a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145427ef0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454e58c0): cited-game function CHANGED since CL 22284 (0x145454e60); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145455230); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145455300); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145457960); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454f6de0): cited-game function CHANGED since CL 22284 (0x145465770); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454f6e90): cited-game function CHANGED since CL 22284 (0x145465af0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454f7390): cited-game function CHANGED since CL 22284 (0x145466000); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454fac70): cited-game function CHANGED since CL 22284 (0x14546c0f0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14546d5e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145473160); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145477ca0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145477fc0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145478020); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145509360): cited-game function CHANGED since CL 22284 (0x14547abb0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14547ec30); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145482f80); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145483550); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1455112d0): cited-game function CHANGED since CL 22284 (0x1454837b0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145511330): cited-game function CHANGED since CL 22284 (0x1454837f0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145483830); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1455114b0): cited-game function CHANGED since CL 22284 (0x145483950); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145483e50); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447d4940): cited-game function CHANGED since CL 22284 (0x145484e50); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145487560); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145488810); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: UReplayBuffer (bin1 #7, then bin1 #8). Original source Replays/ReplayBuffer.cpp; the frame format is Replays/ReplayFormat/FReplay*.cpp.
// NOTE: Done: all 11 UFUNCTIONs, GetFrameAtTimestamp 0x1454f6f30, TickPlayback 0x145488810[22284], CopyFrom 0x145464400[22284], DecodeFrameAtPosition 0x145505560, InterpolateFrames 0x1454fac70 (+ transform lerp 0x1454fb8e0).
// NOTE: Done: the frame archive format: FReplayFrame 0x1454e7aa0, FReplayGameState 0x145457960[22284], FReplayPlayer 0x145478020[22284], FReplaySpectator (inlined), FReplayBall 0x145477ca0[22284], FReplayTeamColor 0x145509360, cosmetic metadata 0x145477fc0[22284], FName helper 0x14550f540.
// NOTE: Done: layout +0x28 FileReader, +0x30 FileWriter (TUniquePtr), +0x78 MaxBufferSize, +0x80 MemoryReader, +0x128 MemoryWriter, +0x1D0, +0x1F0 FileName.
// NOTE: Done: InitInMemory 0x14547ec30[22284], RecordFrame 0x14551b6c0 (ring buffer), SaveToFile (inlined in 0x14550f330), FReplayBall/Player/Spectator default ctors (own members only).
// NOTE: Done (bin1 #9): FReplayTransform / FReplayTeamColor / FReplayCosmeticMaterialMetadata default ctors, FReplayTransform(FReplicatedTransformData) 0x145455300[22284],
// NOTE: FReplayTeamColor(FTeamColor) 0x145455230[22284], FReplayPlayer recording fills 0x1455114b0 / 0x145482f80[22284] / 0x145483830[22284].
// NOTE: Done: LoadFromFile 0x14546d5e0[22284] (+ decompression 0x1454f31b0 / 0x1454fa760, frame index 0x145473160[22284]), legacy v4-7 player colour 0x1454f3410,
// NOTE:   +0x200 = a plain FArchive (FArchiveState ctor 0x141131950 + FArchive vtable 0x1473fc388 inlined in the ctor 0x14538cbd0).
// NOTE: Finding: the shipping FTimespan::FromSeconds(float expr) math is done in float precision (/fp:fast), e.g. 0x1455112d0.
// NOTE: Finding: 0x14538cdd0 is FReplayFrame move-assignment (the IDA name "UReplayBuffer::GetCurrentFrameCopy" is wrong); 0x1454f6de0 is the real GetCurrentFrameCopy impl.
// NOTE: Shipping quirks kept: the memory decode path returns true even when the frame failed to parse; v1/v2 player data reads Root twice (Head never read);
// NOTE: frame element counts are written as uint8 (SetNum truncates to 255 when saving); the v4-7 legacy colour index is written uninitialized when saving.
#include "UReplayBuffer.h"
#include "A2ReplaySystemLog.h"
#include "HAL/FileManager.h"
#include "Misc/FileHelper.h"
#include "Misc/Compression.h"
#include "HAL/PlatformFileManager.h"
#include "UA2ReplaySystem.h"
#include "UA2GameInstance.h"
#include "Engine/DataTable.h"
#include "Engine/World.h"
#include "Kismet/KismetMathLibrary.h"

namespace
{
	// 0x1454f3410 (A2ReplaySystem.cpp:779): the FTeamColor of a legacy (v4-7) team colour index: row <Index> (0 -> 7) of the game
	// instance's cosmetic material metadata table (first row when that row is missing), else the "NoPreference" default with the index
	// as its logo index.
	FTeamColor GetLegacyReplayTeamColor(int32 LegacyIndex)
	{
		const int32 Index = LegacyIndex != 0 ? LegacyIndex : 7;
		UWorld* World = UA2ReplaySystem::Instance ? UA2ReplaySystem::Instance->GetWorld() : nullptr; // global 0x149d7c3e0, 0x143f71200
		UA2GameInstance* GameInstance = World ? Cast<UA2GameInstance>(World->GetGameInstance()) : nullptr; // 0x14543fa30 (world +0x1D8)
		UDataTable* Table = GameInstance ? GameInstance->CosmeticMaterialMetadataTable.Get() : nullptr; // +0x1E8
		if (Table == nullptr || Index < 0 || Index >= Table->GetRowNames().Num()) // 0x143856110
		{
			FTeamColor Result(FColor(0xFF61697F), FColor(0xFF050506), 0, FName("NoPreference"), NAME_None); // 0x14471f210
			Result.TeamLogoIndex = Index;
			return Result;
		}
		const FName RowName = Table->GetRowNames()[Index];
		const FA2CosmeticMaterialMetadata* Row = Table->FindRow<FA2CosmeticMaterialMetadata>(RowName, TEXT(""), false); // 0x145496e50
		if (Row == nullptr && Table->GetRowNames().Num() > 0)
		{
			UE_LOG(LogTemp, Warning, TEXT("Failed to load material metadata for %i. Using a default material."), Index); // :779, record 0x148678760
			Row = Table->FindRow<FA2CosmeticMaterialMetadata>(Table->GetRowNames()[0], TEXT(""), false);
		}
		FTeamColor Result(FColor(0xFF61697F), FColor(0xFF050506), 0, FName("NoPreference"), NAME_None);
		// NOTE: shipping dereferences Row unchecked here (empty table); the check avoids that crash.
		if (Row != nullptr)
		{
			Result.Primary = UKismetMathLibrary::Conv_LinearColorToColor(Row->MaskColor1);   // row +0x18
			Result.Secondary = UKismetMathLibrary::Conv_LinearColorToColor(Row->MaskColor2); // row +0x28
			Result.TeamLogoIndex = Row->TeamLogoIndex;                                      // row +0x68
		}
		Result.TeamRowId = RowName;
		return Result;
	}
}

// ---------------------------------------------------------------------------------------------------------------------
// Default ctors (declared in A2Types.h, Theo-approved). Seen inlined in the TArray::SetNum instantiations 0x145483550[22284] (balls),
// 0x1455111f0 (spectators) and as 0x1454e58c0 (players). Each ctor stores only its OWN members; the nested structs
// (FReplayTransform, FReplayTeamColor, FReplayCosmeticMaterialMetadata) have their own default ctors below (bin1 #9).
// Members shipping leaves uninitialized (Ball Velocity/Color1/Color2, Player Velocity/LocalClimbOffset/PartyId) keep the
// header's initializers (none / 0): the only deviation is defined values instead of garbage.
// ---------------------------------------------------------------------------------------------------------------------

// Inlined everywhere (e.g. 0x1454e58c0 +0x20/+0x40/+0x58, 0x145483550[22284] `v8[1] = 0x3FF0000000000000`): Position 0, Rotation (0,0,0,1).
// Immediate stores, not copies of FVector::ZeroVector / FQuat::Identity.
FReplayTransform::FReplayTransform()
	: Position(0.0, 0.0, 0.0)
	, Rotation(0.0, 0.0, 0.0, 1.0)
{
}

// 0x145455300[22284]: Position = Data.position, Rotation = Data.rotation.Quaternion() (0x1410a9780). Called by ADiscEntity's ball fill
// 0x145371030[22284]; inlined three times in FReplayPlayer::SetFromReplicatedData 0x1455114b0.
FReplayTransform::FReplayTransform(const FReplicatedTransformData& Data) // CL 31419 0x1454e5da0
	: Position(Data.position)
	, Rotation(Data.rotation.ToQuat()) // 0x145370bd0
{
}

// Inlined in 0x1454e58c0 (+0x140), 0x145455230[22284], 0x145482f80[22284]. TeamName is built from the ANSI literal 0x148035250[22284] "NoPreference"
// (FName::FName_Ansi 0x141149d20, FNAME_Add); TeamRowId is a qword 0 store (NAME_None).
FReplayTeamColor::FReplayTeamColor()
	: Primary(FColor(0xFF61697Fu))
	, Secondary(FColor(0xFF050506u))
	, TeamLogoIndex(0)
	, TeamName("NoPreference")
	, TeamRowId()
{
}

// 0x145455230[22284]: the default stores above, then a field-by-field copy of the FTeamColor (same layout, 0x1C bytes).
FReplayTeamColor::FReplayTeamColor(const FTeamColor& TeamColor)
	: FReplayTeamColor()
{
	Primary = TeamColor.Primary;
	Secondary = TeamColor.Secondary;
	TeamLogoIndex = TeamColor.TeamLogoIndex;
	TeamName = TeamColor.TeamName;
	TeamRowId = TeamColor.TeamRowId;
}

// Inlined in 0x1454e58c0 (+0x198..+0x1F7): the four colours from xmmword 0x147408c50 = (1,1,1,1), both UV offsets 0.
FReplayCosmeticMaterialMetadata::FReplayCosmeticMaterialMetadata()
	: BaseColor(1.f, 1.f, 1.f, 1.f)
	, MaskColor1(1.f, 1.f, 1.f, 1.f)
	, MaskColor2(1.f, 1.f, 1.f, 1.f)
	, MaskColor3(1.f, 1.f, 1.f, 1.f)
	, MaskAtlasUVOffsets(0.0, 0.0)
	, LogoAtlasUVOffsets(0.0, 0.0)
{
}

// 0x145483550[22284] (inlined element ctor): Arena -1, Type 0xFF, Size 1.0f, Index -1
FReplayBall::FReplayBall()
	: Arena(-1)
	, Type(0xFF)
	, Size(1.0f)
	, Index(-1)
	, Color1(FColor::White) // CL 31419 0x145511040: dword 0x147408cec (0xFFFFFFFF)
	, Color2(FColor::White)
{
}

// 0x1455111f0 (inlined element ctor): PlayerId 0, PlayerName empty, word store 0 to bIsLocalPlayer/Ping
FReplaySpectator::FReplaySpectator()
	: PlayerId(0)
	, bIsLocalPlayer(false)
	, Ping(0)
{
}

// 0x1454e58c0
FReplayPlayer::FReplayPlayer()
	: PlayerId(0)                      // +0x00
	, bIsLocalPlayer(false)            // +0x18
	, bLeftThrusterActive(false)       // +0x138..+0x13B: one dword store 0
	, bRightThrusterActive(false)
	, bIsBraking(false)
	, bIsBigBoosting(false)
	, TeamIndex(-1)                    // +0x13C
	, bLeftClimbing(false)             // +0x15C..+0x163: one qword store 0
	, bRightClimbing(false)
	, bLeftColliding(false)
	, bRightColliding(false)
	, bLeftSliding(false)
	, bRightSliding(false)
	, LeftHandPoseBits(0)
	, RightHandPoseBits(0)
	, GrabbedByAnotherPlayerCounter(0) // +0x180
	, RoleColor(FColor(0xFFFFFFFFu))  // +0x208 dword -1
{
}

// 0x1455114b0 (called from UA2PlayerEntity 0x145427ef0[22284]). Transforms from FReplicatedFrequentData; the head keeps the root position
// and rotates by root * hmd (VectorQuaternionMultiply2 with Quat1 = root.rotation.Quaternion(), Quat2 = hmdRotation.Quaternion()).
// Not copied: ping, CommsData, isShielding/isStunned, lowerBodyColliding, slide brake/paddling, bCanHoldBall, tackleGeneration,
// headToFloorDistance, CurrentBigChinDistance, climbingActor, boostPercentage.
void FReplayPlayer::SetFromReplicatedData(const FA2PlayerReplicatedDataFragment& Fragment)
{
	// CL 31419 0x1455114b0: rotations are decoded with FA2CompressedQuat::ToQuat 0x145370bd0; climbing moved to 0x145510430.
	const FReplicatedFrequentData& Data = Fragment.FrequentData;
	Root.Position = Data.root.position;
	Root.Rotation = Data.root.rotation.ToQuat();
	Head.Position = Data.root.position;
	Head.Rotation = Data.root.rotation.ToQuat() * Data.hmdRotation.ToQuat();
	LeftHand.Position = Data.leftHand.position;
	LeftHand.Rotation = Data.leftHand.rotation.ToQuat();
	RightHand.Position = Data.rightHand.position;
	RightHand.Rotation = Data.rightHand.rotation.ToQuat();
	Velocity = Data.baseVelocity;
	bLeftThrusterActive = Data.leftThrusterActive;
	bRightThrusterActive = Data.rightThrusterActive;
	bIsBraking = Data.isBraking;
	bIsBigBoosting = Data.isBigBoosting;
	bLeftColliding = Data.leftColliding;
	bRightColliding = Data.rightColliding;
	bLeftSliding = Data.leftSliding;
	bRightSliding = Data.rightSliding;
	LeftHandPoseBits = Data.leftHandPose;
	RightHandPoseBits = Data.rightHandPose;
}

// CL 31419 0x145510460 (0x145482f80[22284]). PartyId is NOT copied by shipping (it stays as it was in the slot); EquippedItems is (new in 31419).
void FReplayPlayer::SetFromCosmetics(const FA2PlayerCosmeticsFragment& Fragment)
{
	TeamIndex = Fragment.TeamIndex;                                       // movsx
	PlayerColor = FReplayTeamColor(Fragment.CurrentTeamColor);            // 0x145455230[22284] inlined
	RoleColor = Fragment.RoleColor;
	CosmeticMeshMetadataName = Fragment.CosmeticMeshMetadataName.ToString(); // 0x14115cf10, move-assigned
	CosmeticMaterialMetadata.BaseColor = Fragment.CosmeticMaterialMetadata.BaseColor;
	CosmeticMaterialMetadata.MaskColor1 = Fragment.CosmeticMaterialMetadata.MaskColor1;
	CosmeticMaterialMetadata.MaskColor2 = Fragment.CosmeticMaterialMetadata.MaskColor2;
	CosmeticMaterialMetadata.MaskColor3 = Fragment.CosmeticMaterialMetadata.MaskColor3;
	CosmeticMaterialMetadata.MaskAtlasUVOffsets = Fragment.CosmeticMaterialMetadata.MaskAtlasUVOffsets;
	CosmeticMaterialMetadata.LogoAtlasUVOffsets = Fragment.CosmeticMaterialMetadata.LogoAtlasUVOffsets;
	EquippedItems = Fragment.EquippedItems; // CL 31419 0x145510460: tail jmp to TArray<FName>::operator= 0x1411c6f80
}

// 0x145483830[22284]
void FReplayPlayer::SetFromPlayerState(const FA2PlayerStateFragment& Fragment)
{
	PlayerId = Fragment.PlayerId;
	PlayerName = Fragment.PlayerName; // 0x140fcf060 FString copy-assign
	bIsLocalPlayer = Fragment.bIsLocalPlayer;
}

// ---------------------------------------------------------------------------------------------------------------------
// Frame archive format
// ---------------------------------------------------------------------------------------------------------------------

// 0x14550f540
void SerializeReplayName(FArchive& Ar, FName& Name)
{
	if (Ar.IsSaving())
	{
		FString NameString = Name.ToString(); // 0x14115cf10
		Ar << NameString;
	}
	else
	{
		FString NameString;
		Ar << NameString;
		Name = FName(NameString.Len(), NameString.GetCharArray().GetData(), FNAME_Add); // 0x141149ae0
	}
}

// 0x145457960[22284]
FArchive& operator<<(FArchive& Ar, FReplayGameState& GameState)
{
	if (Ar.IsLoading() && Ar.AtEnd())
	{
		Ar.Seek(0);
	}
	Ar << GameState.Team1Score;
	Ar << GameState.Team2Score;
	Ar << GameState.GameClock;
	return Ar;
}

// 0x145477fc0[22284] (shipping ignores the version)
void SerializeReplayCosmeticMaterialMetadata(FArchive& Ar, FReplayCosmeticMaterialMetadata& Metadata, uint8 ReplayVersion)
{
	Ar << Metadata.BaseColor;          // 0x1410e6200
	Ar << Metadata.MaskColor1;
	Ar << Metadata.MaskColor2;
	Ar << Metadata.MaskColor3;
	Ar << Metadata.MaskAtlasUVOffsets; // 0x1413030b0
	Ar << Metadata.LogoAtlasUVOffsets;
}

// 0x145509360 (FReplayTeamColor.cpp)
void SerializeReplayTeamColor(FArchive& Ar, FReplayTeamColor& TeamColor, uint8 ReplayVersion)
{
	if (ReplayVersion == 8 || ReplayVersion == 9)
	{
		Ar << TeamColor.Primary;   // shipping inlines FColor's operator<< (uint32) here
		Ar << TeamColor.Secondary;
		uint8 TeamLogoIndex = (uint8)TeamColor.TeamLogoIndex;
		Ar << TeamLogoIndex;
		TeamColor.TeamLogoIndex = TeamLogoIndex;
		SerializeReplayName(Ar, TeamColor.TeamName);
	}
	else if (ReplayVersion == 10)
	{
		Ar << TeamColor.Primary;   // FColor operator<< 0x1410e60d0
		Ar << TeamColor.Secondary;
		Ar << TeamColor.TeamLogoIndex;
		SerializeReplayName(Ar, TeamColor.TeamName);
		SerializeReplayName(Ar, TeamColor.TeamRowId);
	}
	else
	{
		UE_LOG(LogA2ReplaySystem, Error, TEXT("Unknown replay version (FReplayTeamColor)")); // FReplayTeamColor.cpp:79, record 0x148679d58
	}
}

// 0x145505c90 (FReplayPlayer.cpp). Transforms are serialized as raw 0x40-byte blocks (Ar.Serialize).
void SerializeReplayPlayer(FArchive& Ar, FReplayPlayer& Player, uint8 ReplayVersion)
{
	switch (ReplayVersion)
	{
	case 1:
	case 2:
	case 3:
	{
		if (ReplayVersion == 1)
		{
			UE_LOG(LogA2ReplaySystem, Log, TEXT("POS: %lld"), Ar.Tell()); // :143
			Ar << Player.PlayerId;
			UE_LOG(LogA2ReplaySystem, Log, TEXT("POS: %lld"), Ar.Tell()); // :145
			Player.PlayerName = FString("REPLAY");
			bool bUnusedBool = false;
			Ar << bUnusedBool;
			UE_LOG(LogA2ReplaySystem, Log, TEXT("POS: %lld"), Ar.Tell()); // :149
			uint8 UnusedByte;
			Ar << UnusedByte;
			UE_LOG(LogA2ReplaySystem, Log, TEXT("POS: %lld"), Ar.Tell()); // :152
			Ar.Seek(Ar.Tell() + 10);
			Ar.Serialize(&Player.Root, sizeof(FReplayTransform));
			UE_LOG(LogA2ReplaySystem, Log, TEXT("POS: %lld"), Ar.Tell()); // :155
		}
		else
		{
			Ar << Player.PlayerId;
			Ar << Player.PlayerName;
			bool bUnusedBool = false;
			Ar << bUnusedBool;
			uint8 UnusedByte;
			Ar << UnusedByte;
			Ar.Serialize(&Player.Root, sizeof(FReplayTransform));
		}
		// Shipping bug kept: v1/v2 read the second transform into Root again, so Head is never read for them.
		Ar.Serialize(ReplayVersion == 3 ? &Player.Head : &Player.Root, sizeof(FReplayTransform));
		Ar.Serialize(&Player.LeftHand, sizeof(FReplayTransform));
		Ar.Serialize(&Player.RightHand, sizeof(FReplayTransform));
		Ar << Player.Velocity;
		Ar << Player.bLeftThrusterActive;
		Ar << Player.bRightThrusterActive;
		bool bUnusedBools = false; // 4 obsolete bools (one local, read 4 times)
		Ar << bUnusedBools;
		Ar << bUnusedBools;
		Ar << bUnusedBools;
		Ar << bUnusedBools;
		Ar << Player.bIsBraking;
		Ar << Player.bIsBigBoosting;
		FLinearColor UnusedColor; // 2 obsolete colours (0x1410e6200)
		Ar << UnusedColor;
		Ar << UnusedColor;
		Ar << Player.TeamIndex;
		Ar << Player.bLeftClimbing;
		Ar << Player.bRightClimbing;
		Ar << Player.LocalClimbOffset;
		Ar << Player.GrabbedByAnotherPlayerCounter;
		break;
	}
	case 4:
	case 5:
	case 6:
	case 7:
	{
		Ar << Player.PlayerId;
		Ar << Player.PlayerName;
		if (ReplayVersion == 4)
		{
			bool bUnusedBool = false;
			Ar << bUnusedBool;
		}
		Ar << Player.bIsLocalPlayer;
		uint8 UnusedByte;
		Ar << UnusedByte;
		Ar.Serialize(&Player.Root, sizeof(FReplayTransform));
		Ar.Serialize(&Player.Head, sizeof(FReplayTransform));
		Ar.Serialize(&Player.LeftHand, sizeof(FReplayTransform));
		Ar.Serialize(&Player.RightHand, sizeof(FReplayTransform));
		Ar << Player.Velocity;
		Ar << Player.bLeftThrusterActive;
		Ar << Player.bRightThrusterActive;
		Ar << Player.bIsBraking;
		Ar << Player.bIsBigBoosting;
		Ar << Player.TeamIndex;
		int32 LegacyTeamColorIndex; // shipping writes it uninitialized when saving
		Ar << LegacyTeamColorIndex;
		if (Ar.IsLoading())
		{
			Player.PlayerColor = FReplayTeamColor(GetLegacyReplayTeamColor(LegacyTeamColorIndex)); // 0x1454f3410 / 0x145455230[22284]
		}
		Ar << Player.bLeftClimbing;
		Ar << Player.bRightClimbing;
		Ar << Player.bLeftColliding;
		Ar << Player.bRightColliding;
		Ar << Player.bLeftSliding;
		Ar << Player.bRightSliding;
		Ar << Player.LocalClimbOffset;
		Ar << Player.GrabbedByAnotherPlayerCounter;
		if (ReplayVersion >= 6)
		{
			Ar << Player.LeftHandPoseBits;
			Ar << Player.RightHandPoseBits;
			Ar << Player.CosmeticMeshMetadataName;
		}
		if (ReplayVersion == 7)
		{
			SerializeReplayCosmeticMaterialMetadata(Ar, Player.CosmeticMaterialMetadata, ReplayVersion);
		}
		break;
	}
	case 8:
	case 9:
	case 10:
		Ar << Player.PlayerId;
		Ar << Player.PlayerName;
		Ar << Player.bIsLocalPlayer;
		Ar.Serialize(&Player.Root, sizeof(FReplayTransform));
		Ar.Serialize(&Player.Head, sizeof(FReplayTransform));
		Ar.Serialize(&Player.LeftHand, sizeof(FReplayTransform));
		Ar.Serialize(&Player.RightHand, sizeof(FReplayTransform));
		Ar << Player.Velocity;
		Ar << Player.bLeftThrusterActive;
		Ar << Player.bRightThrusterActive;
		Ar << Player.bIsBraking;
		Ar << Player.bIsBigBoosting;
		Ar << Player.TeamIndex;
		Ar << Player.bLeftClimbing;
		Ar << Player.bRightClimbing;
		Ar << Player.bLeftColliding;
		Ar << Player.bRightColliding;
		Ar << Player.bLeftSliding;
		Ar << Player.bRightSliding;
		Ar << Player.LocalClimbOffset;
		Ar << Player.GrabbedByAnotherPlayerCounter;
		Ar << Player.LeftHandPoseBits;
		Ar << Player.RightHandPoseBits;
		Ar << Player.CosmeticMeshMetadataName;
		SerializeReplayCosmeticMaterialMetadata(Ar, Player.CosmeticMaterialMetadata, ReplayVersion);
		Ar << Player.RoleColor;
		SerializeReplayTeamColor(Ar, Player.PlayerColor, ReplayVersion);
		break;
	case 11:
	case 12:
	{
		Ar << Player.PlayerId;
		Ar << Player.PlayerName;
		Ar << Player.bIsLocalPlayer;
		Ar.Serialize(&Player.Root, sizeof(FReplayTransform));
		Ar.Serialize(&Player.Head, sizeof(FReplayTransform));
		Ar.Serialize(&Player.LeftHand, sizeof(FReplayTransform));
		Ar.Serialize(&Player.RightHand, sizeof(FReplayTransform));
		Ar << Player.Velocity;
		Ar << Player.bLeftThrusterActive;
		Ar << Player.bRightThrusterActive;
		Ar << Player.bIsBraking;
		Ar << Player.bIsBigBoosting;
		Ar << Player.TeamIndex;
		Ar << Player.bLeftClimbing;
		Ar << Player.bRightClimbing;
		Ar << Player.bLeftColliding;
		Ar << Player.bRightColliding;
		Ar << Player.bLeftSliding;
		Ar << Player.bRightSliding;
		Ar << Player.LocalClimbOffset;
		Ar << Player.GrabbedByAnotherPlayerCounter;
		Ar << Player.LeftHandPoseBits;
		Ar << Player.RightHandPoseBits;
		Ar << Player.CosmeticMeshMetadataName;
		SerializeReplayCosmeticMaterialMetadata(Ar, Player.CosmeticMaterialMetadata, ReplayVersion); // 0x145505c30
		Ar << Player.RoleColor;
		// The team colour, inlined: the names go through a string both ways (ToString 0x14115cf10, FName 0x141149ae0).
		Ar << Player.PlayerColor.Primary;
		Ar << Player.PlayerColor.Secondary;
		Ar << Player.PlayerColor.TeamLogoIndex;
		FString TeamNameString = Player.PlayerColor.TeamName.ToString();
		Ar << TeamNameString;
		Player.PlayerColor.TeamName = FName(TeamNameString.Len(), TeamNameString.GetCharArray().GetData(), FNAME_Add);
		FString TeamRowIdString = Player.PlayerColor.TeamRowId.ToString();
		Ar << TeamRowIdString;
		Player.PlayerColor.TeamRowId = FName(TeamRowIdString.Len(), TeamRowIdString.GetCharArray().GetData(), FNAME_Add);
		Ar << Player.PartyId;
		// The equipped items as strings (TArray<FString> operator<< 0x140fe4910), rebuilt as names.
		TArray<FString> EquippedItemStrings;
		for (const FName& Item : Player.EquippedItems)
		{
			EquippedItemStrings.Add(Item.ToString());
		}
		Ar << EquippedItemStrings;
		Player.EquippedItems.Reset();
		for (const FString& Item : EquippedItemStrings)
		{
			Player.EquippedItems.Add(FName(Item.Len(), Item.GetCharArray().GetData(), FNAME_Add));
		}
		break;
	}
	default:
		UE_LOG(LogA2ReplaySystem, Error, TEXT("Unknown replay version (FReplayPlayer)")); // FReplayPlayer.cpp:481, record 0x148679b10
		break;
	}
}

// 0x1455091d0 (FReplaySpectator.cpp; inlined into the frame serializer in CL 22284)
void SerializeReplaySpectator(FArchive& Ar, FReplaySpectator& Spectator, uint8 ReplayVersion)
{
	switch (ReplayVersion)
	{
	case 5:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
		Ar << Spectator.PlayerId;
		Ar << Spectator.PlayerName;
		Ar << Spectator.bIsLocalPlayer;
		Ar << Spectator.Ping;
		Ar.Serialize(&Spectator.Transform, sizeof(FReplayTransform));
		break;
	default:
		UE_LOG(LogA2ReplaySystem, Error, TEXT("Unknown replay version (FReplaySpectator)")); // FReplaySpectator.cpp:66, record 0x148679cc0
		break;
	}
}

// 0x145505900 (FReplayBall.cpp). Note: this one logs to LogTemp (0x1497f2c88), not LogA2ReplaySystem.
void SerializeReplayBall(FArchive& Ar, FReplayBall& Ball, uint8 ReplayVersion)
{
	switch (ReplayVersion)
	{
	case 1:
	case 2:
	case 3:
		Ar << Ball.Transform.Position; // 0x14108ceb0
		Ar << Ball.Transform.Rotation; // 0x141302df0
		Ar << Ball.Arena;
		Ball.Type = 0;
		break;
	case 4:
	case 5:
		Ar << Ball.Transform.Position;
		Ar << Ball.Transform.Rotation;
		Ar << Ball.Arena;
		Ar << Ball.Type;
		break;
	case 6:
	case 7:
	case 8:
		Ar << Ball.Transform.Position;
		Ar << Ball.Transform.Rotation;
		Ar << Ball.Velocity;
		Ar << Ball.Arena;
		Ar << Ball.Type;
		break;
	case 9:
	case 10:
	case 11:
	case 12:
		Ar << Ball.Transform.Position;
		Ar << Ball.Transform.Rotation;
		Ar << Ball.Velocity;
		Ar << Ball.Arena;
		Ar << Ball.Type;
		Ar << Ball.Size;
		Ar << Ball.Index;
		Ar << Ball.Color1; // 0x1410e60d0
		Ar << Ball.Color2;
		break;
	default:
		UE_LOG(LogTemp, Error, TEXT("Unknown replay version (FReplayBall)")); // FReplayBall.cpp:60, record 0x1486795d0
		break;
	}
}

// Player, spectator and ball counts (one byte each) followed by the elements.
static void SerializeReplayFramePlayers(FArchive& Ar, FReplayFrame& Frame)
{
	uint8 NumPlayers = (uint8)Frame.Players.Num();
	Ar << NumPlayers;
	Frame.Players.SetNum(NumPlayers); // 0x145511140
	for (int32 Index = 0; Index < NumPlayers; ++Index)
	{
		SerializeReplayPlayer(Ar, Frame.Players[Index], Frame.ReplayVersion); // 0x145505c90
	}
}

static void SerializeReplayFrameSpectators(FArchive& Ar, FReplayFrame& Frame)
{
	uint8 NumSpectators = (uint8)Frame.Spectators.Num();
	Ar << NumSpectators;
	Frame.Spectators.SetNum(NumSpectators); // 0x1455111f0
	for (int32 Index = 0; Index < NumSpectators; ++Index)
	{
		SerializeReplaySpectator(Ar, Frame.Spectators[Index], Frame.ReplayVersion); // 0x1455091d0
	}
}

static void SerializeReplayFrameBalls(FArchive& Ar, FReplayFrame& Frame)
{
	uint8 NumBalls = (uint8)Frame.Balls.Num();
	Ar << NumBalls;
	Frame.Balls.SetNum(NumBalls); // 0x145511040
	for (int32 Index = 0; Index < NumBalls; ++Index)
	{
		SerializeReplayBall(Ar, Frame.Balls[Index], Frame.ReplayVersion); // 0x145505900
	}
}

// 0x1454e7aa0 (FReplayFrame.cpp). Each frame starts with its size (uint16, patched after saving) and the version. CL 31419 writes
// version 12, which also carries a 32-bit size after the version; the game state of versions 2-10 is read and dropped.
FArchive& operator<<(FArchive& Ar, FReplayFrame& Frame)
{
	if (Ar.IsLoading() && Ar.AtEnd())
	{
		Frame.ReplayVersion = 0;
		return Ar;
	}

	uint16 FrameSize = 0;
	const int64 StartPosition = Ar.Tell();
	if (StartPosition == -1)
	{
		UE_LOG(LogA2ReplaySystem, Error, TEXT("Failed to get current position in archive")); // :36, record 0x148679700
		return Ar;
	}

	Ar << FrameSize; // a placeholder when saving, patched below
	if (FrameSize == 0 && Ar.IsLoading())
	{
		Frame.ReplayVersion = 0;
		return Ar;
	}

	Ar << Frame.ReplayVersion;
	switch (Frame.ReplayVersion)
	{
	case 1:
		UE_LOG(LogA2ReplaySystem, Error, TEXT("Trying to read unsupported replay file version")); // :51, record 0x148679770
		Frame.ReplayVersion = 0;
		break;
	case 2:
	{
		Ar << Frame.Time; // 0x141215dd0
		FReplayGameState GameState; // 0x1454e8700, not kept
		Ar << GameState;
		Frame.GameVersion = 0;
		SerializeReplayFramePlayers(Ar, Frame);
		uint8 NumBalls = (uint8)Frame.Balls.Num();
		Ar << NumBalls;
		Frame.Balls.SetNum(NumBalls);
		for (int32 Index = 0; Index < NumBalls; ++Index)
		{
			FReplayBall& Ball = Frame.Balls[Index];
			Ar << Ball.Transform.Position; // 0x14108ceb0
			Ar << Ball.Transform.Rotation; // 0x141302df0
		}
		break;
	}
	case 3:
	case 4:
	{
		Ar << Frame.Time;
		FReplayGameState GameState;
		Ar << GameState;
		Ar << Frame.GameVersion;
		SerializeReplayFramePlayers(Ar, Frame);
		SerializeReplayFrameBalls(Ar, Frame);
		break;
	}
	case 5:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	{
		Ar << Frame.Time;
		FReplayGameState GameState;
		Ar << GameState;
		Ar << Frame.GameVersion;
		SerializeReplayFramePlayers(Ar, Frame);
		SerializeReplayFrameSpectators(Ar, Frame);
		SerializeReplayFrameBalls(Ar, Frame);
		break;
	}
	case 11:
		Ar << Frame.Time;
		Ar << Frame.GameVersion;
		SerializeReplayFramePlayers(Ar, Frame);
		SerializeReplayFrameSpectators(Ar, Frame);
		SerializeReplayFrameBalls(Ar, Frame);
		Ar << Frame.WorldTime;
		break;
	case 12:
	{
		int32 FullFrameSize = 0; // the 32-bit size, after the uint16 size and the version
		Ar << FullFrameSize;
		Ar << Frame.Time;
		Ar << Frame.GameVersion;
		SerializeReplayFramePlayers(Ar, Frame);
		SerializeReplayFrameSpectators(Ar, Frame);
		SerializeReplayFrameBalls(Ar, Frame);
		Ar << Frame.WorldTime;
		if (Ar.IsSaving())
		{
			const int64 EndPosition = Ar.Tell();
			Ar.Seek(StartPosition + 3);
			FullFrameSize = (int32)EndPosition - (int32)StartPosition;
			Ar << FullFrameSize;
			Ar.Seek(EndPosition);
		}
		break;
	}
	default:
		if (Frame.ReplayVersion >= 0x80)
		{
			UE_LOG(LogA2ReplaySystem, Error, TEXT("Trying to read net var frame as replay frame: %d"), Frame.ReplayVersion); // :271, record 0x1486797f0
		}
		else
		{
			UE_LOG(LogA2ReplaySystem, Error, TEXT("Trying to read unsupported replay file version: %d"), Frame.ReplayVersion); // :275, record 0x148679878
		}
		Frame.ReplayVersion = 0;
		break;
	}

	if (Ar.IsSaving())
	{
		const int64 EndPosition = Ar.Tell();
		Ar.Seek(StartPosition);
		FrameSize = (uint16)((uint16)EndPosition - (uint16)StartPosition);
		Ar << FrameSize;
		Ar.Seek(EndPosition);
	}
	else
	{
		const int32 ReadSize = (int32)(Ar.Tell() - StartPosition);
		if (ReadSize != FrameSize)
		{
			UE_LOG(LogA2ReplaySystem, Error, TEXT("Frame size mismatch, expected %d, got %d"), (int32)FrameSize, ReadSize); // :299, record 0x148679908
		}
	}
	return Ar;
}

// ---------------------------------------------------------------------------------------------------------------------
// UReplayBuffer
// ---------------------------------------------------------------------------------------------------------------------

// native thunk 0x14538dce0, impl 0x1454f6de0
FReplayFrame UReplayBuffer::GetCurrentFrameCopy(bool bInterpolate)
{
	FReplayFrame Frame;
	GetFrameAtTimestamp(PlaybackTimestamp, Frame, bInterpolate);
	return Frame;
}

// native thunk 0x14538de30, impl 0x1454f6e50
float UReplayBuffer::GetDurationSeconds() const
{
	return (float)(EndTimestamp - StartTimestamp).GetTotalSeconds();
}

// native thunk 0x14538de60, impl 0x1454f6e80
FDateTime UReplayBuffer::GetEndTime() const
{
	return EndTimestamp;
}

// native thunk 0x14538dea0, impl 0x1454f6e90
FReplayFrame UReplayBuffer::GetFrameAtTimeSecondsCopy(float TimeInSeconds, bool bInterpolate)
{
	FReplayFrame Frame;
	GetFrameAtTimestamp(StartTimestamp + FTimespan::FromSeconds(TimeInSeconds), Frame, bInterpolate);
	return Frame;
}

// native thunk 0x14538dfb0, impl 0x1454f7390
FReplayFrame UReplayBuffer::GetFrameAtTimestampCopy(const FDateTime& Time, bool bInterpolate)
{
	FReplayFrame Frame;
	GetFrameAtTimestamp(Time, Frame, bInterpolate);
	return Frame;
}

// native thunk 0x14538e110, impl 0x1454f8a40
float UReplayBuffer::GetPlaybackTimeSeconds() const
{
	return (float)(PlaybackTimestamp - StartTimestamp).GetTotalSeconds();
}

// native thunk 0x14538e140, impl 0x1454f8a70
FDateTime UReplayBuffer::GetPlaybackTimestamp() const
{
	return PlaybackTimestamp;
}

// native thunk 0x14538e180, impl 0x1454f9990
FDateTime UReplayBuffer::GetStartTime() const
{
	return StartTimestamp;
}

// native thunk 0x14538e1f0: calls the SetPlaybackTimestamp impl 0x145511330 with bClampToStartEnd = true
void UReplayBuffer::LuauSetPlaybackTimestamp(const FDateTime& Time)
{
	SetPlaybackTimestamp(Time, true);
}

// native thunk 0x14538eab0, impl 0x1455112d0
void UReplayBuffer::SetPlaybackTimeSeconds(float TimeInSeconds)
{
	PlaybackTimestamp = StartTimestamp + FTimespan::FromSeconds(TimeInSeconds);
}

// native thunk 0x14538eb30, impl 0x145511330 (the IDA name LuauSetPlaybackTimestamp is a COMDAT fold)
void UReplayBuffer::SetPlaybackTimestamp(const FDateTime& Time, bool bClampToStartEnd)
{
	if (bClampToStartEnd)
	{
		PlaybackTimestamp = FMath::Clamp(Time, StartTimestamp, EndTimestamp);
	}
	else
	{
		PlaybackTimestamp = Time;
	}
}

// 0x1454f6f30
bool UReplayBuffer::GetFrameAtTimestamp(FDateTime Time, FReplayFrame& OutFrame, bool bInterpolate)
{
	if (Time == CachedFrameTimestamp && bInterpolate == bCachedFrameInterpolated)
	{
		OutFrame = CachedFrame; // copy-assign 0x1454e7830
		return true;
	}

	if (FrameTimestampList.Num() == 0)
	{
		return false;
	}

	FReplayFrame Frame;
	int32 LowIndex = 0;
	int32 HighIndex = 0;
	if (FrameTimestampList.Num() >= 2)
	{
		if (FrameTimestampList.Num() == 2)
		{
			HighIndex = 1;
		}
		else
		{
			HighIndex = FrameTimestampList.Num() - 1;
			do
			{
				const int32 MidIndex = LowIndex + (uint32)(HighIndex - LowIndex) / 2;
				if ((FrameTimestampList[MidIndex] - Time).GetTicks() > 0)
				{
					HighIndex = MidIndex;
				}
				else
				{
					LowIndex = MidIndex;
				}
			}
			while ((uint32)(HighIndex - LowIndex) > 1);
		}
	}

	uint32 LowPosition = FramePositionList[LowIndex];
	uint32 HighPosition = FramePositionList[HighIndex];
	if (!DecodeFrameAtPosition(HighPosition, Frame))
	{
		return false;
	}

	if (bInterpolate)
	{
		FReplayFrame LowFrame;
		if (!DecodeFrameAtPosition(LowPosition, LowFrame))
		{
			return false;
		}
		const float Range = (float)(LowFrame.Time - Frame.Time).GetTicks();
		if (Range == 0.0f)
		{
			OutFrame = Frame;
		}
		else
		{
			OutFrame = InterpolateFrames(Frame, LowFrame, (float)(Time - Frame.Time).GetTicks() / Range); // move-assign 0x14538cdd0
		}
	}
	else
	{
		OutFrame = Frame;
	}

	CachedFrame = OutFrame;
	CachedFrameTimestamp = Time;
	bCachedFrameInterpolated = bInterpolate;
	return true;
}

// 0x145488810[22284] (also inlined into UA2ReplaySystem::Tick 0x145487560[22284])
void UReplayBuffer::TickPlayback(float DeltaTime)
{
	if (bIsPlaying)
	{
		PlaybackTimestamp += FTimespan::FromSeconds(DeltaTime * PlaybackRate);
		if (PlaybackTimestamp > EndTimestamp)
		{
			PlaybackTimestamp = EndTimestamp;
			bIsPlaying = false;
		}
		else if (PlaybackTimestamp < StartTimestamp)
		{
			PlaybackTimestamp = StartTimestamp;
			bIsPlaying = false;
		}
	}
}

// CL 31419: inlined into UInstantReplaySubsystem::StartInstantReplay 0x145512b80 (ReplayBuffer.cpp:938); 0x145464400[22284].
void UReplayBuffer::CopyFrom(const UReplayBuffer* Source)
{
	if (Source->bIsInMemory) // +0x2E9
	{
		bIsInMemory = true;
		// Shipping builds a temporary copy of each array, then move-assigns it. Only Buffer (+0x68) and FramePositionList (+0x48) are
		// copied: FrameTimestampList (+0x38) and NetVarChangePositionList (+0x58) are not (shipping behaviour; see UInstantReplaySubsystem.cpp).
		Buffer = TArray<uint8>(Source->Buffer);
		FramePositionList = TArray<uint32>(Source->FramePositionList);
		StartTimestamp = Source->StartTimestamp; // +0x1E0
		EndTimestamp = Source->EndTimestamp;     // +0x1E8
	}
	else
	{
		UE_LOG(LogA2ReplaySystem, Error, TEXT("Cannot copy from a file-based replay")); // ReplayBuffer.cpp:938, record 0x1486793a0
	}
}

// 0x145505560 (ReplayBuffer.cpp:10-50). Position is in/out: on success it becomes the offset of the next frame.
// Shipping inlines a position check: in memory P <= MaxBufferSize, else P <= (FileReader ? FileReader : FileWriter)->TotalSize()
// (false when both are null).
bool UReplayBuffer::DecodeFrameAtPosition(uint32& Position, FReplayFrame& OutFrame)
{
	auto IsValidPosition = [this](uint32 InPosition) -> bool
	{
		if (bIsInMemory)
		{
			return InPosition <= MaxBufferSize;
		}
		FArchive* Archive = FileReader ? FileReader.Get() : FileWriter.Get();
		return Archive && (int64)InPosition <= Archive->TotalSize();
	};

	if (bIsInMemory)
	{
		if (Position > MaxBufferSize)
		{
			UE_LOG(LogA2ReplaySystem, Log, TEXT("Invalid replay buffer position a.")); // :12, record 0x148678c60
			return false;
		}
		MemoryReader.Seek(Position); // direct write of Offset (+0x110); FMemoryArchive::Seek is final
		MemoryReader << OutFrame;
		Position = (uint32)MemoryReader.Tell();
		if (!IsValidPosition(Position))
		{
			UE_LOG(LogA2ReplaySystem, Log, TEXT("Invalid replay buffer position b.")); // :20, record 0x148678d08
			Position = 0;
		}
		// Shipping returns true here even when OutFrame.ReplayVersion == 0 (no check on this path).
		return true;
	}

	if (!FileReader)
	{
		UE_LOG(LogA2ReplaySystem, Error, TEXT("Tried to read from file, but no file reader available")); // :49, record 0x148678db8
		return false;
	}
	if ((int64)Position > FileReader->TotalSize())
	{
		UE_LOG(LogA2ReplaySystem, Log, TEXT("Invalid replay buffer position a.")); // :30, record 0x148678d78
		return false;
	}
	FileReader->Seek(Position);
	*FileReader << OutFrame;
	if (OutFrame.ReplayVersion == 0)
	{
		return false;
	}
	Position = (uint32)FileReader->Tell();
	if (!IsValidPosition(Position))
	{
		UE_LOG(LogA2ReplaySystem, Log, TEXT("Invalid replay buffer position b.")); // :42, record 0x148678d98
		Position = 0;
		return false;
	}
	return true;
}

// 0x14547ec30[22284] (called by UA2ReplaySystem::Initialize on the live buffer)
void UReplayBuffer::InitInMemory()
{
	Buffer.Empty();     // Num = 0, then ResizeTo(0) when Max != 0 (0x140fdd050)
	FileName.Empty();   // 0x140fcf0e0(…, 0)
	bIsInMemory = true;
	const FDateTime Now = FDateTime::UtcNow(); // 0x1410fb4e0
	StartTimestamp = Now;
	EndTimestamp = Now;
	if (FileReader)
	{
		FileReader->Close(); // vtable +0x1F8
		FileReader.Reset();
	}
	if (FileWriter)
	{
		FileWriter->Close();
		FileWriter.Reset();
	}
}

// 0x14551b6c0 (ReplayBuffer.cpp:593). The memory buffer is a ring: when a frame ends past MaxBufferSize it is rewritten at
// offset 0, and the oldest frames whose data was overwritten are dropped from the position/timestamp lists.
void UReplayBuffer::RecordFrame(FReplayFrame& Frame)
{
	if (bIsInMemory)
	{
		uint32 Position = (uint32)MemoryWriter.Tell(); // direct read of Offset (+0x1B8)
		MemoryWriter << Frame;
		if (MemoryWriter.Tell() > (int64)MaxBufferSize)
		{
			Position = 0;
			MemoryWriter.Seek(0);
			MemoryWriter << Frame;
		}
		const int64 WriteEnd = MemoryWriter.Tell();
		FramePositionList.Add(Position);
		FrameTimestampList.Add(Frame.Time);
		EndTimestamp = Frame.Time;
		while (FramePositionList.Num() > 1)
		{
			const uint32 OldestPosition = FramePositionList[0];
			if (WriteEnd < (int64)OldestPosition)
			{
				break;
			}
			if (FramePositionList.Last() > OldestPosition)
			{
				break;
			}
			FramePositionList.RemoveAt(0); // memmove + shrink check 0x140fdcea0
			FrameTimestampList.RemoveAt(0); // 0x140fc5bc0
		}
		EndTimestamp = Frame.Time;
	}
	else if (FileWriter)
	{
		const int64 Position = FileWriter->Tell();
		*FileWriter << Frame;
		FramePositionList.Add((uint32)Position);
		FrameTimestampList.Add(Frame.Time);
		FileWriter->Tell(); // shipping calls Tell() here and discards the result
		EndTimestamp = Frame.Time;
	}
	else
	{
		UE_LOG(LogA2ReplaySystem, Error, TEXT("Tried to write to file, but no file writer available")); // ReplayBuffer.cpp:593, record 0x148679308
	}
}

// Inlined into 0x14550f330. Shipping writes the raw ring buffer (frames in ring order, not time order) as-is.
void UReplayBuffer::SaveToFile(const FString& Path)
{
	UE_LOG(LogA2ReplaySystem, Log, TEXT("Saving replay to %s"), *Path); // ReplayBuffer.cpp:408, record 0x148679170
	if (bIsInMemory)
	{
		FFileHelper::SaveArrayToFile(TArrayView<const uint8>(Buffer), *Path, &IFileManager::Get(), 0); // 0x141101ec0
	}
	else
	{
		UE_LOG(LogA2ReplaySystem, Error, TEXT("Cannot save replay to file, buffer is not in memory")); // :415, record 0x1486791b8
	}
}

// 0x1454fb8e0: lerps the position and slerps the rotation of A towards B IN PLACE, then returns a copy of A. Name inferred.
static FReplayTransform InterpolateReplayTransform(FReplayTransform& A, const FReplayTransform& B, float Alpha)
{
	A.Position = FMath::Lerp(A.Position, B.Position, Alpha);
	A.Rotation = FQuat::Slerp(A.Rotation, B.Rotation, Alpha); // Slerp_NotNormalized 0x1410b1870 + inlined GetNormalized
	return A;
}

// 0x1454fac70. Called as InterpolateFrames(HighFrame, LowFrame, Alpha) by GetFrameAtTimestamp; A is modified in place.
// Elements beyond B's counts are self-assigned (shipping copies A[i] onto itself). The per-element "modify in place, then
// assign a copy back" shape is what shipping does (inlined helpers returning by value).
FReplayFrame UReplayBuffer::InterpolateFrames(FReplayFrame& A, const FReplayFrame& B, float Alpha)
{
	A.Interpolated = true;
	A.Time += (B.Time - A.Time) * (double)Alpha;
	A.Players.SetNum(A.Players.Num());       // shipping no-op SetNums (0x14550aab0 / 0x1421f9540 paths)
	A.Spectators.SetNum(A.Spectators.Num()); // 0x1455111f0
	A.Balls.SetNum(A.Balls.Num());

	for (int32 Index = 0; Index < A.Players.Num(); ++Index)
	{
		if (B.Players.Num() <= Index)
		{
			A.Players[Index] = A.Players[Index];
		}
		else
		{
			FReplayPlayer& PlayerA = A.Players[Index];
			const FReplayPlayer& PlayerB = B.Players[Index];
			PlayerA.Head = InterpolateReplayTransform(PlayerA.Head, PlayerB.Head, Alpha);
			PlayerA.Root = InterpolateReplayTransform(PlayerA.Root, PlayerB.Root, Alpha);
			PlayerA.Velocity = FMath::Lerp(PlayerA.Velocity, PlayerB.Velocity, Alpha);
			PlayerA.LeftHand = InterpolateReplayTransform(PlayerA.LeftHand, PlayerB.LeftHand, Alpha);
			PlayerA.RightHand = InterpolateReplayTransform(PlayerA.RightHand, PlayerB.RightHand, Alpha);
			A.Players[Index] = FReplayPlayer(PlayerA); // copy ctor 0x14536fc70, then move-assign
		}
	}

	for (int32 Index = 0; Index < A.Spectators.Num(); ++Index)
	{
		if (B.Spectators.Num() <= Index)
		{
			A.Spectators[Index] = A.Spectators[Index];
		}
		else
		{
			FReplaySpectator& SpectatorA = A.Spectators[Index];
			SpectatorA.Transform = InterpolateReplayTransform(SpectatorA.Transform, B.Spectators[Index].Transform, Alpha);
			A.Spectators[Index] = FReplaySpectator(SpectatorA);
		}
	}

	for (int32 Index = 0; Index < A.Balls.Num(); ++Index)
	{
		if (B.Balls.Num() <= Index)
		{
			A.Balls[Index] = A.Balls[Index];
		}
		else
		{
			FReplayBall& BallA = A.Balls[Index];
			const FReplayBall& BallB = B.Balls[Index];
			// A ball that jumped more than 100 units or changed Index snaps its position to B before blending.
			if ((float)FVector::Dist(BallA.Transform.Position, BallB.Transform.Position) > 100.0f || BallA.Index != BallB.Index)
			{
				BallA.Transform.Position = BallB.Transform.Position;
			}
			BallA.Transform = InterpolateReplayTransform(BallA.Transform, BallB.Transform, Alpha);
			BallA.Velocity = FMath::Lerp(BallA.Velocity, BallB.Velocity, Alpha);
			A.Balls[Index] = BallA;
		}
	}

	return A; // copy ctor 0x1453d73a0[22284]
}

namespace
{
	// 0x1454fa760: true when Path exists and starts with the zlib magic 0xD6 0x4C (a compressed replay).
	bool IsCompressedReplayFile(const FString& Path)
	{
		IPlatformFile& PlatformFile = FPlatformFileManager::Get().GetPlatformFile(); // 0x140fd5720[22284]
		if (!PlatformFile.FileExists(*Path)) // vtable +0x78
		{
			UE_LOG(LogA2ReplaySystem, Error, TEXT("File does not exist: %s"), *Path); // :709, record 0x148679560
			return false;
		}
		IFileHandle* Handle = PlatformFile.OpenRead(*Path, false); // vtable +0xE8
		if (Handle == nullptr)
		{
			UE_LOG(LogA2ReplaySystem, Error, TEXT("Failed to open file: %s"), *Path); // :715, record 0x148679580
			return false;
		}
		uint8 Magic[2];
		Handle->Read(Magic, 2); // vtable +0x20 (result ignored)
		const bool bCompressed = Magic[0] == 0xD6 && Magic[1] == 0x4C;
		delete Handle;
		return bCompressed;
	}

	// 0x1454f31b0: a compressed replay <name>X is inflated to <name> (Path without its last character): header = 2-byte magic,
	// uint32 uncompressed size, then the zlib stream. OutPath receives the uncompressed file's path on success.
	bool DecompressReplayFileIfNeeded(const FString& Path, FString& OutPath)
	{
		if (!IsCompressedReplayFile(Path))
		{
			return false;
		}
		TArray<uint8> Compressed;
		if (!FFileHelper::LoadFileToArray(Compressed, *Path, 0)) // 0x1410f8090
		{
			UE_LOG(LogA2ReplaySystem, Error, TEXT("Failed to load file: %s"), *Path); // :674, record 0x148679470
			return false;
		}
		const FString UncompressedPath = Path.LeftChop(1);
		const int32 UncompressedSize = (int32)*(const uint32*)(Compressed.GetData() + 2);
		TArray<uint8> Uncompressed;
		Uncompressed.SetNumUninitialized(UncompressedSize);
		if (!FCompression::UncompressMemory(NAME_Zlib, Uncompressed.GetData(), UncompressedSize, Compressed.GetData() + 6, Compressed.Num() - 6)) // 0x1410db8f0
		{
			UE_LOG(LogA2ReplaySystem, Error, TEXT("Failed to decompress file: %s"), *Path); // :689, record 0x148679490
			return false;
		}
		if (!FFileHelper::SaveArrayToFile(Uncompressed, *UncompressedPath, &IFileManager::Get(), 0)) // 0x141101ec0
		{
			UE_LOG(LogA2ReplaySystem, Error, TEXT("Failed to save uncompressed file: %s"), *UncompressedPath); // :695, record 0x1486794f0
			return false;
		}
		OutPath = UncompressedPath;
		return true;
	}
}

// 0x14546d5e0[22284]
// CL 31419 0x1454fba40
bool UReplayBuffer::LoadFromFile(const FString& Path, bool bLoadIntoMemory, float MinFrameInterval)
{
	UE_LOG(LogA2ReplaySystem, Log, TEXT("Loading replay from %s"), *Path); // ReplayBuffer.cpp:682
	Buffer.Empty(); // 0x140fdd050
	if (!FPlatformFileManager::Get().GetPlatformFile().FileExists(*Path)) // 0x141026010 / 0x14102acc0, vtable +0x78
	{
		UE_LOG(LogA2ReplaySystem, Error, TEXT("File does not exist: %s"), *Path); // ReplayBuffer.cpp:689
		return false;
	}
	FString ResolvedPath = Path;
	DecompressReplayFileIfNeeded(Path, ResolvedPath); // 0x1454f31b0 (keeps Path when not compressed)
	FileName = ResolvedPath; // +0x1F0
	if (bLoadIntoMemory)
	{
		bIsInMemory = true;
		FFileHelper::LoadFileToArray(Buffer, *ResolvedPath, 0); // 0x1410f8090
		MaxBufferSize = (uint32)Buffer.Num(); // +0x78 = Buffer.Num
	}
	else
	{
		bIsInMemory = false;
		FileReader.Reset(IFileManager::Get().CreateFileReader(*ResolvedPath, 0)); // vtable +0x18
		FileReader->Precache(0, FileReader->TotalSize()); // vtable +0x1D8 / +0x30 (no null check in shipping)
	}
	BuildFrameIndex(MinFrameInterval); // 0x145501ae0 (result ignored)
	// TODO(ida31419 stub): 0x1454eae90 then rebuilds the replayed net var state from the net var frames (NetVarChangePositionList;
	// "Total time" / "Removal time" / "Add time" logs, ReplayBuffer.cpp:410-412). Net var frames are not recorded by this reconstruction
	// (see UA2ReplaySystem::Tick). CODE_DEVIATIONS D-31419-STUBS.
	return true;
}

// CL 31419 0x1454f7410 (ReplayBuffer.cpp:132): the version byte of the frame at Offset (header: uint16 size, uint8 version); the reader is
// left at Offset. Name INFERRED.
uint8 UReplayBuffer::ReadFrameVersion(uint32 Offset)
{
	uint8 Version = 0;
	if (bIsInMemory) // +0x2E9
	{
		MemoryReader.Seek(Offset + 2);
		MemoryReader << Version;
		MemoryReader.Seek(Offset);
		return Version;
	}
	if (FileReader)
	{
		FileReader->Seek(Offset + 2); // vtable +0x1A0
		*FileReader << Version;
		FileReader->Seek(Offset);
		return Version;
	}
	UE_LOG(LogA2ReplaySystem, Error, TEXT("Tried to get type of frame without valid reader"));
	return Version;
}

// CL 31419 0x145501ae0 (0x145473160[22284]). Scans the frame headers: player frames (version < 0x80) get their position and timestamp
// indexed when at least MinFrameInterval seconds after the previous indexed one; net var frames (version >= 0x80, int32 size at +3) go to
// NetVarChangePositionList. In memory, frames newer than version 11 carry an int32 size at +3 (before the ticks); the file reader path
// still reads the uint16 size (shipping). The start / end times are the first and last ticks read; playback starts at the start.
bool UReplayBuffer::BuildFrameIndex(float MinFrameInterval)
{
	if (bIsInMemory && Buffer.Num() == 0)
	{
		return false;
	}
	StartTimestamp = FDateTime(0); // +0x1E0
	auto IndexFrame = [this, MinFrameInterval](uint32 Offset, int64 Ticks)
	{
		if (StartTimestamp.GetTicks() == 0)
		{
			StartTimestamp = FDateTime(Ticks);
		}
		EndTimestamp = FDateTime(Ticks); // +0x1E8
		if (MinFrameInterval != 0.0f && FrameTimestampList.Num() > 0
			&& Ticks - FrameTimestampList.Last().GetTicks() < (int64)FMath::FloorToDouble(10000000.0 / MinFrameInterval + 0.5))
		{
			return;
		}
		FramePositionList.Add(Offset);              // +0x48
		FrameTimestampList.Add(FDateTime(Ticks)); // +0x38
	};

	uint32 Offset = 0;
	if (bIsInMemory)
	{
		while (Offset < (uint32)Buffer.Num())
		{
			const uint8 Version = ReadFrameVersion(Offset);
			if (Version >= 0x80)
			{
				int32 Size = 0;
				MemoryReader.Seek(Offset + 3);
				MemoryReader << Size;
				if (Size == 0)
				{
					break;
				}
				NetVarChangePositionList.Add(Offset); // +0x58
				Offset += Size;
				continue;
			}
			uint32 FrameSize = 0;
			if (ReadFrameVersion(Offset) > 11)
			{
				int32 Size = 0;
				MemoryReader.Seek(Offset + 3);
				MemoryReader << Size;
				if (Size == 0)
				{
					break;
				}
				FrameSize = (uint32)Size;
			}
			else
			{
				uint16 Size = 0;
				MemoryReader.Seek(Offset);
				MemoryReader << Size;
				if (Size == 0)
				{
					break;
				}
				FrameSize = Size;
				MemoryReader.Seek(Offset + 3);
			}
			int64 Ticks = 0;
			MemoryReader << Ticks;
			IndexFrame(Offset, Ticks);
			Offset += FrameSize;
		}
	}
	else if (FileReader)
	{
		while (!FileReader->AtEnd()) // vtable +0x38
		{
			if ((int64)Offset >= FileReader->TotalSize()) // vtable +0x30
			{
				break;
			}
			const uint8 Version = ReadFrameVersion(Offset);
			if (Version >= 0x80)
			{
				int32 Size = 0;
				FileReader->Seek(Offset + 3);
				*FileReader << Size;
				if (Size == 0)
				{
					break;
				}
				NetVarChangePositionList.Add(Offset);
				FileReader->Seek(Offset);
				Offset += Size;
				continue;
			}
			uint16 FrameSize = 0;
			FileReader->Seek(Offset);
			*FileReader << FrameSize;
			if (FrameSize == 0 || (int64)Offset + 3 >= FileReader->TotalSize())
			{
				break;
			}
			int64 Ticks = 0;
			FileReader->Seek(Offset + 3);
			*FileReader << Ticks;
			IndexFrame(Offset, Ticks);
			Offset += FrameSize;
		}
	}
	else
	{
		UE_LOG(LogA2ReplaySystem, Error, TEXT("Tried to read from file, but no file reader available")); // ReplayBuffer.cpp:860
	}
	PlaybackTimestamp = StartTimestamp; // +0x1D8
	return true;
}
