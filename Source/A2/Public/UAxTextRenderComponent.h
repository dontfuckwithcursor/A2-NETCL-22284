// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/TextRenderComponent.h"
#include "UAxTextRenderComponent.generated.h"


// shipping size 0x580
UCLASS(Blueprintable, BlueprintType, Config=Engine, EditInlineNew)
class A2_API UAxTextRenderComponent : public UTextRenderComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float RenderCullDistanceInMeters = 0.f; // 0x0570
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float RenderCullDistanceSquared = 0.f; // 0x0574
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bShouldRegisterWithTextRendererSubsystem = false; // 0x0578
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bNeverFrustumCull = false; // 0x0579
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bTwoSided = false; // 0x057B

	UFUNCTION(BlueprintPure, Category="A2")
	float GetRenderCullDistance() const; // thunk 0x14534d080

	bool bCulledByTextRenderer = false; // shipping +0x569, non-reflected; written by UA2TextRendererSubsystem::Tick 0x145458710 (bin3 #3, Theo-approved)

	UAxTextRenderComponent(); // shipping 0x1454666b0

	virtual void BeginPlay() override;                                       // slot 118, 0x14546e050
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 119, 0x1454773d0
};
