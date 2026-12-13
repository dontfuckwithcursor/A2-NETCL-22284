// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AkGameObject.h"
#include "UAxSoundComponent.h"
#include "UA2SoundComponent.generated.h"

class AAxAudioZone;
class AVRPawn;

// shipping size 0x2F0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2SoundComponent : public UAxSoundComponent
{
	GENERATED_BODY()
public:
	// Layout (nfix #1): the A2Stubs UAkGameObject stand-in ends at 0x238, shipping's real parent at 0x240. These bytes stand in
	// for the parent's tail so every member below sits at its shipping offset (asserted in Generated\A2LayoutAsserts.cpp).
	uint8 Pad_0238[1] = {};
	// Stand-in for the parent's byte at +0x239 (in Wwise this is likely UAkGameObject::IsRegisteredWithWwise):
	// BeginPlay sets it after registering the game object, EndPlay clears it.
	bool bRegisteredWithAudioSubsystem = false; // shipping +0x239 (parent)
	uint8 Pad_023A[6] = {};

	UFUNCTION()
	void OnLocalPlayerChangedAudioZone(const TArray<AAxAudioZone*>& NewZoneTree); // thunk 0x14533c4c0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetOcclusionUsingListenerZone(const FString& listenerOcclusionZone); // thunk 0x14533cad0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SubscribeToLocalPlayerChangedAudioZone(); // thunk 0x14533cc70
	UFUNCTION(BlueprintCallable, Category="A2")
	void SubscribeToPlayerEnterExitArena(AVRPawn* Player); // thunk 0x14533cc90

	UA2SoundComponent(const FObjectInitializer& ObjectInitializer); // real Wwise UAkGameObject only has the FObjectInitializer ctor
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** 48-byte entry; same layout as Wwise AkSoundPosition (front, top, position). Struct-relative +0x00/+0x0C/+0x18 (0x14537d736[22284]..76e). */
	struct FA2StationarySoundPosition
	{
		FVector3f OrientationFront;
		FVector3f OrientationTop;
		FVector Position;
	};

	/**
	 * shipping 0x145420fa0. Pushes StationarySoundPositions to the Wwise sound engine (SetMultiplePositions) when the
	 * component moved more than 0.1 on any axis since the last push, or positions were added since then. Entry 0 is
	 * refreshed from the component's forward/up vectors and location first. Returns true when it pushed.
	 * Callers: AAxGameState::Tick (per-frame budget over UA2AudioSubsystem::SoundComponents), UA2SpeakerManagerComponent.
	 */
	bool UpdateMultiplePositions();

	/** shipping 0x14521f640 + sound engine vtable +0x210: register Component as a Wwise game object under Name (the ctors of
	 *  APlayerRenderer, AVRPawn and ADiscEntity name their sound components this way; BeginPlay uses the object name). */
	static void RegisterWwiseGameObject(const UAkGameObject* Component, const char* Name);
	/** sound engine vtable +0x220 */
	static void UnregisterWwiseGameObject(const UAkGameObject* Component);

	// Non-reflected members (shipping offsets; they follow isStationary +0x240 in declaration order)
	uint8 MultiPositionType = 1; // shipping +0x241 (ctor writes 1 = AK MultiPositionType_MultiSources; passed to SetMultiplePositions)
	TArray<FA2StationarySoundPosition> StationarySoundPositions; // shipping +0x248
	FTransform LastSyncedTransform = FTransform::Identity; // shipping +0x260 (component transform at the last push)
	FString OcclusionZone; // shipping +0x2C0
	TArray<FString> OccludingZones; // shipping +0x2D0 (the seven "TKB_*" zones; ctor appends 7 FStrings, a TArray, not a TSet)
	int32 LastSyncedPositionCount = 0; // shipping +0x2E0 (StationarySoundPositions.Num() at the last push)
};
