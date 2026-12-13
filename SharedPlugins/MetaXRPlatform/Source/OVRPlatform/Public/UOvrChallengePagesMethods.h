// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "OVRPlatformTypes.h"
#include "UObject/NoExportTypes.h"
#include "UOvrChallengePagesMethods.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class OVRPLATFORM_API UOvrChallengePagesMethods : public UObject
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	static FOvrChallenge ChallengePages_GetElement(const FOvrChallengePages& Model, int64 Index); // thunk 0x14491ebd0
	UFUNCTION(BlueprintCallable, Category="A2")
	static FString ChallengePages_GetNextUrl(const FOvrChallengePages& Model); // thunk 0x14491ee20
	UFUNCTION(BlueprintCallable, Category="A2")
	static FString ChallengePages_GetPreviousUrl(const FOvrChallengePages& Model); // thunk 0x14491ef30
	UFUNCTION(BlueprintCallable, Category="A2")
	static int64 ChallengePages_GetSize(const FOvrChallengePages& Model); // thunk 0x14491f040
	UFUNCTION(BlueprintCallable, Category="A2")
	static int64 ChallengePages_GetTotalCount(const FOvrChallengePages& Model); // thunk 0x14491f110
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool ChallengePages_HasNextPage(const FOvrChallengePages& Model); // thunk 0x14491f1e0
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool ChallengePages_HasPreviousPage(const FOvrChallengePages& Model); // thunk 0x14491f2b0

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
