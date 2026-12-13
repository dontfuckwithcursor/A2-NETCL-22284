// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1453560f0): cited-game function CHANGED since CL 22284 (0x145308190); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454aacb0): cited-game function CHANGED since CL 22284 (0x145410fe0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454ab4f0): cited-game function CHANGED since CL 22284 (0x145411da0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454cc110): cited-game function CHANGED since CL 22284 (0x1454384c0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454d87f0): cited-game function CHANGED since CL 22284 (0x145443aa0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454e57f0): cited-game function CHANGED since CL 22284 (0x145454e10); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454f6d70): cited-game function CHANGED since CL 22284 (0x145465700); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454f7550): cited-game function CHANGED since CL 22284 (0x145466080); re-reconstruct from the 31419 binary
// NOTE: Done: Initialize 0x1454c5c30, Deinitialize 0x1454b8f30, StartServer 0x1454d87f0 (port parse, UI folder seed, 8 routes,
// NOTE:   StartAllListeners), ctor defaults (bInitialized=false). Original file: A2\Source\A2\Private\Online\APIServerSubsystem.cpp.
// NOTE: Route handlers (2026-12-07): /ui lambda 0x1454aacb0, /cameras/docs lambda 0x1454ab4f0 (both through ServeFile
// NOTE:   0x1454d2ef0), HandleStateRequest 0x1454d9550, /state/local_player 0x1454bd7c0, /debug/players/presence 0x1454cc110, /replays/list
// NOTE:   0x1454c6ab0, /replays/download 0x1454ba300 are reconstructed. +0x40 CurrentFrame / +0x90 AllFrames are the state buffers.
// NOTE: GetApiPort is an inline from A2\Source\A2\Private\Online\OnlineConstants.h:65/76 in shipping (default port 5420).
// NOTE: The IPlatformFile vtable +0x1E0 call is read as CopyDirectoryTree(Dest, Source, false) from its arguments (slot not verified).
#include "UAPIServerSubsystem.h"
#include "UA2GameUserSettings.h"
#include "USpectatorManagerSettings.h"
#include "Engine/Engine.h"
#include "HAL/PlatformFileManager.h"
#include "GenericPlatform/GenericPlatformFile.h"
#include "HttpPath.h"
#include "HttpRequestHandler.h"
#include "HttpServerModule.h"
#include "HttpServerRequest.h"
#include "IHttpRouter.h"
#include "Misc/CommandLine.h"
#include "Misc/Paths.h"
#include "HttpServerResponse.h"
#include "JsonObjectConverter.h"
#include "Misc/FileHelper.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "UA2ReplaySystem.h"
#include "UA2OnlineRosterSubsystem.h"

namespace
{
	// OnlineConstants.h (inlined in shipping)
	int32 GetApiPort()
	{
		FString PortString;
		if (!FParse::Value(FCommandLine::Get(), TEXT("ApiPort="), PortString))
		{
			UE_LOG(LogTemp, Warning, TEXT("ApiPort isn't set, falling back to default. In the future, set it with -ApiPort=\"Port\""));
			return 5420;
		}
		const int32 Port = FCString::Atoi(*PortString);
		if (Port < 1 || Port > 65535)
		{
			UE_LOG(LogTemp, Error, TEXT("ApiPort isn't valid, falling back to default."));
			return 5420;
		}
		return Port;
	}
}

// slot 88, 0x1454c5c30
void UAPIServerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	StartServer();
	SpectatorSettings = GetMutableDefault<USpectatorManagerSettings>();
	GameUserSettings = Cast<UA2GameUserSettings>(GEngine->GetGameUserSettings());
}

// slot 89, 0x1454b8f30
void UAPIServerSubsystem::Deinitialize()
{
	FHttpServerModule& HttpServerModule = FHttpServerModule::Get();
	for (const FHttpRouteHandle& RouteHandle : RouteHandles)
	{
		const FHttpRouteHandle Handle = RouteHandle;
		if (Handle.IsValid())
		{
			HttpRouter->UnbindRoute(Handle);
		}
	}
	HttpServerModule.StopAllListeners();
	bInitialized = false;
	UE_LOG(LogTemp, Log, TEXT("API server stopped"));
	Super::Deinitialize();
}

