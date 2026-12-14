// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145346700): owned function CHANGED since CL 22284 (0x1452fe390); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1452ffab0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145405ff0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145407940); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145408b30); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145408dc0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454a5a10): owned function CHANGED since CL 22284 (0x14540ae10); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14540e6d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145410ea0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1454168e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145421b40); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145421bd0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454c0280): cited-game function CHANGED since CL 22284 (0x1454280a0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454c0690): cited-game function CHANGED since CL 22284 (0x1454283d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14542b980); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454c8880): cited-game function CHANGED since CL 22284 (0x145433eb0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454c8900): cited-game function CHANGED since CL 22284 (0x1454341b0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454346c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145436cb0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done: GetSearchResults (0x1454c0280), HandleButtonPressed (0x1454c0e90), MakeCleanStationName (0x1454c7f70),
// NOTE:   OnApproachBoxBeginOverlap (0x1454c8880), OnApproachBoxEndOverlap (0x1454c8900).
// NOTE:   GetSortedStationNames (0x1454c0690: mode 1 IntroSort 0x145408dc0[22284] with FName::Compare < 0, mode 0 IntroSort 0x145408b30[22284] with predicate
// NOTE:   0x145410ea0[22284] on a map copy 0x14540e6d0[22284]), BeginPlay 0x1454168e0[22284], EndPlay 0x145421bd0[22284], handlers 0x145436cb0[22284] / 0x1454346c0[22284] / 0x14542b980[22284].
// NOTE: ctor 0x1454a5a10 (mc #47): RefreshTiming 5, no tick; +0x2D8..+0x2EF are the three delegate handles bound by BeginPlay.
// NOTE: slots 227/228 are not overridden in shipping (AA2KioskActor 0x145441d10 / 0x145453c30).
// NOTE: Log text/lines from A2\Source\A2\Private\Online\A2StationBrowser.cpp (192, 200, 215), LogTemp Warning.
#include "AA2StationBrowser.h"
#include "A2Log.h"
#include "AVRPawn.h"
#include "UA2SessionSubsystem.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "Components/PrimitiveComponent.h"
#include "Components/BoxComponent.h"
#include "UA2AuthSubsystem.h"
#include "UClientProgression.h"
#include "UA2PlayerQuestComponent.h"
#include "UA2FeatureFlagSubsystem.h"
#include "Engine/Engine.h"
#include "Misc/NetworkVersion.h"
#include "Algo/Sort.h"

