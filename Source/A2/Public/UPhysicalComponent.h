// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "ULuauBehavior.h"
#include "UObject/NoExportTypes.h"
#include "UPhysicalComponent.generated.h"

class AActor;
class ADiscEntity;
class UPrimitiveComponent;
class UStaticMeshComponent;

// shipping size 0x520
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UPhysicalComponent : public ULuauBehavior
{
	GENERATED_BODY()

public:
	UPhysicalComponent(); // ctor 0x1453e3ca0
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnOverlapByPlayerServer, int32, PlayerIndex);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnOverlapEndByPlayerSimple);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnOverlapByPlayerClientside);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnOverlapByPlayerSimple);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTwoWayOverlapByDisc, ADiscEntity*, Disc);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnOverlapEndByDisc, ADiscEntity*, Disc);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnOverlapEndByDiscSimple);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnOverlapByDiscSimple);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnOverlapByPlayer, int32, PlayerIndex);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnOverlapByDisc, ADiscEntity*, Disc);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHitByDisc, ADiscEntity*, Disc);
	UPROPERTY(BlueprintAssignable)
	FOnHitByDisc OnHitByDisc; // 0x0450
	UPROPERTY(BlueprintAssignable)
	FOnOverlapByDisc OnOverlapByDisc; // 0x0460
	UPROPERTY(BlueprintAssignable)
	FOnOverlapByPlayer OnOverlapByPlayer; // 0x0470
	UPROPERTY(BlueprintAssignable)
	FOnOverlapByDiscSimple OnOverlapByDiscSimple; // 0x0480
	UPROPERTY(BlueprintAssignable)
	FOnOverlapEndByDiscSimple OnOverlapEndByDiscSimple; // 0x0490
	UPROPERTY(BlueprintAssignable)
	FOnOverlapEndByDisc OnOverlapEndByDisc; // 0x04A0
	UPROPERTY(BlueprintAssignable)
	FOnTwoWayOverlapByDisc OnTwoWayOverlapByDisc; // 0x04B0
	UPROPERTY(BlueprintAssignable)
	FOnOverlapByPlayerSimple OnOverlapByPlayerSimple; // 0x04C0
	UPROPERTY(BlueprintAssignable)
	FOnOverlapByPlayerClientside OnOverlapByPlayerClientside; // 0x04D0
	UPROPERTY(BlueprintAssignable)
	FOnOverlapEndByPlayerSimple OnOverlapEndByPlayerSimple; // 0x04E0
	UPROPERTY(BlueprintAssignable)
	FOnOverlapByPlayerServer OnOverlapByPlayerServer; // 0x04F0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float PhysicalOverlapCooldown = 0.f; // 0x0500
	UPROPERTY()
	float LastButtonHitTime = 0.f; // 0x0504
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UPrimitiveComponent> collider; // 0x0508
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> meshComponent; // 0x0510
	UPROPERTY()
	bool bIsVisibleClientside = false; // 0x0518
	UPROPERTY()
	bool bClientsideOverride = false; // 0x0519

	UFUNCTION(BlueprintCallable, Category="A2")
	void DisableCollisionLua(); // thunk 0x145388310
	UFUNCTION(BlueprintCallable, Category="A2")
	FVector GetLocalPosition(); // thunk 0x145371770
	UFUNCTION(BlueprintCallable, Category="A2")
	void HideLua(); // thunk 0x145388490
	UFUNCTION(BlueprintCallable, Category="A2")
	void HideLuaClientside(); // thunk 0x1453884b0
	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, const FVector& NormalImpulse, const FHitResult& Hit); // thunk 0x145388c50
	UFUNCTION()
	void OverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool FromSweep, const FHitResult& SweepResult); // thunk 0x145389650
	UFUNCTION()
	void OverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x145389a10
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetDefaultCollision(); // thunk 0x14538a3f0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetTriggerCollision(); // thunk 0x14538a7d0

	virtual void BeginPlay() override; // slot 118, 0x1453ed2a0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ShowLua(); // thunk 0x14538aa40
	UFUNCTION(BlueprintCallable, Category="A2")
	void ShowLuaClientside(); // thunk 0x14538aa60


protected:
	// 0x145415b70 (non-UFUNCTION; ProfileName by value). Writes the Luau properties "collisionProfile" and, if bAlsoSetDefault, "default__collisionProfile".
	void SetCollisionProfileProperty(FString ProfileName, bool bAlsoSetDefault);

	virtual void LuauSlot196_OnGameDataChanged() override;                       // slot 196, 0x1453ac180[22284]
	virtual void LuauSlot200_BindGameData() override;                            // slot 200, 0x145392900[22284]
	virtual void LuauSlot201_UnbindNetVars() override;                           // slot 201, 0x1453e9970
	virtual void LuauSlot204_BuildDefaults(FNetworkedObject* Defaults) override; // slot 204, 0x1453a7ef0[22284] (206 = ImGui panel 0x1453b8d00[22284])

private:
	/** 0x1453b0bb0[22284]: the "_PhysicalComponent_OnServer" server listener: OnOverlapByPlayerServer.Broadcast(PlayerIndex). */
	void HandleOverlapOnServer(int32 PlayerIndex);
};