// 0x1454d87f0
void UAPIServerSubsystem::StartServer()
{
	FHttpServerModule& HttpServerModule = FHttpServerModule::Get();
	const int32 Port = GetApiPort();

	// Seed the user's custom UI folder (Documents/Another-Axiom/A2/UI) from the packaged example the first time.
	const FString UIPath = FPaths::Combine(FPlatformProcess::UserDir(), TEXT("Another-Axiom"), TEXT("A2"), TEXT("UI"));
	if (!FPaths::DirectoryExists(UIPath))
	{
		const FString ExampleUIPath = FPaths::Combine(FPaths::ProjectContentDir(), TEXT("UI"), TEXT("Spectator"), TEXT("ExampleCustomUI"));
		FPlatformFileManager::Get().GetPlatformFile().CopyDirectoryTree(*UIPath, *ExampleUIPath, false);
	}

	HttpRouter = HttpServerModule.GetHttpRouter(Port);
	if (HttpRouter.IsValid())
	{
		const FHttpRouteHandle UIRoute = HttpRouter->BindRoute(FHttpPath(TEXT("/ui")), EHttpServerRequestVerbs::VERB_GET,
			FHttpRequestHandler::CreateLambda([this, UIPath](const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete)
			{
				// 0x1454aacb0: the user's custom UI folder when SpectatorUseCustomUIDir (+0xC8 -> +0x158), else Content/UI/Spectator/HTML.
				const FString Root = GameUserSettings->SpectatorUseCustomUIDir ? UIPath : FPaths::Combine(FPaths::ProjectContentDir(), TEXT("UI"), TEXT("Spectator"), TEXT("HTML"));
				return ServeFile(Root, Request, OnComplete); // 0x1454d2ef0
			}));
		const FHttpRouteHandle CamerasDocsRoute = HttpRouter->BindRoute(FHttpPath(TEXT("/cameras/docs")), EHttpServerRequestVerbs::VERB_GET,
			FHttpRequestHandler::CreateLambda([this](const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete)
			{
				// 0x1454ab4f0: Content/Scripts/Cameras/Documentation
				return ServeFile(FPaths::Combine(FPaths::ProjectContentDir(), TEXT("Scripts"), TEXT("Cameras"), TEXT("Documentation")), Request, OnComplete);
			}));
		const FHttpRouteHandle StateRoute = HttpRouter->BindRoute(FHttpPath(TEXT("/state")), EHttpServerRequestVerbs::VERB_GET,
			FHttpRequestHandler::CreateLambda([this](const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete)
			{
				return HandleStateRequest(Request, OnComplete, false);
			}));
		const FHttpRouteHandle AllFramesRoute = HttpRouter->BindRoute(FHttpPath(TEXT("/state/all_frames")), EHttpServerRequestVerbs::VERB_GET,
			FHttpRequestHandler::CreateLambda([this](const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete)
			{
				return HandleStateRequest(Request, OnComplete, true);
			}));
		const FHttpRouteHandle LocalPlayerRoute = HttpRouter->BindRoute(FHttpPath(TEXT("/state/local_player")), EHttpServerRequestVerbs::VERB_GET,
			FHttpRequestHandler::CreateLambda([this](const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete)
			{
				return HandleLocalPlayerStateRequest(Request, OnComplete);
			}));
		const FHttpRouteHandle PresenceRoute = HttpRouter->BindRoute(FHttpPath(TEXT("/debug/players/presence")), EHttpServerRequestVerbs::VERB_GET,
			FHttpRequestHandler::CreateLambda([this](const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete)
			{
				return HandlePlayersPresenceRequest(Request, OnComplete);
			}));
		const FHttpRouteHandle ReplaysListRoute = HttpRouter->BindRoute(FHttpPath(TEXT("/replays/list")), EHttpServerRequestVerbs::VERB_GET,
			FHttpRequestHandler::CreateLambda([this](const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete)
			{
				return HandleReplaysListRequest(Request, OnComplete);
			}));
		const FHttpRouteHandle ReplaysDownloadRoute = HttpRouter->BindRoute(FHttpPath(TEXT("/replays/download")), EHttpServerRequestVerbs::VERB_GET,
			FHttpRequestHandler::CreateLambda([this](const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete)
			{
				return HandleReplaysDownloadRequest(Request, OnComplete);
			}));

		RouteHandles = { UIRoute, CamerasDocsRoute, StateRoute, AllFramesRoute, LocalPlayerRoute, PresenceRoute, ReplaysListRoute, ReplaysDownloadRoute };

		HttpServerModule.StartAllListeners();
		bInitialized = true;
		UE_LOG(LogTemp, Log, TEXT("API server started on port = %d"), Port);
	}
	else
	{
		bInitialized = false;
		UE_LOG(LogTemp, Error, TEXT("Failed to start API server on port = %d"), Port);
	}
}