// Shipping layout only (editor targets use case-preserving FNames, which shift every member).
#if !WITH_CASE_PRESERVING_NAME
// static_assert(STRUCT_OFFSET(AA2StationBrowser, PlatformLoginHandle) == 0x2D8 && STRUCT_OFFSET(AA2StationBrowser, SessionsMap) == 0x2F0, "AA2StationBrowser: shipping +0x2D8 / +0x2F0");  // TODO(31419 layout): 22284 value, not re-derived (class layout changed non-uniformly); re-derive from the 31419 binary and re-enable
#endif
// shipping 0x1454a5a10 (ictor 0x145344080). Default ctor: calls AA2KioskActor() 0x14542a710 with `this` only.
// The subobjects (RootScene, PlayerCanInteractBox, Widget) all come from the AA2KioskActor ctor.
AA2StationBrowser::AA2StationBrowser()
{
	RefreshTiming = 5.0f;                  // +0x344 = 0x40A00000
	PrimaryActorTick.bCanEverTick = false; // +0x3A &= ~0x02
	// The rest is member default construction: TOptional ChangelistFilter (+0x2CC = 0), SearchTimerHandle (+0x2D0 = 0),
	// SessionsMap (+0x2F0..+0x33F: empty TMap, bit array MaxBits 0x80, FirstFreeIndex -1), bSearchEnabled/bSearchInProgress (word +0x340 = 0).
	// +0x2D8 / +0x2E0 / +0x2E8: PlatformLoginHandle / EOSLoginHandle / SessionSearchHandle (zeroed FDelegateHandles).
}
// 0x1454168e0[22284]
void AA2StationBrowser::BeginPlay()
{
	Super::BeginPlay(); // AA2KioskActor::BeginPlay 0x145434520
	bSearchEnabled = false;
	bSearchInProgress = false;

	// GEngine->GetEngineSubsystem<UA2FeatureFlagSubsystem>() (0x1454254a0) -> GetFeatureFlag("IsLanEventBuild") (0x1453c6d80)
	FA2FeatureFlag LanEventFlag;
	GEngine->GetEngineSubsystem<UA2FeatureFlagSubsystem>()->GetFeatureFlag(FName(TEXT("IsLanEventBuild")), LanEventFlag);
	bool bVisible;
	if (LanEventFlag.Defined && LanEventFlag.BoolVal)
	{
		bVisible = false;
	}
	else
	{
		UA2SessionSubsystem* SessionSubsystem = GetGameInstance()->GetSubsystem<UA2SessionSubsystem>(); // 0x145497fb0
		UA2AuthSubsystem* AuthSubsystem = GetGameInstance()->GetSubsystem<UA2AuthSubsystem>();          // 0x1454256d0
		OnClientNetCLUpdated(UA2SessionSubsystem::GetNetworkCompatibleChangelistPure(), FNetworkVersion::GetLocalNetworkVersion(true));
		PlatformLoginHandle = AuthSubsystem->OnPlatformLoginFlowComplete.AddUObject(this, &AA2StationBrowser::OnPlatformLoginComplete); // +0x90
		EOSLoginHandle = AuthSubsystem->OnEOSLoginFlowComplete.AddUObject(this, &AA2StationBrowser::OnEOSLoginComplete);                // +0x40
		SessionSearchHandle = SessionSubsystem->OnA2SessionSearchComplete.AddUObject(this, &AA2StationBrowser::OnSessionSearchComplete); // +0x48
		if (AuthSubsystem->bEOSLoggedIn) // +0x173
		{
			SetSearchText(TEXT("EOS Auth Success, Search beginning"));
			GetGameInstance()->GetSubsystem<UA2SessionSubsystem>()->FindSessions();
			bSearchEnabled = true;
			bSearchInProgress = true;
		}
		bVisible = true;
	}
	RootComponent->SetVisibility(bVisible, true); // 0x1437e13f0 (propagation 2)

	PlayerCanInteractBoxComponent->OnComponentBeginOverlap.AddDynamic(this, &AA2StationBrowser::OnApproachBoxBeginOverlap); // 0x1453e7240
	PlayerCanInteractBoxComponent->OnComponentEndOverlap.AddDynamic(this, &AA2StationBrowser::OnApproachBoxEndOverlap);     // 0x1453e72e0
}
// 0x145421bd0[22284]
void AA2StationBrowser::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason); // AActor::EndPlay 0x1434f09d0
	bSearchEnabled = false;
	bSearchInProgress = false;
	UA2SessionSubsystem* SessionSubsystem = GetGameInstance()->GetSubsystem<UA2SessionSubsystem>();
	UA2AuthSubsystem* AuthSubsystem = GetGameInstance()->GetSubsystem<UA2AuthSubsystem>();
	if (PlatformLoginHandle.IsValid())
	{
		AuthSubsystem->OnPlatformLoginFlowComplete.Remove(PlatformLoginHandle);
	}
	if (EOSLoginHandle.IsValid())
	{
		AuthSubsystem->OnEOSLoginFlowComplete.Remove(EOSLoginHandle);
	}
	if (SessionSearchHandle.IsValid())
	{
		SessionSubsystem->OnA2SessionSearchComplete.Remove(SessionSearchHandle);
	}
}
// Slots 227 / 228: the shipping vtable keeps AA2KioskActor's 0x145441d10 / 0x145453c30 (no override).
void AA2StationBrowser::OnPlayerStoppedInteracting()
{
	Super::OnPlayerStoppedInteracting();
}
void AA2StationBrowser::OnPlayerStartedInteracting()
{
	Super::OnPlayerStartedInteracting();
}
// 0x145436cb0[22284]
void AA2StationBrowser::OnPlatformLoginComplete(bool bWasSuccess, const FString& Error)
{
	SetSearchText(bWasSuccess ? TEXT("Platform Auth Success, EOS Auth pending") : TEXT("Platform Auth Failed, are you entitled to this game on this platform?"));
}
// 0x1454346c0[22284]
void AA2StationBrowser::OnEOSLoginComplete(bool bWasSuccess, const FString& Error)
{
	if (bWasSuccess)
	{
		SetSearchText(TEXT("EOS Auth Success, Search beginning"));
		GetGameInstance()->GetSubsystem<UA2SessionSubsystem>()->FindSessions();
		bSearchEnabled = true;
		bSearchInProgress = true;
	}
	else
	{
		SetSearchText(TEXT("EOS Auth failed--something is probably incorrectly configured."));
	}
}
// 0x14542b980[22284]
void AA2StationBrowser::OnSessionSearchComplete(bool bWasSuccessful, const TArray<FA2SessionSearchResult>& SearchResults)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}
// native thunk 0x1453479e0
bool AA2StationBrowser::CompareStationData(const FA2SessionSearchResult& A, const FA2SessionSearchResult& B, EA2StationSortingMode SortingMode)
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x145347b70
bool AA2StationBrowser::CompareStationData_DistrictPop(const FA2SessionSearchResult& A, const FA2SessionSearchResult& B, const FString& DistrictString)
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x145347d20
FString AA2StationBrowser::GetRegionCodeFromRawRegion(const FString& RawRegionString)
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x145347e00, impl 0x1454c0280
void AA2StationBrowser::GetSearchResults()
{
	if (!bSearchEnabled || bSearchInProgress)
	{
		return;
	}
	SetSearchText(TEXT("Refreshing Station List..."));
	UA2SessionSubsystem* SessionSubsystem = GetGameInstance()->GetSubsystem<UA2SessionSubsystem>();
	if (SessionSubsystem != nullptr)
	{
		if (ChangelistFilter.IsSet())
		{
			SessionSubsystem->FindSessionsInCL(ChangelistFilter.GetValue());
		}
		else
		{
			SessionSubsystem->FindSessions();
		}
		bSearchInProgress = true;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("A2Log: A2SessionSubsystem not found in AA2StationBrowser"));
	}
}

