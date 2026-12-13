// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GauntletTestController.h"
#include "UA2GauntletController.generated.h"

class UPhysicalComponent;

// shipping size 0x50
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2GauntletController : public UGauntletTestController
{
	GENERATED_BODY()

public:
	UPROPERTY(Transient)
	TArray<TObjectPtr<UPhysicalComponent>> PhysicalComponents; // 0x0038
	UPROPERTY(Transient)
	int32 PhysicalComponentIter = 0; // 0x0048

	UFUNCTION()
	void BotCommand(const FString& cmd) const; // thunk 0x14531d4b0
	UFUNCTION()
	void GauntletCommand(const FString& cmd); // thunk 0x14531d570
	UFUNCTION()
	void OnServer(const FString& cmd); // thunk 0x14531e200
	UFUNCTION()
	void SetNetVarString(const FString& name, const FString& val) const; // thunk 0x14531eae0
	UFUNCTION()
	void Shutdown(); // thunk 0x14531ebe0
	UFUNCTION()
	void StartCapture(); // thunk 0x14531ec00
	UFUNCTION()
	void StopCapture(); // thunk 0x14531ec20
};
