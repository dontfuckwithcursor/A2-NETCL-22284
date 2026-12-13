// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AkGameObject.h"
#include "UObject/NoExportTypes.h"
#include "UAxSoundComponent.generated.h"

class UAkAudioEvent;
class UAkRoomComponent;
class UAkSwitchValue;

// shipping size 0x2F0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UAxSoundComponent : public UAkGameObject
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool isStationary = false; // 0x0258
	UPROPERTY()
	TWeakObjectPtr<UAkRoomComponent> CurrentRoom; // 0x025C

	UFUNCTION(BlueprintCallable, Category="A2")
	void AddAdditionalStationarySoundPosition(const FVector& positionRelativeToWorld, const FVector& fwdVector, const FVector& upVector); // thunk 0x14535ce10
	UFUNCTION(BlueprintCallable, Category="A2")
	FString GetOcclusionZone(); // thunk 0x14535d700
	UFUNCTION(BlueprintCallable, Category="A2")
	int32 PostAkEventWithOffsetInSeconds(UAkAudioEvent* EventToPlay, float OffsetInSeconds); // thunk 0x14535dbd0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetOcclusionZone(const FString& zoneName); // thunk 0x14535e040
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	void SetSwitch(UAkSwitchValue* SwitchValue, const FString& SwitchGroup, const FString& SwitchState); // thunk 0x14535e250
	UFUNCTION(BlueprintCallable, Category="A2")
	bool UpdatePositionAndOrientation(); // thunk 0x14535ec00
};
