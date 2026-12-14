// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "AStationEventBoard.generated.h"

class AActor;
class AStationDashboardManager;
class UBoxComponent;
class UEventBoardWidget;
class UPrimitiveComponent;
class USceneComponent;
class UWidgetComponent;

// shipping size 0x2D8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AStationEventBoard : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UWidgetComponent> WidgetComponent; // 0x02A0
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UEventBoardWidget> EventBoardWidget; // 0x02A8
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> ProximityBoxComponent; // 0x02B0
	UPROPERTY()
	TObjectPtr<AStationDashboardManager> DashboardManager; // 0x02B8
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<USceneComponent> RootSceneComponent; // 0x02D0

	UFUNCTION()
	void OnStationEventsReceived(); // thunk 0x14539ba90
	UFUNCTION()
	void ProximityBoxOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x14539bab0
	UFUNCTION()
	void TestFunction() const; // thunk 0x14539d9b0

	AStationEventBoard(); // 0x14542df50
	virtual void BeginPlay() override; // 0x145436a30
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // 0x14543da10

	// Non-reflected: last events copied from AStationDashboardManager (shipping +0x2C0).
	TArray<FStationEventResponse> StationEvents;
};
