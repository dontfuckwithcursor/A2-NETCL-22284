// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/HitResult.h"
#include "GameFramework/Actor.h"
#include "UObject/NoExportTypes.h"
#include "AMinimap.generated.h"

class AActor;
class UMaterialInstanceDynamic;
class UPrimitiveComponent;

// shipping size 0x350
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AMinimap : public AActor
{
	GENERATED_BODY()

public:
	int32 NextEntityIndex = 0; // 0x02A0, non-reflected round-robin cursor of UpdateMinimap. Name INFERRED.
	UPROPERTY(EditAnywhere, Category="A2")
	bool bShowBalls = false; // 0x02A4
	UPROPERTY(EditAnywhere, Category="A2")
	bool bRegionOnly = false; // 0x02A5
	UPROPERTY(EditAnywhere, Category="A2")
	FVector RegionCenter; // 0x02A8
	UPROPERTY(EditAnywhere, Category="A2")
	FQuat RegionOrientation; // 0x02C0
	UPROPERTY(EditAnywhere, Category="A2")
	FVector RegionSize; // 0x02E0
	UPROPERTY()
	TArray<TObjectPtr<AActor>> PlayerRenderers; // 0x02F8
	UPROPERTY()
	TArray<TObjectPtr<UMaterialInstanceDynamic>> PlayerMaterials; // 0x0308
	UPROPERTY()
	TArray<TObjectPtr<AActor>> BallRenderers; // 0x0318
	UPROPERTY(EditAnywhere, Category="A2")
	TSubclassOf<AActor> PlayerRendererBP; // 0x0328
	UPROPERTY(EditAnywhere, Category="A2")
	TSubclassOf<AActor> BallRendererBP; // 0x0330
	UPROPERTY(EditAnywhere, Category="A2")
	FColor PartyColor; // 0x0338
	UPROPERTY(EditAnywhere, Category="A2")
	FColor FriendColor; // 0x033C
	UPROPERTY(EditAnywhere, Category="A2")
	float EntityScale = 0.f; // 0x0340
	UPROPERTY(EditAnywhere, Category="A2")
	bool bShowReplays = false; // 0x0344
	UPROPERTY()
	int32 EntitiesUpdatedPerFrame = 0; // 0x0348

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x145384b00
	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x145384e30
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetPlayersHidden(bool bHidePlayers); // thunk 0x145385800

	AMinimap(const FObjectInitializer& ObjectInitializer); // 0x14542deb0

	// 0x145453070: places EntitiesUpdatedPerFrame pooled player renderers per frame from the minimap subsystem entries
	void UpdateMinimap();
	virtual void BeginPlay() override;               // slot 114, 0x145436800
	virtual void Tick(float DeltaSeconds) override;  // slot 158, 0x145458140
};
