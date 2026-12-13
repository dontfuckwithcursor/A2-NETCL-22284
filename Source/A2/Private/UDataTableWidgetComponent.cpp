// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 5 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=same).
// NOTE: Complete. Ctor 0x14542f7b0 is a default ctor with no member setup. The three overridden virtuals (BeginPlay slot 118,
// NOTE:   OnVisibilityChanged slot 163, DrawWidgetToRenderTarget slot 345) are one-instruction thunks to the parent implementation.
#include "UDataTableWidgetComponent.h"

// ctor 0x14542f7b0
UDataTableWidgetComponent::UDataTableWidgetComponent()
{
}

// slot 118, 0x1454375e0
void UDataTableWidgetComponent::BeginPlay()
{
	Super::BeginPlay();
}

// slot 163, 0x14544a440
void UDataTableWidgetComponent::OnVisibilityChanged()
{
	Super::OnVisibilityChanged();
}

// slot 345, 0x14543cb80
void UDataTableWidgetComponent::DrawWidgetToRenderTarget(float DeltaTime)
{
	Super::DrawWidgetToRenderTarget(DeltaTime);
}
