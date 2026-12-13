// @reconstructed (CL 31419)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
// CL 31419 moved the stationary-position / occlusion-zone state and the Wwise position push from UA2SoundComponent (CL 22284) into this
// class; UA2SoundComponent adds no members (both are 0x2F0).
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AkGameObject.h"
#include "UObject/NoExportTypes.h"
#include "UAxSoundComponent.generated.h"

class UAkAudioEvent;
class UAkRoomComponent;
class UAkSwitchValue;

// shipping size 0x2F0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UAxSoundComponent : public UAkGameObject
{
	GENERATED_BODY()

public:
	// Stand-in for the parent's byte at +0x251 (likely UAkGameObject::IsRegisteredWithWwise): BeginPlay sets it after registering the game
	// object, EndPlay clears it, the room update reads it. CL 22284 had it at +0x239 (the Wwise parent grew by 0x18).
	bool bRegisteredWithAudioSubsystem = false; // shipping +0x251 (parent)

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool isStationary = false; // 0x0258
	UPROPERTY()
	TWeakObjectPtr<UAkRoomComponent> CurrentRoom; // 0x025C

	UFUNCTION(BlueprintCallable, Category="A2")
	void AddAdditionalStationarySoundPosition(const FVector& positionRelativeToWorld, const FVector& fwdVector, const FVector& upVector); // thunk 0x14535ce10
	UFUNCTION(BlueprintCallable, Category="A2")
	FString GetOcclusionZone(); // thunk 0x14535d700
	UFUNCTION(BlueprintCallable, Category="A2")
	int32 PostAkEventWithOffsetInSeconds(UAkAudioEvent* EventToPlay, float OffsetInSeconds); // thunk 0x14535dbd0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetOcclusionZone(const FString& zoneName); // thunk 0x14535e040
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	void SetSwitch(UAkSwitchValue* SwitchValue, const FString& SwitchGroup, const FString& SwitchState); // thunk 0x14535e250
	UFUNCTION(BlueprintCallable, Category="A2")
	bool UpdatePositionAndOrientation(); // thunk 0x14535ec00

	UAxSoundComponent(const FObjectInitializer& ObjectInitializer); // ctor 0x1453e2450 (real Wwise UAkGameObject only has the FObjectInitializer ctor)
	virtual void BeginPlay() override; // slot 118, 0x1453ec3f0
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 119, 0x1453f7e70

	/** 48-byte entry; same layout as Wwise AkSoundPosition (front, top, position). */
	struct FA2StationarySoundPosition
	{
		FVector3f OrientationFront;
		FVector3f OrientationTop;
		FVector Position;
	};

	/** shipping 0x14521f640 + sound engine vtable +0x210: register Component as a Wwise game object under Name (the ctors of
	 *  APlayerRenderer, AVRPawn and ADiscEntity name their sound components this way; BeginPlay uses the object name). */
	static void RegisterWwiseGameObject(const UAkGameObject* Component, const char* Name);
	/** sound engine vtable +0x220 */
	static void UnregisterWwiseGameObject(const UAkGameObject* Component);

	/** shipping 0x145421730 (name INFERRED): keeps CurrentRoom / the Wwise spatial-audio room of this game object in step with Location. */
	void UpdateSpatialAudioRoom(const FVector& Location);
	/** shipping 0x145409e20: TransformUpdated listener bound by BeginPlay for stationary sounds (forwards to UpdatePositionAndOrientation). */
	void HandleTransformUpdated(USceneComponent* UpdatedComponent, EUpdateTransformFlags UpdateTransformFlags, ETeleportType Teleport);

	// Non-reflected members (shipping offsets; ctor 0x1453e2450)
	uint8 MultiPositionType = 1; // shipping +0x264 (1 = AK MultiPositionType_MultiSources; passed to SetMultiplePositions)
	TArray<FA2StationarySoundPosition> StationarySoundPositions; // shipping +0x268 (ctor reserves 4 and adds one entry)
	int32 LastSyncedPositionCount = 0; // shipping +0x278 (StationarySoundPositions.Num() at the last push)
	FTransform LastSyncedTransform = FTransform::Identity; // shipping +0x280 (component transform at the last push)
	FString OcclusionZone; // shipping +0x2E0 ("Default_Zone" from BeginPlay)
};
