// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "ULuauBehavior.h"
#include "UGolfCupComponent.generated.h"

class AActor;
class ADiscEntity;
class UPrimitiveComponent;

// shipping size 0x480
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UGolfCupComponent : public ULuauBehavior
{
	GENERATED_BODY()

public:
	UGolfCupComponent(); // ctor 0x14542fa50
	DECLARE_DYNAMIC_MULTICAST_SPARSE_DELEGATE_OneParam(FSetEnableArrowIndicator, UGolfCupComponent, OnSetEnableArrowIndicator, bool, Show);
	DECLARE_DYNAMIC_MULTICAST_SPARSE_DELEGATE_OneParam(FSetEnableHUDIndicator, UGolfCupComponent, OnSetEnableHUDIndicator, bool, Show);
	DECLARE_DYNAMIC_MULTICAST_SPARSE_DELEGATE_OneParam(FSetOutlineVisibility, UGolfCupComponent, OnSetOutlineVisibility, bool, Show);
	DECLARE_DYNAMIC_MULTICAST_SPARSE_DELEGATE_OneParam(FSetCupVisibility, UGolfCupComponent, OnSetCupVisibility, bool, Show);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FGolfCupDelegate, UGolfCupComponent*, Cup, int32, Score, ADiscEntity*, Entity);
	UPROPERTY(BlueprintAssignable)
	FGolfCupDelegate OnBallInCup_Server; // 0x0450
	UPROPERTY()
	FGolfCupDelegate OnBallInCup_Multicast; // 0x0460
	UPROPERTY(Instanced)
	TObjectPtr<UGolfCupComponent> Self; // 0x0470
	UPROPERTY(BlueprintAssignable)
	FSetCupVisibility OnSetCupVisibility; // 0x0478
	UPROPERTY(BlueprintAssignable)
	FSetOutlineVisibility OnSetOutlineVisibility; // 0x0479
	UPROPERTY(BlueprintAssignable)
	FSetEnableHUDIndicator OnSetEnableHUDIndicator; // 0x047A
	UPROPERTY(BlueprintAssignable)
	FSetEnableArrowIndicator OnSetEnableArrowIndicator; // 0x047B

	UFUNCTION(BlueprintCallable, Category="A2")
	void BallInCup(int32 Score, ADiscEntity* Entity); // thunk 0x14537a0e0
	UFUNCTION()
	void OnGoalBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x14537a770
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetCupVisibility(bool Show); // thunk 0x14537b710
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetEnableArrowIndicator(bool Enable); // thunk 0x14537b840
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetEnableHUDIndicator(bool Enable); // thunk 0x14537b8d0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetOutlineVisibility(bool Show); // thunk 0x14537b9f0

	virtual void LuauSlot197_BindServerData() override;  // slot 197, 0x1453f6180[22284]: Super, then the BallInCup multicast listener
	virtual void LuauSlot200_UnbindNetVars() override;  // slot 200, 0x1453e9970 (shared body): drop the listeners, then Super
	void HandleBallInCupMulticast(int32 Score, ADiscEntity* Entity); // 0x1453dc430[22284]
};
