// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14472a150); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454e6a10): owned function CHANGED since CL 22284 (0x145456470); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145500630): owned function CHANGED since CL 22284 (0x145471ca0); re-reconstruct from the 31419 binary
// NOTE: (mc helper #27) done: ctor 0x1454e6a10, slot 197 (LuauSlot197_OnServerDataChanged) 0x145500630; layout asserted.
// NOTE: Slots verified against the ULuauBehavior vtable 0x1480fa910: only 0 (implicit dtor 0x1453a4010, frees Text) and 196 differ.
// NOTE:   No UFUNCTIONs.
// NOTE: The ctor exposes "Text" and "bBillboard" as Luau net vars through 0x14472a150[22284], an out-of-line helper of the (undeclared)
// NOTE:   ULuauBehavior +0x230 helper type with 15 call sites in ULuauBehavior subclass ctors (URockWallQuestComponent too). It is
// NOTE:   now the ULuauBehavior member AddNetworkedProperty (mc #37).
// NOTE: The shipping tail +0x478..+0x47F is alignment padding (USceneComponent is 16-byte aligned).
#include "UTextComponent.h"
#include "Components/TextRenderComponent.h"
#include "GameFramework/Actor.h"
#include "Materials/MaterialInterface.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(ULuauBehavior) == 0x450, "ULuauBehavior shipping size 0x450");
static_assert(STRUCT_OFFSET(UTextComponent, bBillboard) == 0x450, "shipping +0x450");
static_assert(STRUCT_OFFSET(UTextComponent, BillboardTextMaterial) == 0x458, "shipping +0x458");
static_assert(STRUCT_OFFSET(UTextComponent, InitialTextMaterial) == 0x460, "shipping +0x460");
static_assert(STRUCT_OFFSET(UTextComponent, Text) == 0x468, "shipping +0x468");
static_assert(sizeof(UTextComponent) == 0x480, "UTextComponent shipping size 0x480");
#endif

// CL 31419: the networked properties are registered per class by slot 192 (FLuauBehaviorNetworkedProperties::AddNetworkedProperty 0x1447d5f50),
// no longer by the ctor (CL 22284 ULuauBehavior::AddNetworkedProperty 0x14472a150[22284]).

// 0x1454e6a10: default ctor (ULuauBehavior() 0x144748860 without an initializer). Member defaults (bBillboard, both materials, Text)
// are the header initializers. ComponentName is move-assigned from an ANSI-built temporary; DefaultNetVarNames = {} is TSet's
// initializer_list operator= (inlined Reset, then Append 0x1453e79a0 with an empty list); both properties use UTextComponent::StaticClass.
UTextComponent::UTextComponent()
{
	ComponentName = FString("QuestText");
	DefaultNetVarNames = {};
}

// slot 197, 0x145500630. Owner = OwnerPrivate (+0x98); FindComponentByClass = AActor vtable +0x6F0 (slot 222) with
// UTextRenderComponent::StaticClass (no Cast: the template's C-style cast). Text.IsEmpty() = `ArrayNum <= 1`. GetMaterial / SetMaterial =
// UPrimitiveComponent slots 200 / 205; SetText 0x14381d5f0 takes FText::FromString(Text) (0x141060460, copy overload).
void UTextComponent::LuauSlot197_OnServerDataChanged()
{
	Super::LuauSlot197_OnServerDataChanged();
	if (AActor* Owner = GetOwner())
	{
		if (UTextRenderComponent* TextRender = Owner->FindComponentByClass<UTextRenderComponent>())
		{
			if (Text.IsEmpty())
			{
				Text = FString("Text");
			}
			if (!InitialTextMaterial)
			{
				InitialTextMaterial = TextRender->GetMaterial(0);
			}
			if (bBillboard)
			{
				if (BillboardTextMaterial)
				{
					TextRender->SetMaterial(0, BillboardTextMaterial);
				}
			}
			else
			{
				TextRender->SetMaterial(0, InitialTextMaterial);
			}
			TextRender->SetText(FText::FromString(Text));
		}
	}
}

// slot 192, 0x1454f8fa0: one 0x1447d5f50 call per property (UTextComponent::StaticClass() = Z_Construct_UClass_UTextComponent_NoRegister each time).
void UTextComponent::LuauSlot192_RegisterNetworkedProperties(FLuauBehaviorNetworkedProperties& Out)
{
	Out.AddNetworkedProperty(UTextComponent::StaticClass(), "Text", "Text", false);
	Out.AddNetworkedProperty(UTextComponent::StaticClass(), "bBillboard", "bBillboard", false);
}
