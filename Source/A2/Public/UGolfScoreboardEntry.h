// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Blueprint/UserWidget.h"
#include "UGolfScoreboardEntry.generated.h"

class UTextBlock;

// shipping size 0x338
UCLASS(Blueprintable, BlueprintType, EditInlineNew)
class A2_API UGolfScoreboardEntry : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UTextBlock> PlayerName; // 0x02E0
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UTextBlock> Hole1; // 0x02E8
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UTextBlock> Hole2; // 0x02F0
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UTextBlock> Hole3; // 0x02F8
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UTextBlock> Hole4; // 0x0300
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UTextBlock> Hole5; // 0x0308
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UTextBlock> Hole6; // 0x0310
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UTextBlock> Hole7; // 0x0318
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UTextBlock> Hole8; // 0x0320
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UTextBlock> Hole9; // 0x0328
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UTextBlock> Total; // 0x0330

	// 0x145583760 (UGolfScoreboardWidget 0x1455753b0): the name, one text per hole score and the total; a list whose last score is above
	// 255 holds times (see UGolfScoreManagerComponent::OnPlayerScoreSeconds) shown as seconds. Name INFERRED.
	void UpdateScores(FString Name, const TArray<int32>& Scores);
};