// 0x1454d9550
bool UAPIServerSubsystem::HandleStateRequest(const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete, bool bAllFrames)
{
	UA2ReplaySystem* ReplaySystem = GetWorld()->GetSubsystem<UA2ReplaySystem>(); // vtable +0x188, 0x1453d78b0 (unchecked in shipping)
	FString Json;
	if (bAllFrames)
	{
		ReplaySystem->GetAllFrames(AllFrames, true, true); // 0x1454f7550 into +0x90
		Json = TEXT("{\"frames\":[");
		for (int32 Index = 0; Index < AllFrames.Num(); ++Index)
		{
			Json += ReplayFrameToJson(AllFrames[Index]);
			if (Index < AllFrames.Num() - 1)
			{
				Json += TEXT(",");
			}
		}
		Json += TEXT("]}");
	}
	else
	{
		ReplaySystem->GetLiveFrame(CurrentFrame); // 0x1454f6d70 into +0x40
		Json = ReplayFrameToJson(CurrentFrame);
	}
	if (Json.Equals(TEXT(""), ESearchCase::CaseSensitive))
	{
		return false;
	}
	TUniquePtr<FHttpServerResponse> Response = FHttpServerResponse::Create(Json, TEXT("application/json")); // 0x144a860f0
	Response->Headers.Add(TEXT("Access-Control-Allow-Origin"), { TEXT("*") });
	OnComplete(MoveTemp(Response));
	return true;
}

// 0x1454bd7c0
bool UAPIServerSubsystem::HandleLocalPlayerStateRequest(const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete)
{
	APlayerController* PlayerController = GetWorld()->GetFirstPlayerController(); // 0x144027dc0
	if (PlayerController == nullptr)
	{
		return false;
	}
	FLocalPlayerData Data;
	// pawn (+0x2D8) dereferenced unchecked in shipping; its root (+0x1A8) location, or zero without a root
	USceneComponent* Root = PlayerController->GetPawn()->GetRootComponent();
	Data.position = Root ? Root->GetComponentLocation() : FVector::ZeroVector;
	FString Json;
	if (!FJsonObjectConverter::UStructToJsonObjectString(FLocalPlayerData::StaticStruct(), &Data, Json, 0, 0, 0, nullptr, true)) // 0x141fad3b0
	{
		return false;
	}
	TUniquePtr<FHttpServerResponse> Response = FHttpServerResponse::Create(Json, TEXT("application/json"));
	Response->Headers.Add(TEXT("Access-Control-Allow-Origin"), { TEXT("*") });
	OnComplete(MoveTemp(Response));
	return true;
}

// 0x1454cc110
bool UAPIServerSubsystem::HandlePlayersPresenceRequest(const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete)
{
	UA2OnlineRosterSubsystem* Roster = GetWorld()->GetSubsystem<UA2OnlineRosterSubsystem>(); // world +0x838 collection, unchecked
	FPlayerPresenceResponse Data;
	Data.players = Roster->GetPlayersByPresence();
	FString Json;
	if (!FJsonObjectConverter::UStructToJsonObjectString(FPlayerPresenceResponse::StaticStruct(), &Data, Json, 0, 0, 0, nullptr, true))
	{
		return false;
	}
	OnComplete(FHttpServerResponse::Create(Json, TEXT("application/json")));
	return true;
}

// 0x1454c6ab0
bool UAPIServerSubsystem::HandleReplaysListRequest(const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete)
{
	FReplayListResponse Data;
	Data.replays = UA2ReplaySystem::FindReplayFiles(); // 0x1454f93d0
	FString Json;
	if (!FJsonObjectConverter::UStructToJsonObjectString(FReplayListResponse::StaticStruct(), &Data, Json, 0, 0, 0, nullptr, true))
	{
		return false;
	}
	OnComplete(FHttpServerResponse::Create(Json, TEXT("application/json")));
	return true;
}

// 0x1454ba300
bool UAPIServerSubsystem::HandleReplaysDownloadRequest(const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete)
{
	const FString* FileName = Request.QueryParams.Find(TEXT("file_name")); // request +0x78
	if (FileName == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("Replay download request without a file_name parameter")); // record 0x14866faa8
		OnComplete(FHttpServerResponse::Create(TEXT("No file name specified"), TEXT("text/plain")));
		return true;
	}
	const FString Path = FPaths::Combine(UA2ReplaySystem::GetReplayDirectory(), *FileName); // 0x1454f9290
	TArray<uint8> Data;
	if (!FFileHelper::LoadFileToArray(Data, *Path, 0)) // 0x1430e7c10[22284]
	{
		return false;
	}
	OnComplete(FHttpServerResponse::Create(MoveTemp(Data), TEXT("application/octet-stream"))); // 0x144a85ed0
	return true;
}

