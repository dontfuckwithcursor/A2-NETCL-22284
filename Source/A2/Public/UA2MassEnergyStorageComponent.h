// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UA2MassEnergyStorageComponent.generated.h"

class UTextRenderComponent;

// shipping size 0xC0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2MassEnergyStorageComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UA2MassEnergyStorageComponent(); // 0x1454625a0
	UPROPERTY(EditAnywhere, Category="A2")
	uint32 MaxEnergy = 0; // 0x00A8
	UPROPERTY(EditAnywhere, ReplicatedUsing=OnRep_Energy, Category="A2")
	uint32 Energy = 0; // 0x00AC
	UPROPERTY(EditAnywhere, Category="A2")
	float CollectRange = 0.f; // 0x00B0
	UPROPERTY(EditAnywhere, Instanced, Category="A2")
	TObjectPtr<UTextRenderComponent> TextRender; // 0x00B8

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable, Category="A2")
	int32 GetEnergy(); // thunk 0x142f34500
	UFUNCTION(BlueprintCallable, Category="A2")
	int32 GetMaxEnergy(); // thunk 0x142f34520
	UFUNCTION(BlueprintCallable, Category="A2")
	FText GetText(); // thunk 0x145494130
	UFUNCTION()
	void OnRep_Energy(); // thunk 0x145494340
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetEnergy(int32 energyOverride); // thunk 0x145494470
};
