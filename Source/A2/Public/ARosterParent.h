// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "ARosterParent.generated.h"

class AActor;
class UAxWidgetCoreComponent;
class UBoxComponent;
class UPrimitiveComponent;
class URosterUI;
class USceneComponent;
class UStaticMeshComponent;
class UUserWidget;

// shipping size 0x310
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ARosterParent : public AActor
{
	GENERATED_BODY()

public:
	// Non-reflected native members ahead of OnRosterChanged (+0x2B8). Read by the page refresh 0x145595450 and the page buttons.
	TArray<TObjectPtr<UObject>> RosterEntries; // +0x2A0 (element type not identified; Num at +0x2A8 is all the refresh reads directly)
	int32 CurrentPage = 0;                       // +0x2B0
	int32 PageCount = 0;                         // +0x2B4
	// 0x145595450: PageCount from RosterEntries.Num() / WindowSize, clamps CurrentPage, pushes the page window to RosterWidget.
	void RefreshRosterPage();
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FDelegateRosterChanged);
	UPROPERTY(BlueprintAssignable, BlueprintCallable)
	FDelegateRosterChanged OnRosterChanged; // 0x02B8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 PlayerCount = 0; // 0x02C8
	// non-reflected, shipping +0x2D0: the in-range refresh timer (UpdateRoster every 1 s while the local pawn is inside Bounds)
	FTimerHandle RefreshTimerHandle;
	UPROPERTY(Transient, Instanced)
	TObjectPtr<URosterUI> RosterWidget; // 0x02D8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float InRangeRosterUpdatePeriod = 0.f; // 0x02E0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float WindowSize = 0.f; // 0x02E4
	UPROPERTY(EditAnywhere, Category="A2")
	TSubclassOf<UUserWidget> WidgetType; // 0x02E8
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> Bounds; // 0x02F0
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<USceneComponent> TargetPoint; // 0x02F8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UAxWidgetCoreComponent> RosterUIComponent; // 0x0300
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent; // 0x0308

	ARosterParent();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UFUNCTION()
	void OnBackPageButtonClicked(); // thunk 0x145392c60
	UFUNCTION()
	void OnForwardPageButtonClicked(); // thunk 0x145392ca0
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x145392cc0
	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x145392f20
	UFUNCTION()
	void UpdateRoster(); // thunk 0x1453944b0

	// CL 31419 0x145585840 (name INFERRED): shows (true) or hides (false) the roster UI through RosterUIComponent (+0x300) and TargetPoint (+0x2F8).
	void SetRosterUIActive(bool bActive);
};
