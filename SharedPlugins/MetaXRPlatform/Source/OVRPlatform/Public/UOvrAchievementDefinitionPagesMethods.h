// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "OVRPlatformTypes.h"
#include "UObject/NoExportTypes.h"
#include "UOvrAchievementDefinitionPagesMethods.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class OVRPLATFORM_API UOvrAchievementDefinitionPagesMethods : public UObject
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	static FOvrAchievementDefinition AchievementDefinitionPages_GetElement(const FOvrAchievementDefinitionPages& Model, int64 Index); // thunk 0x14491d180
	UFUNCTION(BlueprintCallable, Category="A2")
	static FString AchievementDefinitionPages_GetNextUrl(const FOvrAchievementDefinitionPages& Model); // thunk 0x14491d310
	UFUNCTION(BlueprintCallable, Category="A2")
	static int64 AchievementDefinitionPages_GetSize(const FOvrAchievementDefinitionPages& Model); // thunk 0x14491d420
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool AchievementDefinitionPages_HasNextPage(const FOvrAchievementDefinitionPages& Model); // thunk 0x14491d4f0

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