// 0x1454d2ef0: serves Root/<request path> ("/index.html" appended when the path has no extension), MIME type from the extension
// (text/html when unknown), 404 with the path as message when the file cannot be read. Always handled.
bool UAPIServerSubsystem::ServeFile(const FString& Root, const FHttpServerRequest& Request, const FHttpResultCallback& OnComplete)
{
	UE_LOG(LogTemp, Log, TEXT("API file request: %s"), *Request.RelativePath.GetPath()); // record 0x14866fb30
	FString Path = FPaths::Combine(Root, Request.RelativePath.GetPath());
	if (FPaths::GetExtension(Request.RelativePath.GetPath(), false).Len() <= 0)
	{
		Path.Append(TEXT("/index.html"), 11);
	}
	TArray<uint8> Data;
	if (FFileHelper::LoadFileToArray(Data, *Path, 0))
	{
		static const TMap<FString, FString> MimeTypes = // function-local static 0x149d7c300
		{
			{ TEXT(".arc"), TEXT("application/octet-stream") }, { TEXT(".avi"), TEXT("video/x-msvideo") },
			{ TEXT(".bin"), TEXT("application/octet-stream") }, { TEXT(".bmp"), TEXT("image/bmp") },
			{ TEXT(".css"), TEXT("text/css") }, { TEXT(".csv"), TEXT("text/csv") },
			{ TEXT(".eot"), TEXT("application/vnd.ms-fontobject") }, { TEXT(".gif"), TEXT("image/gif") },
			{ TEXT(".htm"), TEXT("text/html") }, { TEXT(".html"), TEXT("text/html") },
			{ TEXT(".ico"), TEXT("image/x-icon") }, { TEXT(".jpeg"), TEXT("image/jpeg") },
			{ TEXT(".jpg"), TEXT("image/jpeg") }, { TEXT(".js"), TEXT("application/javascript") },
			{ TEXT(".json"), TEXT("application/json") }, { TEXT(".jsonld"), TEXT("application/ld+json") },
			{ TEXT(".mid"), TEXT("audio/midi") }, { TEXT(".midi"), TEXT("audio/midi") },
			{ TEXT(".mjs"), TEXT("text/javascript") }, { TEXT(".mp3"), TEXT("audio/mpeg") },
			{ TEXT(".mpeg"), TEXT("video/mpeg") }, { TEXT(".oga"), TEXT("audio/ogg") },
			{ TEXT(".ogv"), TEXT("video/ogg") }, { TEXT(".ogx"), TEXT("application/ogg") },
			{ TEXT(".otf"), TEXT("font/otf") }, { TEXT(".png"), TEXT("image/png") },
			{ TEXT(".pdf"), TEXT("application/pdf") }, { TEXT(".rtf"), TEXT("application/rtf") },
			{ TEXT(".svg"), TEXT("image/svg+xml") }, { TEXT(".tif"), TEXT("image/tiff") },
			{ TEXT(".tiff"), TEXT("image/tiff") }, { TEXT(".ttf"), TEXT("font/ttf") },
			{ TEXT(".txt"), TEXT("text/plain") }, { TEXT(".wav"), TEXT("audio/wav") },
			{ TEXT(".weba"), TEXT("audio/webm") }, { TEXT(".webm"), TEXT("video/webm") },
			{ TEXT(".webp"), TEXT("image/webp") }, { TEXT(".woff"), TEXT("font/woff") },
			{ TEXT(".woff2"), TEXT("font/woff2") }, { TEXT(".xhtml"), TEXT("application/xhtml+xml") },
			{ TEXT(".xml"), TEXT("application/xml") }, { TEXT(".zip"), TEXT("application/zip") },
		};
		FString MimeType = TEXT("text/html");
		if (const FString* Found = MimeTypes.Find(FPaths::GetExtension(Path, true)))
		{
			MimeType = *Found;
		}
		OnComplete(FHttpServerResponse::Create(MoveTemp(Data), MimeType));
		return true;
	}
	UE_LOG(LogTemp, Error, TEXT("API file not found: %s"), *Path); // record 0x14866fb78
	OnComplete(FHttpServerResponse::Error(EHttpServerResponseCodes::NotFound, TEXT("404"), Path)); // 0x144a86880
	return true;
}

// 0x145516d60: FReplayFrame as pretty JSON (UStructToJsonObjectString), "{}" (with an error log) when conversion fails.
FString UAPIServerSubsystem::ReplayFrameToJson(const FReplayFrame& Frame)
{
	FString Json;
	if (FJsonObjectConverter::UStructToJsonObjectString(FReplayFrame::StaticStruct(), &Frame, Json, 0, 0, 0, nullptr, true))
	{
		return Json;
	}
	UE_LOG(LogTemp, Error, TEXT("Failed to convert a replay frame to JSON")); // record 0x148679988
	return FString(TEXT("{}"));
}
