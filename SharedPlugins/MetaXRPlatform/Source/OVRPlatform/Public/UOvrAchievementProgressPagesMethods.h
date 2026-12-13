// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "OVRPlatformTypes.h"
#include "UObject/NoExportTypes.h"
#include "UOvrAchievementProgressPagesMethods.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class OVRPLATFORM_API UOvrAchievementProgressPagesMethods : public UObject
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	static FOvrAchievementProgress AchievementProgressPages_GetElement(const FOvrAchievementProgressPages& Model, int64 Index); // thunk 0x14491d5c0
	UFUNCTION(BlueprintCallable, Category="A2")
	static FString AchievementProgressPages_GetNextUrl(const FOvrAchievementProgressPages& Model); // thunk 0x14491d790
	UFUNCTION(BlueprintCallable, Category="A2")
	static int64 AchievementProgressPages_GetSize(const FOvrAchievementProgressPages& Model); // thunk 0x14491d8a0
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool AchievementProgressPages_HasNextPage(const FOvrAchievementProgressPages& Model); // thunk 0x14491d970

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
