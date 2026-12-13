// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/WorldSubsystem.h"
class UA2SoundComponent;
#include "UA2AudioSubsystem.generated.h"

class UAxSoundComponent;

// shipping size 0x50
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2AudioSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
public:

	UA2AudioSubsystem();

	void RegisterSoundComponent(UAxSoundComponent* SoundComponent);   // shipping 0x14544bfd0 (Add, no uniqueness check)
	void UnregisterSoundComponent(UAxSoundComponent* SoundComponent); // shipping 0x14545b190 (Remove: every occurrence, order kept)
	UPROPERTY()
	TArray<TObjectPtr<UAxSoundComponent>> SoundComponents; // 0x0030
	int32 FramesSinceSort = 0;                  // +0x40 (re-sort by listener distance via sub_1453d1440 after 360 frames)
	int32 UpdateCursor = 0;                     // +0x44 (wrapped to 0 when >= SoundComponents.Num())
	int32 UpdatesThisFrame = 0;                 // +0x48
	int32 MaxUpdatesPerFrame = 50;              // +0x4C

	UFUNCTION(BlueprintCallable, Category="A2")
	static bool IsDriftballGamemode(const FString& SlotID); // thunk 0x14530ff20
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool IsSoccerGamemode(const FString& SlotID); // thunk 0x14530ffc0
	UFUNCTION()
	void OnWorldReady(); // thunk 0x1453100e0
};
