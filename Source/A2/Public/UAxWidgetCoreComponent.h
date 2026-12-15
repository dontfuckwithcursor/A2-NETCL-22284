// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/WidgetComponent.h"
#include "UObject/NoExportTypes.h"
#include "UAxWidgetCoreComponent.generated.h"

class AAxWidgetView;
class UMaterialInstance;
class UTextureRenderTarget2D;

// shipping size 0x730
UCLASS(Blueprintable, BlueprintType, Config=Engine, EditInlineNew)
class A2_API UAxWidgetCoreComponent : public UWidgetComponent
{
	GENERATED_BODY()

public:
	// ctor 0x14555f3f0
	UAxWidgetCoreComponent(const FObjectInitializer& ObjectInitializer);

	bool bWidgetReturned = true;                     // shipping +0x6A0 (non-reflected; name INFERRED): the widget is parked at HomeTransform
	FTransform HomeTransform = FTransform::Identity; // shipping +0x6B0 (non-reflected; name INFERRED): ctor identity, ReturnWidget's target

	UPROPERTY()
	TObjectPtr<UMaterialInstance> ViewMaterial; // 0x0710
	UPROPERTY(Transient)
	TArray<FWidgetView> WidgetViews; // 0x0718

	UFUNCTION(BlueprintCallable, Category="A2")
	UTextureRenderTarget2D* AxGetRenderTarget(); // thunk 0x14535d280
	UFUNCTION(BlueprintCallable, Category="A2")
	AAxWidgetView* CreateAxWidgetView(); // thunk 0x14535d500
	UFUNCTION(BlueprintCallable, Category="A2")
	void RequestWidgetAtTransform(const FTransform& SpawnTransform); // thunk 0x14535dd60
	UFUNCTION(BlueprintCallable, Category="A2")
	AAxWidgetView* RequestWidgetView(); // thunk 0x14535de70
	UFUNCTION(BlueprintCallable, Category="A2")
	void ReturnWidget(); // thunk 0x14535df90
	UFUNCTION(BlueprintCallable, Category="A2")
	void ReturnWidgetView(AAxWidgetView* WidgetView); // thunk 0x142dfaff0

	virtual void BeginPlay() override; // slot 118, 0x145564af0
};
