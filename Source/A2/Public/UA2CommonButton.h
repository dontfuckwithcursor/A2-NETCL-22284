// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "CommonButtonBase.h"
#include "UA2CommonButton.generated.h"

class UCommonTextBlock;

// shipping size 0x15C0
UCLASS(Blueprintable, BlueprintType, EditInlineNew)
class A2_API UA2CommonButton : public UCommonButtonBase
{
	GENERATED_BODY()

public:
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UCommonTextBlock> ButtonCommonTextBlock; // 0x15A0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FText DefaultText; // 0x15A8
};
