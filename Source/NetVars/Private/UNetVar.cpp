// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1446bdc30): cited-game function CHANGED since CL 22284 (0x1446443b0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446d1430): owned function CHANGED since CL 22284 (0x144655f30); re-reconstruct from the 31419 binary
#include "UNetVar.h"
#include "NetVarStore.h"
#include "NetVarSubscriptionRegistry.h"
#include "U_Interface_NetVarSystem.h"
#include "UNetVarSystem.h"

FNetworkedVariable* UNetVar::GetValueNode() const
{
	if (LocalNode.IsSet() && LocalNode.GetValue().IsValid())
	{
		return LocalNode.GetValue().Get();
	}
	if (Ref.IsSet() && Ref.GetValue().Id.StoreData != nullptr)
	{
		const FNetVarId& Id = Ref.GetValue().Id;
		return (Id.Local.PoolSelect == 0 ? Id.StoreData->Records0 : Id.StoreData->Records1).GetData()[Id.Local.Index]->Node;
	}
	return nullptr;
}

void UNetVar::BindRef(const FNetVarRef& InRef)
{
	Ref.Reset();
	Ref.Emplace(InRef);
}

void UNetVar::BeginDestroy()
{
	if (Ref.IsSet() && Ref.GetValue().Holder != nullptr && Ref.GetValue().Holder->SubscriptionManager != nullptr)
	{
		Ref.GetValue().Holder->SubscriptionManager->Context->SubscriptionRegistry->UnregisterAll(this); // 0x1446f7fe0
	}
	Ref.Reset();
	LocalNode.Reset();
	Super::BeginDestroy();
}
