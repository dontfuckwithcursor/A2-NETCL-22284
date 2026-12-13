// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "OVRPlatformTypes.h"
#include "UObject/NoExportTypes.h"
#include "UOvrChallengeEntryPagesMethods.generated.h"


// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class OVRPLATFORM_API UOvrChallengeEntryPagesMethods : public UObject
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	static FOvrChallengeEntry ChallengeEntryPages_GetElement(const FOvrChallengeEntryPages& Model, int64 Index); // thunk 0x14491e480
	UFUNCTION(BlueprintCallable, Category="A2")
	static FString ChallengeEntryPages_GetNextUrl(const FOvrChallengeEntryPages& Model); // thunk 0x14491e670
	UFUNCTION(BlueprintCallable, Category="A2")
	static FString ChallengeEntryPages_GetPreviousUrl(const FOvrChallengeEntryPages& Model); // thunk 0x14491e780
	UFUNCTION(BlueprintCallable, Category="A2")
	static int64 ChallengeEntryPages_GetSize(const FOvrChallengeEntryPages& Model); // thunk 0x14491e890
	UFUNCTION(BlueprintCallable, Category="A2")
	static int64 ChallengeEntryPages_GetTotalCount(const FOvrChallengeEntryPages& Model); // thunk 0x14491e960
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool ChallengeEntryPages_HasNextPage(const FOvrChallengeEntryPages& Model); // thunk 0x14491ea30
	UFUNCTION(BlueprintCallable, Category="A2")
	static bool ChallengeEntryPages_HasPreviousPage(const FOvrChallengeEntryPages& Model); // thunk 0x14491eb00

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
