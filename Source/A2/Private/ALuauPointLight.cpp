#include "ALuauPointLight.h"
#include "Components/PointLightComponent.h"

// ctor 0x14551f3b0: the APointLight pattern (ALight's LightComponent0 subobject becomes a UPointLightComponent)
ALuauPointLight::ALuauPointLight(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<UPointLightComponent>(TEXT("LightComponent0")))
{
	PointLightComponent = CastChecked<UPointLightComponent>(GetLightComponent()); // +0x2B0 = ALight +0x2A0
	PointLightComponent->Mobility = EComponentMobility::Stationary;              // +0x197 = 1
	RootComponent = PointLightComponent;                                           // +0x1B0
}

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
	// inline in the thunk: GetLightColor (0x143784290) widened to doubles; without the component shipping leaves the result unwritten.
	if (PointLightComponent == nullptr)
	{
		return FVector();
	}
	const FLinearColor Color = PointLightComponent->GetLightColor();
	return FVector(Color.R, Color.G, Color.B);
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
	if (PointLightComponent != nullptr) // inline in the thunk
	{
		PointLightComponent->SetAttenuationRadius(Value); // 0x143795da0
	}
}

// native thunk 0x145385470
void ALuauPointLight::SetColor(const FVector& Value)
{
	if (PointLightComponent != nullptr) // inline in the thunk
	{
		PointLightComponent->SetLightColor(FLinearColor(Value), true); // 0x14108b0a0, 0x143797820
	}
}

// native thunk 0x145385530
void ALuauPointLight::SetIntensity(float Value)
{
	if (PointLightComponent != nullptr) // inline in the thunk
	{
		PointLightComponent->SetIntensity(Value); // 0x143797290
	}
}

// native thunk 0x145385890
void ALuauPointLight::SetPosition(const FVector& Value)
{
	SetActorLocation(Value, false, nullptr, ETeleportType::None); // inline in the thunk: 0x14350cb10
}

