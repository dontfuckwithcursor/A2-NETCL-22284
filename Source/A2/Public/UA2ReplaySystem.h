// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Subsystems/WorldSubsystem.h"
#include "HAL/CriticalSection.h"
#include "UA2ReplaySystem.generated.h"

class AActor;
class ADiscEntity;
class UA2PlayerEntity;
class UA2SpectatorEntity;
class APlayerRenderer;
class ASpectatorRenderer;
class UA2GameUserSettings;
class UReplayBuffer;
struct FReplayPlaybackOptions;

/**
 * Grows or shrinks a renderer actor pool to Count. It only acts when Class is a valid subclass of T.
 * Shipping has one instantiation per type: APlayerRenderer 0x145451b50[22284], ASpectatorRenderer 0x145451d10[22284], AActor 0x1453d2820[22284].
 * UInstantReplaySubsystem::Tick 0x145514ea0 calls/inlines the same code.
 * The name comes from its behavior.
 */
template<typename T>
void ResizeReplayRendererPool(UWorld* World, int32 Count, TArray<TObjectPtr<T>>& Pool, const TSubclassOf<T>& Class)
{
	if (Class)
	{
		if (Pool.Num() >= Count)
		{
			if (Pool.Num() > Count)
			{
				for (int32 Index = Pool.Num() - 1; Index >= Count; --Index)
				{
					Pool[Index]->Destroy();
					Pool.RemoveAt(Index);
				}
			}
		}
		else
		{
			for (int32 Remaining = Count - Pool.Num(); Remaining != 0; --Remaining)
			{
				FActorSpawnParameters SpawnParams; // 0x144016810
				Pool.Add(World->SpawnActor<T>(Class, SpawnParams)); // UWorld::SpawnActor(Class, nullptr, nullptr, Params) 0x143aabd40
			}
		}
	}
}
// shipping size 0x1E8
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2ReplaySystem : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	// 0x145471380[22284] (thunk to UWorldSubsystem::GetWorld 0x143f71200): the config.serverReplaySettings.enableServerReplays listener that
	// AInstantReplaySubsystemBridge::BeginPlay subscribes; its body only evaluates GetWorld(). CL 31419 0x1454ffb60 (name from the delegate text).
	void OnReplaysEnabledChanged();
	// Non-reflected layout (ctor 0x145333200 zeroes +0x30..+0x77, +0x88..+0xC7, +0xD8/+0xE0, +0x170..+0x1A7; sets +0x7C 0, +0x84 1.0f, +0xD4 1).
	// Recording sources (TickRecording 0x145482110[22284]). Registered by their owners: players 0x1453f2e90[22284]/0x145404120[22284] (UA2PlayerEntity),
	// balls RegisterBall 0x14547b2b0[22284] / UnregisterBall 0x14548d4e0[22284] (ADiscEntity), spectators UA2SpectatorEntity BeginPlay / EndPlay (0x14545b7d0[22284] / 0x14545b190).
	TArray<UA2PlayerEntity*> RecordedPlayers;       // +0x30
	TArray<ADiscEntity*> RecordedBalls;             // +0x40
	TArray<UA2SpectatorEntity*> RecordedSpectators; // +0x50
	// Renderer classes copied from the UReplaySubsystemSettings CDO in OnWorldBeginPlay 0x1455010f0 (settings +0x38/+0x40/+0x48).
	TSubclassOf<APlayerRenderer> PlayerRendererClass; // shipping +0x60
	TSubclassOf<ASpectatorRenderer> SpectatorRendererClass; // shipping +0x68
	TSubclassOf<AActor> BallRendererClass; // shipping +0x70
	TSubclassOf<AActor> BeaconRendererClass; // CL 31419 +0x80 (OnWorldBeginPlay 0x1455010f0: settings +0x50 BeaconRendererBP)
	bool bTickStarted = false; // CL 31419 +0x60 (Tick 0x145514bf0 runs its first-tick block while clear, then sets it). Name INFERRED.
	bool bInitialized = false;     // +0x78 (Initialize 0x1454fa1a0 sets it)
	float Unknown7C = 0.f; // +0x7C min frame interval (seconds); (ctor 0): LoadReplay 0x14546dce0[22284] / the replay window pass it to UReplayBuffer::LoadFromFile
	float ReplayFileSaveRate = 0.f; // +0x80 (OnWorldBeginPlay: 1 / UA2GameUserSettings::ReplayFileSaveInterval; not set by the ctor)
	float BallRendererScale = 1.f; // shipping +0x84 (ctor 0x145333200: 1.0f; ApplyFrame multiplies FReplayBall::Size by it)

	UPROPERTY()
	TArray<TObjectPtr<UReplayBuffer>> PlaybackReplays; // 0x0098
	UPROPERTY()
	TArray<TObjectPtr<APlayerRenderer>> PlayerRenderers; // 0x00A8
	UPROPERTY()
	TArray<TObjectPtr<ASpectatorRenderer>> SpectatorRenderers; // 0x00B8
	UPROPERTY()
	TArray<TObjectPtr<AActor>> BallRenderers; // 0x00C8

	// Non-reflected: renderers handed out this frame (pool sizes for the next frame's resize). Tick resets them.
	int32 NumPlayerRenderersUsed = 0; // shipping +0xC8
	int32 NumSpectatorRenderersUsed = 0; // shipping +0xCC
	int32 NumBallRenderersUsed = 0; // shipping +0xD0
	int32 NumBeaconRenderersUsed = 0; // CL 31419 +0xF4 (ball frames of Type 9 go to BeaconRenderers)

	bool bLogRecordingStart = true; // +0xD4 (ctor 1; StartRecordingToFile logs "Starting replay recording" when set)
	TArray<FString> UnknownD8;      // +0xD8 (OnWorldBeginPlay assigns the TArray<FString> returned by 0x1454f93d0; role not decoded)
	UPROPERTY()
	TArray<TObjectPtr<AActor>> BeaconRenderers; // 0x00D8

	UPROPERTY()
	TObjectPtr<UReplayBuffer> LiveBuffer; // 0x0110

	FCriticalSection RecordingLock; // +0xF0 (ctor: InitializeCriticalSection + spin count 4000; TickRecording holds it)

	UPROPERTY()
	TObjectPtr<UReplayBuffer> ReplayWriteFile; // 0x0140

	FReplayFrame RecordingFrame;      // +0x120 (filled each TickRecording; Record* UFUNCTIONs write its GameState)
	uint64 LastRecordFrameCounter = 0; // +0x170 (TickRecording: GFrameCounter of the previous call; the first call records nothing)
	uint64 Unknown178 = 0;            // +0x178
	float FileSaveAccumulator = 0.f;  // +0x180 (seconds since the last frame written to ReplayWriteFile)
	FString NextReplayFileName;       // +0x188 (StopRecordingToFile 0x145485d80[22284] stores GetNewReplayFileName(); no reader found yet)
	FString Pad_0198;                 // +0x198 the replay window's "Read" path (DrawReplayWindow 0x14547c950[22284]); name kept for Generated/A2LayoutAsserts.cpp

	UPROPERTY()
	TObjectPtr<UA2GameUserSettings> GameUserSettings; // 0x01E0
	// CL 31419 +0x1B0 (non-reflected): row names of the ColorPreset items in the "BundleDefaultInventory" bundle; rebuilt by
	// CacheDefaultColorPresets 0x1454f69c0 from OnWorldBeginPlay. Name INFERRED.
	TArray<FName> DefaultColorPresets;

	/** The single live instance (global 0x149d7c3e0, set by Initialize; read by 0x1454f3410). */
	static UA2ReplaySystem* Instance;

	// USubsystem / UWorldSubsystem overrides
	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // 0x1454fa1a0
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;                  // 0x1455010f0
	/** CL 31419 0x1454f69c0 (name INFERRED): fills DefaultColorPresets from the item catalog. */
	void CacheDefaultColorPresets();

	/** 0x14547b2b0[22284]: RecordedBalls.Add(Ball). Name inferred. */
	void RegisterBall(ADiscEntity* Ball);
	/** 0x14548d4e0[22284]: RecordedBalls.Remove(Ball). Name inferred. */
	void UnregisterBall(ADiscEntity* Ball);
	/** 0x1453f2e90[22284] (COMDAT-folded with other "Add to array at +0x30" members): RecordedPlayers.Add(Player) (plain Add, not AddUnique). Name inferred. */
	void RegisterPlayer(UA2PlayerEntity* Player);
	/** 0x145404120[22284] (COMDAT-folded, array at +0x30): RecordedPlayers.Remove(Player). Name inferred. */
	void UnregisterPlayer(UA2PlayerEntity* Player);
	/** 0x1447d4940 (A2ReplaySystem.cpp:387): starts writing frames to FileName through a new file-based UReplayBuffer. Name inferred. */
	void StartRecordingToFile(const FString& FileName);
	/** 0x145484fb0[22284]: StartRecordingToFile(GetNewReplayFileName()), when MaximumReplayDuration is exceeded. Name inferred. */
	void RestartRecordingToFile();
	/** 0x145485d80[22284] (A2ReplaySystem.cpp:411): closes the file writer and drops ReplayWriteFile. Name inferred. */
	void StopRecordingToFile();
	/** 0x14546dce0[22284]: creates a playback UReplayBuffer for the file at Path and starts playing it. Name inferred. */
	void LoadReplay(const FString& Path);
	/** 0x1454f6d70: under RecordingLock, LiveBuffer->GetFrameAtTimestamp(LiveBuffer->PlaybackTimestamp, OutFrame, false). Name inferred. */
	bool GetLiveFrame(FReplayFrame& OutFrame);
	/** 0x1454f7550: under RecordingLock, OutFrames = {live frame (bLive; fails when it cannot be read)} + {current frame of every playback replay
	 *  (bPlayback, interpolated)}. Used by the /state/all_frames API route. Name inferred. */
	bool GetAllFrames(TArray<FReplayFrame>& OutFrames, bool bLive, bool bPlayback);
	/** 0x1454f9290: <UserDir>/Another Axiom/A2/Replays. Name inferred. */
	static FString GetReplayDirectory();
	/** 0x145468100[22284]: <replay dir>/<UtcNow %Y-%m-%d_%H-%M-%S>.a2replay. Name inferred. */
	static FString GetNewReplayFileName();
	/** 0x1454f93d0 (A2ReplaySystem.cpp:516 "List replays"): file names matching "*.a2replay*" in the replay dir. Name inferred. */
	static TArray<FString> FindReplayFiles();

	/** 0x14547c950[22284]: the "Gameplay/Replay (F6)" ImGui window (GImGuiPath_GameplayReplay). Name inferred. */
	void DrawReplayWindow();
	/** 0x145487560[22284]: per-frame tick, called from AAxGameState::Tick. Name inferred. */
	void Tick(float DeltaTime);
	/** 0x145482110[22284]: recorder step called by Tick (live buffer every frame, file buffer at ReplayFileSaveInterval). Name inferred. */
	void TickRecording(float DeltaTime);
	/** 0x145483e50[22284]: pushes one decoded frame to the renderer pools (A2ReplaySystem.cpp:147). Name inferred. */
	void ApplyFrame(const FReplayFrame& Frame, const FReplayPlaybackOptions& Options);
	/**
	 * 0x14548be10[22284]: converts a recorded player into the replicated-data / cosmetics fragments that APlayerRenderer::PushReplicatedState
	 * consumes (resets both outputs to their defaults first). Callers: ApplyFrame and UInstantReplaySubsystem::Tick. Name inferred.
	 */
	static void BuildRendererState(const FReplayPlayer& Player, FReplicatedFrequentData& OutData, FReplicatedClimbingData& OutClimbData, FA2PlayerCosmeticsFragment& OutCosmetics);
};

