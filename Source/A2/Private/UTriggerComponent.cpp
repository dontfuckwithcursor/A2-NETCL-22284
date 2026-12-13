// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1447234e0): owned function CHANGED since CL 22284 (0x1453ba310); re-reconstruct from the 31419 binary
// NOTE: (mc helper #27) done: ctor 0x145430370, BeginPlay (slot 118) 0x1453ec3e0; layout asserted.
// NOTE: slot 206 0x1447234e0 (LuauSlot206_DrawImGuiDebug): "Hide Trigger" / "Show Trigger" buttons (ImGui::Button 0x14446afd0).
// NOTE: Slots verified against the ULuauBehavior vtable 0x1480fa910: only 0 (implicit dtor 0x1453a4350), 118 and 206 differ. No UFUNCTIONs.
// NOTE: The shipping class tail +0x458..+0x45F is alignment padding (USceneComponent is 16-byte aligned); the ctor never writes it.
#include "UTriggerComponent.h"
#include "imgui.h"
#include "Components/StaticMeshComponent.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(ULuauBehavior) == 0x450, "ULuauBehavior shipping size 0x450");
static_assert(STRUCT_OFFSET(UTriggerComponent, meshComponent) == 0x450, "shipping +0x450");
static_assert(sizeof(UTriggerComponent) == 0x460, "UTriggerComponent shipping size 0x460");
#endif

// 0x145430370: default ctor (ULuauBehavior() 0x144748860 without an initializer). ComponentName (+0x360) is move-assigned from a
// temporary FString built from the ANSI literal (FString_Ansi).
UTriggerComponent::UTriggerComponent()
{
	ComponentName = FString("trigger");
}

// slot 118, 0x1453ec3e0: jmp 0x144752a70 (ULuauBehavior::BeginPlay, itself a folded jmp to UActorComponent::BeginPlay)
void UTriggerComponent::BeginPlay()
{
	Super::BeginPlay();
}

// slot 206, 0x1447234e0. meshComponent is read directly each time (+0x450); IsVisible = vtable +0x510 (USceneComponent slot 162).
void UTriggerComponent::LuauSlot206_DrawImGuiDebug()
{
	if (meshComponent)
	{
		const bool bMeshVisible = meshComponent->IsVisible();
		if (bMeshVisible)
		{
			if (ImGui::Button("Hide Trigger")) // 0x14446afd0
			{
				meshComponent->SetVisibility(false, true); // 0x1437e13f0
			}
		}
		else if (ImGui::Button("Show Trigger"))
		{
			meshComponent->SetVisibility(true, true);
		}
	}
}
