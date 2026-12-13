// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/WorldSubsystem.h"
#include "UOverlayUISubsystem.generated.h"

class UWebBrowser;

// shipping size 0xA0
UCLASS(Blueprintable, BlueprintType)
class A2_API UOverlayUISubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	// +0x40 non-reflected: Tick 0x145552bc0 only runs while set; Initialize 0x145533360 and HideOverlay 0x1455317a0 clear it,
	// OnOverlayServerUp 0x145522f00 sets it. Name INFERRED.
	bool bOverlayActive = false;

	UPROPERTY(Instanced)
	TObjectPtr<UWebBrowser> Browser; // 0x0048

	// +0x50 non-reflected: the frame buffer of Tick (ctor 0x1453870d0 -> FReplayFrame ctor 0x1454e57f0).
	FReplayFrame LatestFrame;

	UFUNCTION()
	void HandleOnConsoleMessage(const FString& Message, const FString& Source, int32 Line); // thunk 0x145388350

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override;

	// Overlay control used by the spectator pawn's UI toggles (0x1454d1110[22284] / 0x1454d10a0[22284]). Names INFERRED.
	void ReloadOverlay();      // 0x14547b280[22284]: Browser->LoadURL(Browser->GetUrl())
	void ShowOverlay();        // 0x145484750[22284]: probes the overlay URL (HTTP GET), OnOverlayServerUp when it answers
	void HideOverlay();        // 0x1455317a0
	void OnOverlayServerUp();  // 0x145522f00: creates/points the browser widget at the overlay URL and shows it
};
