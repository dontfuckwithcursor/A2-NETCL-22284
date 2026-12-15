#include "AA2IntegrityTool.h"
#include "Components/SceneCaptureComponent2D.h"

// ctor 0x14555c1e0
AA2IntegrityTool::AA2IntegrityTool()
{
	AutoCaptureTimer = -1.f;  // +0x2D8 = 0xBF800000
	AutoCaptureDelay = 0.25f; // +0x2DC = 0x3E800000
	SceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("SceneComponent")); // +0x2C8
	SceneComponent->SetMobility(EComponentMobility::Movable); // vtable +0x5A8, edx = 2
	SetRootComponent(SceneComponent);                         // 0x143510cc0
	SceneCaptureComponent2D = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("SceneCaptureComponent")); // +0x2D0
	SceneCaptureComponent2D->SetupAttachment(RootComponent);  // 0x1437e2330
	PrimaryActorTick.bCanEverTick = true;                     // +0x3A |= 6
	PrimaryActorTick.bStartWithTickEnabled = true;
	bReplicates = true;                                       // +0x67 |= 8
	bAlwaysRelevant = true;                                   // +0x64 |= 8
}
#include "AVRPawn.h"

// slot 114, shipping 0x145563420 (AActor::BeginPlay is called directly: AA2WieldableToolBase has no override)
void AA2IntegrityTool::BeginPlay()
{
	Super::BeginPlay(); // 0x1434e8890
	if (AVRPawn* LocalPlayer = AVRPawn::GetLocalPlayer(GetWorld())) // 0x1455b2170
	{
		LocalPlayer->OnClientVersionOfServerOnlySettingsAndSafetyUpdated.AddDynamic(this, &AA2IntegrityTool::UpdatePlayersIfWidgetShown); // +0x1C08
	}
}

// slot 115, shipping 0x14556a640
void AA2IntegrityTool::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	AVRPawn* LocalPlayer = AVRPawn::GetLocalPlayer(GetWorld());
	if (IsValid(LocalPlayer))
	{
		LocalPlayer->OnClientVersionOfServerOnlySettingsAndSafetyUpdated.RemoveDynamic(this, &AA2IntegrityTool::UpdatePlayersIfWidgetShown);
	}
	if (bIsGrabbed) // +0x2C0
	{
		OnReleased(Grabber); // vtable slot 229, +0x2B8
	}
	Super::EndPlay(EndPlayReason); // AActor::EndPlay 0x1434f09d0
}
#include "HAL/FileManager.h"

// native thunk 0x1453225e0
TArray<AActor*> AA2IntegrityTool::CollectFrustumActors(const FMatrix& ViewProjectionMatrix)
{
	// TODO: reconstruct from IDA
	return TArray<AActor*>();
}

// native thunk 0x1453227b0
bool AA2IntegrityTool::DeletePhoto(const FString& CompleteFilePath)
{

	// impl 0x145568f00
	return IFileManager::Get().Delete(*CompleteFilePath, false, false, false); // 0x14100b170
}

// native thunk 0x145322890
// inline in the thunk: the first pair whose name matches (8-byte FName compare) sets OutCategory; untouched when none does.
bool AA2IntegrityTool::FindReportCategoryByName(const TArray<FNameReportCategoryPair>& Pairs, const FName& FindName, EReportCategory& OutCategory)
{
	for (const FNameReportCategoryPair& Pair : Pairs)
	{
		if (Pair.Name == FindName)
		{
			OutCategory = Pair.Category;
			return true;
		}
	}
	return false;
}

// native thunk 0x145322b30
TArray<FIntegrityPhotoData> AA2IntegrityTool::GetPhotoPage(const FString& FilePath, int32 PageIndex, int32 PageSize, bool& OutIsLastPage)
{
	// TODO: reconstruct from IDA
	return TArray<FIntegrityPhotoData>();
}

// native thunk 0x145322e60
TArray<FIntegrityCapturedActor> AA2IntegrityTool::GetProjectedFrustumActors()
{
	// TODO: reconstruct from IDA
	return TArray<FIntegrityCapturedActor>();
}

// native thunk 0x145322ee0
// inline in the thunk: reserved to Pairs.Num(), then each Category (+0x08) in order.
TArray<EReportCategory> AA2IntegrityTool::GetReportCategoryArray(const TArray<FNameReportCategoryPair>& Pairs)
{
	TArray<EReportCategory> Categories;
	Categories.Reserve(Pairs.Num());
	for (const FNameReportCategoryPair& Pair : Pairs)
	{
		Categories.Add(Pair.Category);
	}
	return Categories;
}

// native thunk 0x145323060
// inline in the thunk: reserved to Pairs.Num(), then each Name in order.
TArray<FName> AA2IntegrityTool::GetReportNameArray(const TArray<FNameReportCategoryPair>& Pairs)
{
	TArray<FName> Names;
	Names.Reserve(Pairs.Num());
	for (const FNameReportCategoryPair& Pair : Pairs)
	{
		Names.Add(Pair.Name);
	}
	return Names;
}

// native thunk 0x145324010
void AA2IntegrityTool::SavePhoto(UTextureRenderTarget2D* RenderTarget, const FString& FilePath, const FString& FileName)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145324140
void AA2IntegrityTool::SaveTimeStampedPhoto(UTextureRenderTarget2D* RenderTarget, const FString& FilePath)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145324210
void AA2IntegrityTool::SetPlayerSortingType(const EA2SettingsAndSafetyPlayerSortType Type)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145324290
void AA2IntegrityTool::UpdatePlayers(const TArray<FA2SettingsAndSafetyPlayerEntry>& NewClientVersionOfServerOnlySettingsAndSafety)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145324340
// impl 0x145595910 is `jmp 0x1455956b0` (UpdatePlayers' impl); no widget check in CL 31419
void AA2IntegrityTool::UpdatePlayersIfWidgetShown(const TArray<FA2SettingsAndSafetyPlayerEntry>& SettingsAndSafetyPlayerEntries)
{
	UpdatePlayers(SettingsAndSafetyPlayerEntries);
}

