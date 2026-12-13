// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1446b6aa0): cited-game function CHANGED since CL 22284 (0x14463cd80); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446fbd30): owned function CHANGED since CL 22284 (0x14467ef00); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446fc860): owned function CHANGED since CL 22284 (0x14467f9c0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// Detached value first (+0x78), then the bound node (+0x28, set +0x70), else the default. See UNetVar.h.
#include "UNumberNetVar.h"
#include "NetVarStore.h"
#include "NetVarSubscriptionRegistry.h"
#include "U_Interface_NetVarSystem.h"
#include "UNetVarSystem.h"
#include "UObject/Package.h"

UNumberNetVar* UNumberNetVar::Clone()
{
	FNetworkedVariable* Node = GetValueNode();
	return MakeNumber(Node != nullptr ? Node->Name : NAME_None, GetValue()); // 0x1446b6aa0 family: Make + copy of the value node
}

float UNumberNetVar::GetValue()
{
	FNetworkedVariable* Node = GetValueNode();
	return Node != nullptr && Node->Type == GNetVarTypeId_Number ? static_cast<FNetworkedNumber*>(Node)->Value : 0.f;
}

UNumberNetVar* UNumberNetVar::MakeNumber(FName VariableName, float Value)
{
	UNumberNetVar* Var = NewObject<UNumberNetVar>(GetTransientPackage());
	FNetworkedNumber* Node = new FNetworkedNumber(VariableName, Value);
	NetVarTrackNumberAllocation(Node);
	Var->LocalNode.Emplace(FNetVarNodePtr(Node));
	return Var;
}

void UNumberNetVar::SetValue(float Value)
{
	if (LocalNode.IsSet() && LocalNode.GetValue().IsValid() && LocalNode.GetValue()->Type == GNetVarTypeId_Number)
	{
		static_cast<FNetworkedNumber*>(LocalNode.GetValue().Get())->Value = Value;
	}
	if (Ref.IsSet() && Ref.GetValue().Id.StoreData != nullptr)
	{
		NetVarSetNumber(Ref.GetValue(), Value);
	}
}

void UNumberNetVar::Subscribe(const FString& Label, FUpdateEvent Event)
{
	if (!Ref.IsSet() || Ref.GetValue().Holder == nullptr || Ref.GetValue().Holder->SubscriptionManager == nullptr)
	{
		return;
	}
	Ref.GetValue().Holder->SubscriptionManager->SubscribeValue<FNetworkedNumber, float>(Ref.GetValue(), this, GNetVarTypeId_Number,
		[Event](const float& Value) { Event.ExecuteIfBound(Value); });
}

