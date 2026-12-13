// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2RenderingTypes.h"
#include "GameFramework/Actor.h"
#include "AA2VisibilityRoomWindow.generated.h"

class AA2VisibilityRoomVolume;
class UShapeComponent;

// shipping size 0x2C8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2RENDERING_API AA2VisibilityRoomWindow : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float MaxDrawDistance = 0.f; // 0x02A0
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UShapeComponent> Shape; // 0x02A8
	UPROPERTY(EditAnywhere, Category="A2")
	bool bAutoDetectRooms = false; // 0x02B0
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<AA2VisibilityRoomVolume> RoomA; // 0x02B8
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<AA2VisibilityRoomVolume> RoomB; // 0x02C0

	virtual void BeginPlay() override;                                 // 0x144ac9350
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // 0x144acff30
};
