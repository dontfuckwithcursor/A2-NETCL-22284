// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2RenderingTypes.h"
#include "AA2VisibilityRoomVolume.h"
#include "AA2VisibilityRoomBox.generated.h"

class UBoxComponent;

// shipping size 0x300
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2RENDERING_API AA2VisibilityRoomBox : public AA2VisibilityRoomVolume
{
	GENERATED_BODY()

public:
	UPROPERTY(Instanced)
	TObjectPtr<UBoxComponent> BoxTrigger; // 0x02F8
};
