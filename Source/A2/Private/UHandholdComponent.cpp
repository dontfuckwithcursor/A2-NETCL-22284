// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x14540df20): owned function CHANGED since CL 22284 (0x145391110); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453e82b0): owned function CHANGED since CL 22284 (0x145398280); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1454718c0); re-reconstruct from the 31419 binary
// NOTE: done: GetGrabbableComponent (impl 0x1454f7ca0), SetHandHoldColor (impl 0x1455106b0). No virtuals file.
#include "UHandholdComponent.h"
#include "AA2ClimbingHoldActor.h"
#include "UA2CosmeticLoadout.h"
#include "UGrabbableComponent.h"

// native thunk 0x14537f110
UGrabbableComponent* UHandholdComponent::GetGrabbableComponent() const
{
	AActor* Owner = GetOwner();
	if (!Owner || !Owner->IsA<AA2ClimbingHoldActor>())
	{
		return nullptr;
	}
	return Cast<UGrabbableComponent>(Owner->FindComponentByClass(UGrabbableComponent::StaticClass()));
}

// native thunk 0x1453802d0
void UHandholdComponent::SetHandHoldColor(const FLinearColor& Color)
{
	if (AA2ClimbingHoldActor* Hold = Cast<AA2ClimbingHoldActor>(GetOwner()))
	{
		Hold->CosmeticLoadout->SetMaterialVector4ParameterWithLinearColor(EA2CosmeticMaterialVec4Param::BaseColor, Color);
	}
}

// ctor 0x1454e6280 (shipping; ULuauBehavior() 0x144748860 first)
UHandholdComponent::UHandholdComponent()
{
	PrimaryComponentTick.bCanEverTick = false; // byte +0x42 &= 0xF9
	PrimaryComponentTick.bStartWithTickEnabled = false;
	ComponentName = FString("handhold"); // +0x360
}
