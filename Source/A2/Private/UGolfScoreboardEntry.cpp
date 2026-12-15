// @reconstructed CL 31419 (from raw disassembly)
#include "UGolfScoreboardEntry.h"
#include "Components/TextBlock.h"

// 0x145583760. UTextBlock::SetText is vtable +0x360. Scores are compared unsigned; below 256 a stroke count (FText::AsNumber 0x141055c60),
// from 256 up tenths of a second above 256 (OnPlayerScoreSeconds) shown with one decimal and an "s" (0x1480d66b8). Strokes add to the total
// only for a stroke list, seconds only for a time list (the kind is taken from the last score).
void UGolfScoreboardEntry::UpdateScores(FString Name, const TArray<int32>& Scores)
{
	PlayerName->SetText(FText::FromString(Name)); // 0x141060460
	TArray<UTextBlock*> HoleTexts;
	HoleTexts.Reserve(9); // 0x1411d8ec0
	for (UTextBlock* HoleText : { Hole1, Hole2, Hole3, Hole4, Hole5, Hole6, Hole7, Hole8, Hole9 })
	{
		HoleTexts.Add(HoleText);
	}
	const bool bTimes = Scores.Num() != 0 && (uint32)Scores.Last() > 0xFF;
	float TotalValue = 0.0f;
	// shipping indexes the nine texts without a bounds check
	UTextBlock** HoleText = HoleTexts.GetData();
	for (const int32 ScoreValue : Scores)
	{
		const uint32 Score = (uint32)ScoreValue;
		if (Score < 0x100)
		{
			(*HoleText)->SetText(FText::AsNumber(Score));
			if (!bTimes)
			{
				TotalValue += (float)Score;
			}
		}
		else
		{
			FNumberFormattingOptions Options; // 0x141049750
			Options.UseGrouping = false;
			Options.MinimumFractionalDigits = 1;
			Options.MaximumFractionalDigits = 1;
			const double Seconds = (double)(Score - 0x100) * 0.1; // 0x1474249e0
			(*HoleText)->SetText(FText::FromString(FText::AsNumber(Seconds, &Options).ToString() + FString(TEXT("s")))); // 0x141055ca0, 0x141062260, 0x140fd30a0, 0x141060380
			if (bTimes)
			{
				TotalValue = (float)((double)TotalValue + Seconds);
			}
		}
		++HoleText;
	}
	if (bTimes)
	{
		FNumberFormattingOptions Options;
		Options.UseGrouping = false;
		Options.MinimumFractionalDigits = 1;
		Options.MaximumFractionalDigits = 1;
		Total->SetText(FText::FromString(FText::AsNumber(TotalValue, &Options).ToString() + FString(TEXT("s")))); // 0x141055c80
	}
	else
	{
		Total->SetText(FText::AsNumber(TotalValue));
	}
}
