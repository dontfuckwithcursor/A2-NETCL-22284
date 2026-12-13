// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "OVRPlatformTypes.h"
#include "UObject/NoExportTypes.h"
#include "UOvrLeaderboardPagesMethods.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class OVRPLATFORM_API UOvrLeaderboardPagesMethods : public UObject
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	static FOvrLeaderboard LeaderboardPages_GetElement(const FOvrLeaderboardPages& Model, int64 Index); // thunk 0x144920330
	UFUNCTION(BlueprintCallable, Category="A2")
	static FString LeaderboardPages_GetNextUrl(const FOvrLeaderboardPages& Model); // thunk 0x144920500
	UFUNCTION(BlueprintCallable, Category="A2")
	static int64 LeaderboardPages_GetSize(const FOvrLeaderboardPages& Model); // thunk 0x144920610
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool LeaderboardPages_HasNextPage(const FOvrLeaderboardPages& Model); // thunk 0x1449206e0

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
