// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "OnlineSubsystemMothershipTypes.generated.h"


UENUM(BlueprintType)
enum class EReportCategory : uint8
{
	AFK = 0,
	Cheating = 1,
	Commendation = 2,
	Exploiting = 3,
	Griefing = 4,
	HateSpeech = 5,
	InappropriateUsername = 6,
	VerbalAbuse = 7,
	Scamming = 8,
	Spamming = 9,
	TeamKilling = 10,
	Other = 11,
	CheatingSelfReport = 12,
	FleetBan = 13,
	ServerKicked = 14,
	NumCategories = 15,
};