// native thunk 0x145347e20
TArray<FA2SessionSearchResult> AA2StationBrowser::GetSortedStationData(const TArray<FA2SessionSearchResult>& StationData, EA2StationSortingMode SortingMode)
{
	// TODO: reconstruct from IDA
	return TArray<FA2SessionSearchResult>();
}

// native thunk 0x145348070, impl 0x1454c0690
TArray<FName> AA2StationBrowser::GetSortedStationNames(const TMap<FName, FA2SessionSearchResult>& ButtonNameToSessionMap, EA2StationSortingMode SortingMode)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
	return {};
}

// native thunk 0x145348220, impl 0x1454c0e90
void AA2StationBrowser::HandleButtonPressed(const FString& ButtonVal)
{
	const TCHAR* Message;
	const FA2SessionSearchResult* StationData = SessionsMap.Find(ButtonVal); // +0x350 (0x145496da0)
	if (StationData == nullptr)
	{
		UE_LOG(LogA2, Warning, TEXT("AA2StationBrowser::HandleButtonPressed(\"%s\") not found in SessionsMap."), *ButtonVal); // A2StationBrowser.cpp:350
		Message = TEXT("Failed to join station.  Station not found in session map.");
	}
	else
	{
		// TravelToStation (thunk 0x145348a30) inlined, its message routed to SetJoinMessageText below.
		UE_LOG(LogA2, Warning, TEXT("AA2StationBrowser::TravelToStation(\"%s\"). Joining..."), *StationData->Name); // A2StationBrowser.cpp:320
		if (UGameInstance* GameInstance = GetGameInstance()) // 0x1434f8f10
		{
			if (UA2SessionSubsystem* SessionSubsystem = GameInstance->GetSubsystem<UA2SessionSubsystem>()) // 0x145497fb0
			{
				Message = SessionSubsystem->A2JoinSession(FA2SessionSearchResult(*StationData), false) // copy 0x145338ac0, 0x1454ac000
					? TEXT("")
					: TEXT("Failed to join station.  Invalid attempt.");
			}
			else
			{
				Message = TEXT("Failed to join station.  Subsystem error.");
			}
		}
		else
		{
			Message = TEXT("Failed to join station.  Game instance error.");
		}
	}
	SetJoinMessageText(FString(Message)); // BlueprintImplementableEvent thunk 0x1453465a0
}

// native thunk 0x1453482c0, impl 0x1454c8880
void AA2StationBrowser::OnApproachBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (!IsValid(Pawn) || !Pawn->IsLocallyControlled() || static_cast<USceneComponent*>(OtherComp) != Pawn->GetRootComponent())
	{
		return;
	}
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(SearchTimerHandle, this, &AA2StationBrowser::GetSearchResults, RefreshTiming, true, 0.01f);
	}
}

// native thunk 0x145348520, impl 0x1454c8900
void AA2StationBrowser::OnApproachBoxEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (!IsValid(Pawn) || !Pawn->IsLocallyControlled() || static_cast<USceneComponent*>(OtherComp) != Pawn->GetRootComponent())
	{
		return;
	}
	if (UWorld* World = GetWorld())
	{
		FTimerManager& TimerManager = World->GetTimerManager();
		if (TimerManager.IsTimerActive(SearchTimerHandle))
		{
			TimerManager.ClearTimer(SearchTimerHandle);
		}
	}
}

