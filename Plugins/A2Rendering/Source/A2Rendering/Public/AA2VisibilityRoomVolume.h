// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2RenderingTypes.h"
#include "GameFramework/Actor.h"
#include "UObject/NoExportTypes.h"
#include "AA2VisibilityRoomVolume.generated.h"

class UAxVisibilityRoomSubsystem;

// shipping size 0x2F8
UCLASS(Blueprintable, BlueprintType, Abstract, Config=Engine)
class A2RENDERING_API AA2VisibilityRoomVolume : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float MaxDrawDistance = 0.f; // 0x02A0
	UPROPERTY()
	FBoxSphereBounds LooseBounds; // 0x02A8
	UPROPERTY()
	TArray<FPlane> ConvexPlanes; // 0x02E0
	UPROPERTY(Transient)
	TObjectPtr<UAxVisibilityRoomSubsystem> RoomManager; // 0x02F0

	virtual void BeginPlay() override;                                 // 0x1451d4470[22284]
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // 0x1451da140[22284]
};
