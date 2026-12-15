// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Blueprint/UserWidget.h"
#include "UGolfScoreboardWidget.generated.h"

class UGolfScoreboardEntry;
class UPanelSlot;
struct FGolfPlayerScores;
class UTextBlock;
class UVerticalBox;

// shipping size 0x3E0
UCLASS(Blueprintable, BlueprintType, EditInlineNew)
class A2_API UGolfScoreboardWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<UGolfScoreboardEntry> EntryClass; // 0x02E0
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UTextBlock> Par1; // 0x02E8
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UTextBlock> Par2; // 0x02F0
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UTextBlock> Par3; // 0x02F8
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UTextBlock> Par4; // 0x0300
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UTextBlock> Par5; // 0x0308
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UTextBlock> Par6; // 0x0310
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UTextBlock> Par7; // 0x0318
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UTextBlock> Par8; // 0x0320
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UTextBlock> Par9; // 0x0328
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UVerticalBox> ThisHoleList; // 0x0330
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UVerticalBox> NotThisHoleList; // 0x0338

	// Non-reflected (shipping 0x340..0x3E0): player id -> the slot of that player's entry in ThisHoleList / NotThisHoleList. Names INFERRED.
	TMap<int32, UPanelSlot*> ThisHoleSlots;    // +0x340
	TMap<int32, UPanelSlot*> NotThisHoleSlots; // +0x390

	// 0x1455753b0 (UGolfScoreManagerComponent 0x145408fb0): one entry per player, in ThisHoleList when the player is on HoleNumber, else in
	// NotThisHoleList; entries of players no longer listed are removed. Name INFERRED.
	void UpdateScores(const TArray<FGolfPlayerScores>& PlayerScores, int32 HoleNumber);
	// 0x145584240 (UGolfScoreManagerComponent 0x1454072c0): Par1..ParN set from Pars when 1 <= N <= 9. Name INFERRED.
	void SetPars(TArray<int32> Pars);
};