// native thunk 0x1453486a0
void AA2StationBrowser::QuickTravelAnyStation(const FString& RegionCode)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145348970
void AA2StationBrowser::SetKioskActive(bool bEnable)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145348a00
bool AA2StationBrowser::ShouldUseCoreAsDefaultFleet() const
{

	// impl 0x1454d6d90: Core is the default fleet once any of three quests is completed
	FGuid QuestA;
	if (!FGuid::Parse(TEXT("4E7AB3BD45BEBBD733AA1C97450C5461"), QuestA)) // 0x1410fbde0
	{
		QuestA = FGuid();
	}
	FGuid QuestB;
	if (!FGuid::Parse(TEXT("145641384C278E22EFFEC2B62C638F77"), QuestB))
	{
		QuestB = FGuid();
	}
	FGuid QuestC;
	if (!FGuid::Parse(TEXT("82AC5C37405B3B1A36699F9C09DC83A1"), QuestC))
	{
		QuestC = FGuid();
	}
	UClientProgression* Progression = GetWorld()->GetSubsystem<UClientProgression>();
	if (Progression == nullptr || Progression->PlayerQuestComponent == nullptr || !Progression->PlayerQuestComponent->bIsInitialized) // 0x14470c080: +0x540, +0x160
	{
		return false;
	}
	// 0x14470ac90 = ISharedProgression::GetQuestState(QuestInstance, ID) (0x14470aaa0)
	return Progression->GetQuestState(Progression->QuestInstance, QuestA).State == EA2QuestState::Completed
		|| Progression->GetQuestState(Progression->QuestInstance, QuestB).State == EA2QuestState::Completed
		|| Progression->GetQuestState(Progression->QuestInstance, QuestC).State == EA2QuestState::Completed;
}

// native thunk 0x145348a30
bool AA2StationBrowser::TravelToStation(const FA2SessionSearchResult& StationData)
{
	// TODO: reconstruct from IDA
	return bool();
}



#if 0 // CL 31419: the CL 22284 reconstruction below has no 31419 counterpart under the same name
       // (UFUNCTION/type renamed or removed). Kept as reference for the 31419 equivalent; not compiled.
// native thunk 0x1452ffab0[22284], impl 0x1454c7f70
FString AA2StationBrowser::MakeCleanStationName(const FString& StationName)
{
	FString Result = StationName;
	Result.ReplaceCharInline(TEXT('_'), TEXT(' '));
	return Result;
}
#endif // CL 22284 reference


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// 0x14542b980[22284]
void AA2StationBrowser::OnSessionSearchComplete(bool bWasSuccessful, const TArray<FA2SessionSearchResult>& SearchResults)
{
	bSearchInProgress = false;
	if (!bWasSuccessful)
	{
		SetSearchText(TEXT("Station Search Failed"));
		return;
	}
	if (SearchResults.Num() == 0)
	{
		SetSearchText(TEXT("No visible stations found for this account"));
		RemoveAllStationButtons();
		return;
	}
	const TArray<FA2SessionSearchResult> Results = SearchResults; // by-value copy (0x1437e69f0[22284])
	SetSearchText(FString::Printf(TEXT("Search complete. %d stations found."), Results.Num()));
	SessionsMap.Empty(Results.Num()); // 0x145421b40[22284]
	for (const FA2SessionSearchResult& Result : Results)
	{
		SessionsMap.Add(Result.SessionId, Result); // 0x145405ff0[22284] (key = SessionId +0x20)
	}
	UpdateStationButtons(Results);
}
// native thunk 0x145348070, impl 0x1454c0690
TArray<FName> AA2StationBrowser::GetSortedStationNames(const TMap<FName, FA2SessionSearchResult>& ButtonNameToSessionMap, EA2StationSortingMode SortingMode)
{
	TArray<FName> Names;
	ButtonNameToSessionMap.GenerateKeyArray(Names); // 0x145407940[22284]
	if (SortingMode == EA2StationSortingMode::Name)
	{
		// 0x145408dc0[22284]: FName::Compare (0x14313b730) < 0
		Algo::Sort(Names, [](const FName& A, const FName& B) { return A.Compare(B) < 0; });
	}
	else if (SortingMode == EA2StationSortingMode::Population)
	{
		// 0x145408b30[22284] with predicate 0x145410ea0[22284] over a copy of the map (0x14540e6d0[22284]): a key missing from the map sorts first when it is B
		// (true), last when it is A (false); otherwise ascending AvailableSlots (+0x44).
		const TMap<FName, FA2SessionSearchResult> MapCopy = ButtonNameToSessionMap;
		Algo::Sort(Names, [&MapCopy](const FName& A, const FName& B)
		{
			const FA2SessionSearchResult* ResultA = MapCopy.Find(A);
			const FA2SessionSearchResult* ResultB = MapCopy.Find(B);
			if (ResultB == nullptr)
			{
				return true;
			}
			return ResultA != nullptr && ResultA->AvailableSlots < ResultB->AvailableSlots;
		});
	}
	return Names;
}
#endif // CL 22284 reference (stubbed)
