// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1446b6aa0): cited-game function CHANGED since CL 22284 (0x14463cd80); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446fb960): owned function CHANGED since CL 22284 (0x14467e9b0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446fcb00): owned function CHANGED since CL 22284 (0x14467fb80); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// Detached value first (+0x78), then the bound node (+0x28, set +0x70), else the default. See UNetVar.h.
#include "UVectorNetVar.h"
#include "NetVarStore.h"
#include "NetVarSubscriptionRegistry.h"
#include "U_Interface_NetVarSystem.h"
#include "UNetVarSystem.h"
#include "UObject/Package.h"

UVectorNetVar* UVectorNetVar::Clone()
{
	FNetworkedVariable* Node = GetValueNode();
	return MakeVector(Node != nullptr ? Node->Name : NAME_None, GetValue()); // 0x1446b6aa0 family: Make + copy of the value node
}

FVector UVectorNetVar::GetValue()
{
	FNetworkedVariable* Node = GetValueNode();
	return Node != nullptr && Node->Type == GNetVarTypeId_Vector3 ? static_cast<FNetworkedVector3*>(Node)->Value : FVector::ZeroVector;
}

UVectorNetVar* UVectorNetVar::MakeVector(FName VariableName, const FVector& Value)
{
	UVectorNetVar* Var = NewObject<UVectorNetVar>(GetTransientPackage());
	FNetworkedVector3* Node = new FNetworkedVector3(VariableName, Value);
	// vector nodes have no allocation counter
	Var->LocalNode.Emplace(FNetVarNodePtr(Node));
	return Var;
}

void UVectorNetVar::SetValue(const FVector& Value)
{
	if (LocalNode.IsSet() && LocalNode.GetValue().IsValid() && LocalNode.GetValue()->Type == GNetVarTypeId_Vector3)
	{
		static_cast<FNetworkedVector3*>(LocalNode.GetValue().Get())->Value = Value;
	}
	if (Ref.IsSet() && Ref.GetValue().Id.StoreData != nullptr)
	{
		NetVarSetVector(Ref.GetValue(), Value);
	}
}

void UVectorNetVar::Subscribe(const FString& Label, FUpdateEvent Event)
{
	if (!Ref.IsSet() || Ref.GetValue().Holder == nullptr || Ref.GetValue().Holder->SubscriptionManager == nullptr)
	{
		return;
	}
	Ref.GetValue().Holder->SubscriptionManager->SubscribeValue<FNetworkedVector3, FVector>(Ref.GetValue(), this, GNetVarTypeId_Vector3,
		[Event](const FVector& Value) { Event.ExecuteIfBound(Value); });
}

