// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1446b6aa0): cited-game function CHANGED since CL 22284 (0x14463cd80); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446fb830): owned function CHANGED since CL 22284 (0x14467e880); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446fc9b0): owned function CHANGED since CL 22284 (0x14467faa0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// Detached value first (+0x78), then the bound node (+0x28, set +0x70), else the default. See UNetVar.h.
#include "UStringNetVar.h"
#include "NetVarStore.h"
#include "NetVarSubscriptionRegistry.h"
#include "U_Interface_NetVarSystem.h"
#include "UNetVarSystem.h"
#include "UObject/Package.h"

UStringNetVar* UStringNetVar::Clone()
{
	FNetworkedVariable* Node = GetValueNode();
	return MakeString(Node != nullptr ? Node->Name : NAME_None, GetValue()); // 0x1446b6aa0 family: Make + copy of the value node
}

FString UStringNetVar::GetValue()
{
	FNetworkedVariable* Node = GetValueNode();
	return Node != nullptr && Node->Type == GNetVarTypeId_String ? static_cast<FNetworkedString*>(Node)->Value : FString();
}

UStringNetVar* UStringNetVar::MakeString(FName VariableName, const FString& Value)
{
	UStringNetVar* Var = NewObject<UStringNetVar>(GetTransientPackage());
	FNetworkedString* Node = new FNetworkedString(VariableName, Value);
	NetVarTrackStringAllocation(Node);
	Var->LocalNode.Emplace(FNetVarNodePtr(Node));
	return Var;
}

void UStringNetVar::SetValue(const FString& Value)
{
	if (LocalNode.IsSet() && LocalNode.GetValue().IsValid() && LocalNode.GetValue()->Type == GNetVarTypeId_String)
	{
		static_cast<FNetworkedString*>(LocalNode.GetValue().Get())->Value = Value;
	}
	if (Ref.IsSet() && Ref.GetValue().Id.StoreData != nullptr)
	{
		NetVarSetString(Ref.GetValue(), Value);
	}
}

void UStringNetVar::Subscribe(const FString& Label, FUpdateEvent Event)
{
	if (!Ref.IsSet() || Ref.GetValue().Holder == nullptr || Ref.GetValue().Holder->SubscriptionManager == nullptr)
	{
		return;
	}
	Ref.GetValue().Holder->SubscriptionManager->SubscribeValue<FNetworkedString, FString>(Ref.GetValue(), this, GNetVarTypeId_String,
		[Event](const FString& Value) { Event.ExecuteIfBound(Value); });
}

