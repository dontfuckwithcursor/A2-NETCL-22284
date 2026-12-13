// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "OVRPlatformTypes.h"
#include "UObject/NoExportTypes.h"
#include "UOvrLeaderboardEntryPagesMethods.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class OVRPLATFORM_API UOvrLeaderboardEntryPagesMethods : public UObject
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	static FOvrLeaderboardEntry LeaderboardEntryPages_GetElement(const FOvrLeaderboardEntryPages& Model, int64 Index); // thunk 0x14491fbd0
	UFUNCTION(BlueprintCallable, Category="A2")
	static FString LeaderboardEntryPages_GetNextUrl(const FOvrLeaderboardEntryPages& Model); // thunk 0x14491fdd0
	UFUNCTION(BlueprintCallable, Category="A2")
	static FString LeaderboardEntryPages_GetPreviousUrl(const FOvrLeaderboardEntryPages& Model); // thunk 0x14491fee0
	UFUNCTION(BlueprintCallable, Category="A2")
	static int64 LeaderboardEntryPages_GetSize(const FOvrLeaderboardEntryPages& Model); // thunk 0x14491fff0
	UFUNCTION(BlueprintCallable, Category="A2")
	static int64 LeaderboardEntryPages_GetTotalCount(const FOvrLeaderboardEntryPages& Model); // thunk 0x1449200c0
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool LeaderboardEntryPages_HasNextPage(const FOvrLeaderboardEntryPages& Model); // thunk 0x144920190
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool LeaderboardEntryPages_HasPreviousPage(const FOvrLeaderboardEntryPages& Model); // thunk 0x144920260

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
