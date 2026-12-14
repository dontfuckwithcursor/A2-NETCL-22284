#include "ALuauPointLight.h"
#include "Components/PointLightComponent.h"

TArray<ALuauPointLight*> ALuauPointLight::SpawnedLights;

// native thunk 0x145384850
void ALuauPointLight::DestroyAndRemove()
{

	// impl 0x14552a410
	SpawnedLights.Remove(this);
	Destroy(false); // 0x1434eda20
}

// native thunk 0x145384870
float ALuauPointLight::GetAttenuationRadius()
{
	// read inline by the thunk: PointLightComponent (+0x2B0) AttenuationRadius (+0x38C), else 0
	return PointLightComponent != nullptr ? PointLightComponent->AttenuationRadius : 0.0f;
}

// native thunk 0x1453848b0
FVector ALuauPointLight::GetColor()
{
	// TODO: reconstruct from IDA
	return FVector();
}

// native thunk 0x145384930
float ALuauPointLight::GetIntensity()
{
	// read inline by the thunk: PointLightComponent (+0x2B0) Intensity (+0x254), else 0
	return PointLightComponent != nullptr ? PointLightComponent->Intensity : 0.0f;
}

// native thunk 0x1435191c0
FVector ALuauPointLight::GetPosition()
{
	return GetActorLocation(); // read inline by the thunk: RootComponent (+0x1B0) translation, else FVector::ZeroVector
}

// native thunk 0x1453853e0
void ALuauPointLight::SetAttenuationRadius(float Value)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145385470
void ALuauPointLight::SetColor(const FVector& Value)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145385530
void ALuauPointLight::SetIntensity(float Value)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145385890
void ALuauPointLight::SetPosition(const FVector& Value)
{
	// TODO: reconstruct from IDA
}

