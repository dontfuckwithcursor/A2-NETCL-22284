// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/Light.h"
#include "UObject/NoExportTypes.h"
#include "ALuauPointLight.generated.h"

class UPointLightComponent;

// shipping size 0x2F8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ALuauPointLight : public ALight
{
	GENERATED_BODY()

public:
	UPROPERTY(Instanced)
	TObjectPtr<UPointLightComponent> PointLightComponent; // 0x02B0

	ALuauPointLight(const FObjectInitializer& ObjectInitializer); // 0x14551f3b0
	UPROPERTY()
	FVector Position; // 0x02B8
	UPROPERTY()
	float Intensity = 0.f; // 0x02D0
	UPROPERTY()
	FVector Color; // 0x02D8
	UPROPERTY()
	float Radius = 0.f; // 0x02F0

	UFUNCTION()
	void DestroyAndRemove(); // thunk 0x145384850
	UFUNCTION()
	float GetAttenuationRadius(); // thunk 0x145384870
	UFUNCTION()
	FVector GetColor(); // thunk 0x1453848b0
	UFUNCTION()
	float GetIntensity(); // thunk 0x145384930
	UFUNCTION()
	FVector GetPosition(); // thunk 0x1435191c0
	UFUNCTION()
	void SetAttenuationRadius(float Value); // thunk 0x1453853e0
	UFUNCTION()
	void SetColor(const FVector& Value); // thunk 0x145385470
	UFUNCTION()
	void SetIntensity(float Value); // thunk 0x145385530
	UFUNCTION()
	void SetPosition(const FVector& Value); // thunk 0x145385890
	// shipping global 0x149d78830 (TArray<ALuauPointLight*>; filled by the Luau light spawner 0x14551c0e0, emptied by DestroyAndRemove). Name INFERRED.
	static TArray<ALuauPointLight*> SpawnedLights;
};
