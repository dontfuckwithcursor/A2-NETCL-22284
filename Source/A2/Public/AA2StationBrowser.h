// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Misc/Optional.h"
#include "A2Types.h"
#include "AA2KioskActor.h"
#include "Engine/HitResult.h"
#include "Engine/TimerHandle.h"
#include "UImGuiDebuggable.h"
#include "AA2StationBrowser.generated.h"

class AActor;
class UPrimitiveComponent;

// shipping size 0x3D0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2StationBrowser : public AA2KioskActor, public IImGuiDebuggable
{
	GENERATED_BODY()
public:
	// shipping ctor 0x1454a5a10 (ictor 0x145344080); default ctor, calls AA2KioskActor() 0x14542a710
	AA2StationBrowser();

	// Non-reflected state (shipping offsets; names from usage; declared between the UPROPERTYs at their shipping positions)
	TOptional<int32> ChangelistFilter;                     // shipping +0x2C8 (set -> FindSessionsInCL(value), else FindSessions())
	UPROPERTY()
	FTimerHandle SearchTimerHandle; // 0x0310
	FDelegateHandle PlatformLoginHandle;                   // shipping +0x2D8: UA2AuthSubsystem +0x90 -> OnPlatformLoginComplete 0x145436cb0[22284]
	FDelegateHandle EOSLoginHandle;                        // shipping +0x2E0: UA2AuthSubsystem +0x40 -> OnEOSLoginComplete 0x1454346c0[22284]
	FDelegateHandle SessionSearchHandle;                   // shipping +0x2E8: UA2SessionSubsystem +0x48 -> OnSessionSearchComplete 0x14542b980[22284]
	TMap<FString, FA2SessionSearchResult> SessionsMap;     // shipping +0x2F0 (button value -> session; pair stride 0x78)
	bool bSearchEnabled = false;                           // shipping +0x340
	bool bSearchInProgress = false;                        // shipping +0x341
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<FA2SessionSearchResult> Stations; // 0x0330
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<FA2FleetResult> Fleets; // 0x0340
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bAlwaysUseFullRefreshes = false; // 0x03A2
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bFullListRefresh = false; // 0x03A3
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString NameSearchString; // 0x03B8
	UPROPERTY(EditAnywhere, Category="A2")
	float RefreshTiming = 0.f; // 0x03C8

	UFUNCTION(BlueprintCallable, Category="A2")
	bool CompareStationData(const FA2SessionSearchResult& A, const FA2SessionSearchResult& B, EA2StationSortingMode SortingMode); // thunk 0x1453479e0
	UFUNCTION(BlueprintCallable, Category="A2")
	bool CompareStationData_DistrictPop(const FA2SessionSearchResult& A, const FA2SessionSearchResult& B, const FString& DistrictString); // thunk 0x145347b70
	UFUNCTION(BlueprintPure, Category="A2")
	static FString GetRegionCodeFromRawRegion(const FString& RawRegionString); // thunk 0x145347d20
	UFUNCTION(BlueprintCallable, Category="A2")
	void GetSearchResults(); // thunk 0x145347e00
	UFUNCTION(BlueprintCallable, Category="A2")
	TArray<FA2SessionSearchResult> GetSortedStationData(const TArray<FA2SessionSearchResult>& StationData, EA2StationSortingMode SortingMode); // thunk 0x145347e20
	UFUNCTION(BlueprintCallable, Category="A2")
	TArray<FName> GetSortedStationNames(const TMap<FName, FA2SessionSearchResult>& ButtonNameToSessionMap, EA2StationSortingMode SortingMode); // thunk 0x145348070
	UFUNCTION(BlueprintCallable, Category="A2")
	void HandleButtonPressed(const FString& ButtonVal); // thunk 0x145348220
	UFUNCTION()
	void OnApproachBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x1453482c0
	UFUNCTION()
	void OnApproachBoxEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x145348520
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnClientNetCLUpdated(int32 NetworkCL, int32 LocalNetworkVersion);
	UFUNCTION(BlueprintCallable, Category="A2")
	void QuickTravelAnyStation(const FString& RegionCode); // thunk 0x1453486a0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void RemoveAllStationButtons();
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void SetJoinMessageText(const FString& Message);
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetKioskActive(bool bEnable); // thunk 0x145348970
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void SetSearchText(const FString& Message);
	UFUNCTION(BlueprintPure, Category="A2")
	bool ShouldUseCoreAsDefaultFleet() const; // thunk 0x145348a00
	UFUNCTION(BlueprintCallable, Category="A2")
	bool TravelToStation(const FA2SessionSearchResult& StationData); // thunk 0x145348a30
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void UpdateFleetButtons(const TArray<FA2FleetResult>& FleetResults);
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void UpdateStationButtons(const TArray<FA2SessionSearchResult>& SearchResults, const bool bRebuildButtons);

	virtual void BeginPlay() override;                                       // 0x1454168e0[22284]
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // 0x145421bd0[22284]
	virtual void OnPlayerStoppedInteracting() override;                      // slot 227: shipping keeps AA2KioskActor 0x145441d10
	virtual void OnPlayerStartedInteracting() override;                      // slot 228: shipping keeps AA2KioskActor 0x145453c30


	void OnPlatformLoginComplete(bool bWasSuccess, const FString& Error); // 0x145436cb0[22284]
	void OnEOSLoginComplete(bool bWasSuccess, const FString& Error);      // 0x1454346c0[22284]
	void OnSessionSearchComplete(bool bWasSuccessful, const TArray<FA2SessionSearchResult>& SearchResults); // 0x14542b980[22284]
};
