// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "ALevelEditorGizmoParent.h"
#include "ALevelEditorSelectableObject.generated.h"

class UActorComponent;

// shipping size 0x2D8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ALevelEditorSelectableObject : public ALevelEditorGizmoParent
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UActorComponent> Selectable; // 0x02D0

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 115, 0x145476fa0
};
