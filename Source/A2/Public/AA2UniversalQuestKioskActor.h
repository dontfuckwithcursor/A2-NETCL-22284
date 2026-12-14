// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AA2SharedKioskActor.h"
#include "AAProgressionTypes.h"
#include "UObject/NoExportTypes.h"
#include "AA2UniversalQuestKioskActor.generated.h"


// shipping size 0x318
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2UniversalQuestKioskActor : public AA2SharedKioskActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<FGuid> TempQuestLines; // 0x0308

	UFUNCTION()
	void OnQuestProgressionUpdated(const FAAPlayerQuestInstance& QuestProgression); // thunk 0x145353870
	UFUNCTION()
	void UpdateQuestLineData(); // thunk 0x145354140

	virtual void BeginPlay() override; // slot 114, 0x145435480
};