#if !WITH_CASE_PRESERVING_NAME
// static_assert(STRUCT_OFFSET(UA2ReplaySystem, RecordedPlayers) == 0x30, "UA2ReplaySystem layout");  // TODO(31419 layout): 22284 value, not re-derived (class layout changed non-uniformly); re-derive from the 31419 binary and re-enable
// static_assert(STRUCT_OFFSET(UA2ReplaySystem, PlayerRendererClass) == 0x60, "UA2ReplaySystem layout");  // TODO(31419 layout): 22284 value, not re-derived (class layout changed non-uniformly); re-derive from the 31419 binary and re-enable
// static_assert(STRUCT_OFFSET(UA2ReplaySystem, bInitialized) == 0x78, "UA2ReplaySystem layout");  // TODO(31419 layout): 22284 value, not re-derived (class layout changed non-uniformly); re-derive from the 31419 binary and re-enable
// static_assert(STRUCT_OFFSET(UA2ReplaySystem, BallRendererScale) == 0x84, "UA2ReplaySystem layout");  // TODO(31419 layout): 22284 value, not re-derived (class layout changed non-uniformly); re-derive from the 31419 binary and re-enable
static_assert(STRUCT_OFFSET(UA2ReplaySystem, PlaybackReplays) == 0x98, "UA2ReplaySystem layout");
// static_assert(STRUCT_OFFSET(UA2ReplaySystem, NumPlayerRenderersUsed) == 0xC8, "UA2ReplaySystem layout");  // TODO(31419 layout): 22284 value, not re-derived (class layout changed non-uniformly); re-derive from the 31419 binary and re-enable
// static_assert(STRUCT_OFFSET(UA2ReplaySystem, bLogRecordingStart) == 0xD4, "UA2ReplaySystem layout");  // TODO(31419 layout): 22284 value, not re-derived (class layout changed non-uniformly); re-derive from the 31419 binary and re-enable
// static_assert(STRUCT_OFFSET(UA2ReplaySystem, UnknownD8) == 0xD8, "UA2ReplaySystem layout");  // TODO(31419 layout): 22284 value, not re-derived (class layout changed non-uniformly); re-derive from the 31419 binary and re-enable
static_assert(STRUCT_OFFSET(UA2ReplaySystem, LiveBuffer) == 0x110, "UA2ReplaySystem layout");
// static_assert(STRUCT_OFFSET(UA2ReplaySystem, RecordingLock) == 0xF0, "UA2ReplaySystem layout");  // TODO(31419 layout): 22284 value, not re-derived (class layout changed non-uniformly); re-derive from the 31419 binary and re-enable
static_assert(STRUCT_OFFSET(UA2ReplaySystem, ReplayWriteFile) == 0x140, "UA2ReplaySystem layout");
// static_assert(STRUCT_OFFSET(UA2ReplaySystem, RecordingFrame) == 0x120, "UA2ReplaySystem layout");  // TODO(31419 layout): 22284 value, not re-derived (class layout changed non-uniformly); re-derive from the 31419 binary and re-enable
// static_assert(STRUCT_OFFSET(UA2ReplaySystem, LastRecordFrameCounter) == 0x170, "UA2ReplaySystem layout");  // TODO(31419 layout): 22284 value, not re-derived (class layout changed non-uniformly); re-derive from the 31419 binary and re-enable
// static_assert(STRUCT_OFFSET(UA2ReplaySystem, FileSaveAccumulator) == 0x180, "UA2ReplaySystem layout");  // TODO(31419 layout): 22284 value, not re-derived (class layout changed non-uniformly); re-derive from the 31419 binary and re-enable
// static_assert(STRUCT_OFFSET(UA2ReplaySystem, NextReplayFileName) == 0x188, "UA2ReplaySystem layout");  // TODO(31419 layout): 22284 value, not re-derived (class layout changed non-uniformly); re-derive from the 31419 binary and re-enable
static_assert(STRUCT_OFFSET(UA2ReplaySystem, GameUserSettings) == 0x1E0, "UA2ReplaySystem layout");
static_assert(sizeof(UA2ReplaySystem) == 0x1E8, "UA2ReplaySystem size");
#endif

