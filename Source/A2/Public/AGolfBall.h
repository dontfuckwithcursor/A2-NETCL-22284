// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "ADiscEntity.h"
#include "AGolfBall.generated.h"

class AGolfHole;

// shipping size 0x660
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AGolfBall : public ADiscEntity
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, ReplicatedUsing=OnStrokeCountChanged, Category="A2")
	int32 StrokeCount = 0; // 0x0648
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<AGolfHole> OwningHole; // 0x0650

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION()
	void OnStrokeCountChanged(); // thunk 0x14531db40
};
