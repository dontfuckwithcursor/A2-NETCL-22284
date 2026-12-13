// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "HttpRouteHandle.h"
#include "HttpResultCallback.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UAPIServerSubsystem.generated.h"

class ASpectatorCameraManagerPawn;
class IHttpRouter;
class UA2GameUserSettings;
class USpectatorManagerSettings;
struct FHttpServerRequest;

// shipping size 0xD0
UCLASS(Blueprintable, BlueprintType)
class A2_API UAPIServerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<ASpectatorCameraManagerPawn> SpectatorPawn; // 0x0030
	UPROPERTY()
	TObjectPtr<USpectatorManagerSettings> SpectatorSettings; // 0x00C0
	UPROPERTY()
	TObjectPtr<UA2GameUserSettings> GameUserSettings; // 0x00C8

	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // slot 88, 0x1454c5c30
	virtual void Deinitialize() override; // slot 89, 0x1454b8f30

private:
	void StartServer(); // 0x1454d87f0

	// Route handlers (the shipping route lambdas forward [this] to these).
	bool HandleStateRequest(const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete, bool bAllFrames); // 0x1454d9550
	bool HandleLocalPlayerStateRequest(const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete); // 0x1454bd7c0
	bool HandlePlayersPresenceRequest(const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete); // 0x1454cc110
	bool HandleReplaysListRequest(const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete); // 0x1454c6ab0
	bool HandleReplaysDownloadRequest(const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete); // 0x1454ba300
	bool ServeFile(const FString& Root, const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete); // 0x1454d2ef0
	static FString ReplayFrameToJson(const FReplayFrame& Frame); // 0x145516d60

	bool bInitialized = false; // shipping +0x38
	FReplayFrame CurrentFrame;          // shipping +0x40 (FReplayFrame: ctor 0x1454e57f0, dtor 0x145333b40)
	TArray<FReplayFrame> AllFrames;      // shipping +0x90 (FReplayFrame elements, 0x50 bytes each; dtor 0x1453560f0)
	TArray<FHttpRouteHandle> RouteHandles; // shipping +0xA0
	TSharedPtr<IHttpRouter> HttpRouter; // shipping +0xB0
};
