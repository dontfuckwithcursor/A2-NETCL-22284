// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "ULuauPlugin.h"
#include "UObject/NoExportTypes.h"
#include "UA2GravityComponent.generated.h"

class ULuauVM;

// shipping size 0x1D0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2GravityComponent : public UActorComponent, public ILuauPlugin
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FA2GravityModifierDelegate, const TArray<FA2Gravity>&, GravityModifiers);
	UPROPERTY(VisibleAnywhere, Replicated, Category="A2")
	bool bIsAffectedByGravityModifiers = false; // 0x00B0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float DefaultPlayerGravity = 0.f; // 0x00B4
	UPROPERTY(BlueprintAssignable)
	FA2GravityModifierDelegate OnGravityModifiersChanged; // 0x00B8
	UPROPERTY()
	FVector LuauGravity; // 0x00C8
	UPROPERTY()
	float LuauStrength = 0.f; // 0x00E0
	UPROPERTY()
	FVector LuauUpDirection; // 0x00E8
	UPROPERTY()
	FQuat LuauUpRotation; // 0x0100
	UPROPERTY(VisibleAnywhere, Category="A2")
	TMap<FString, FA2Gravity> GravityModifiers; // 0x0120
	UPROPERTY(VisibleAnywhere, Replicated, Category="A2")
	FA2Gravity TotalGravity; // 0x0170
	UPROPERTY()
	FVector LastGravityDir; // 0x0190
	UPROPERTY(VisibleAnywhere, Replicated, Category="A2")
	bool bGravityEnabled = false; // 0x01A8
	UPROPERTY(VisibleAnywhere, Replicated, Category="A2")
	FVector OrientationGravityTargetUpVector; // 0x01B0

	UA2GravityComponent();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	// ILuauPlugin slot 2, 0x1453cb480: the script environment's "gravity" global is this component.
	virtual void PreScriptLoad(ScriptInfo& Context) override;

	UFUNCTION()
	static void BindLuauClasses(ULuauVM* luauVM); // thunk 0x14531d430
	UFUNCTION(BlueprintPure, Category="A2")
	FVector GetGravityDir() const; // thunk 0x14531d610
	UFUNCTION(BlueprintPure, Category="A2")
	FVector GetGravityImpulse(float deltaTime) const; // thunk 0x14531d650
	UFUNCTION(BlueprintCallable, Category="A2")
	FA2Gravity GetGravityModifier(const FString& ownerName); // thunk 0x14531d700
	UFUNCTION(BlueprintPure, Category="A2")
	float GetGravityScale() const; // thunk 0x14531d810
	UFUNCTION(BlueprintPure, Category="A2")
	FVector GetLastGravityDir() const; // thunk 0x14531d840
	UFUNCTION(BlueprintPure, Category="A2")
	FVector GetOrientationGravityTargetUpVector() const; // thunk 0x14531d880
	UFUNCTION(BlueprintPure, Category="A2")
	FA2Gravity GetTotalGravity() const; // thunk 0x14531d940
	UFUNCTION(BlueprintPure, Category="A2")
	bool HasGravityModifiers() const; // thunk 0x14531d980
	UFUNCTION(BlueprintPure, Category="A2")
	bool IsZeroG() const; // thunk 0x14531d9b0
	UFUNCTION()
	FVector LuauGetGravity(); // thunk 0x14531da80
	UFUNCTION()
	float LuauGetStrength(); // thunk 0x14531d810
	UFUNCTION()
	FVector LuauGetUpDirection(); // thunk 0x14531dac0
	UFUNCTION()
	FQuat LuauGetUpRotation(); // thunk 0x14531db00
	UFUNCTION(BlueprintCallable, Category="A2")
	void RemoveGravityModifier(const FString& ownerName); // thunk 0x14531e740
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetGravityEnabled(bool bIsAffected); // thunk 0x14531e850
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetGravityModifier(const FString& ownerName, const FA2Gravity& gravity); // thunk 0x14531e8e0
	UFUNCTION()
	void UpdateTotalGravity(); // thunk 0x14531ed80
};
