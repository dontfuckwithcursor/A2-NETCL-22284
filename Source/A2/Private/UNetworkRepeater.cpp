// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x14477d6c0): cited-game function CHANGED since CL 22284 (0x1446cb640); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1447236c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145382670); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453de740): cited-game function CHANGED since CL 22284 (0x145387ce0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145392820); re-reconstruct from the 31419 binary
#include "UNetworkRepeater.h"
#include "A2LuauClasses.h"
#include "NetworkedObjectPrefab.h"
#include "UNetEventsManager.h"
#include "Engine/World.h"

// native thunk 0x145384790
// impl 0x1453ee9e0
void UNetworkRepeater::BindLuauClasses(ULuauVM* luauVM)
{
	// 0x1453ee9e0: getGlobal "_G" on luauVM's state (+0x458), LuaBridge beginClass "NetworkRepeater" (0x1453de740) with no
	// members, then the two stack-pop epilogues: only the (empty) class table _G.NetworkRepeater is created.
	if (lua_State* L = A2LuauClasses::StateOf(luauVM))
	{
		LuauBinding::EnsureGlobalClassTable(L, "NetworkRepeater");
	}
}

// slot 200, 0x145392820[22284]: Super (0x14477d6c0), then the server listener "<prefab node Idx>_OnServer" (AddServerListener 0x145382670[22284]).
void UNetworkRepeater::LuauSlot200_BindGameData()
{
	Super::LuauSlot200_BindGameData();
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>(); // 0x14473bc00
	NetEventsManager->AddServerListener(this, &UNetworkRepeater::HandleServerEvent, GetPrefabNode(RootRef.Id)->GetData()->Idx.ToString(EGuidFormats::DigitsWithHyphens) + FString("_OnServer")); // 0x1447236c0[22284]
}

// 0x145408300: ProcessMulticastDelegate (0x14322ca20) on +0x478.
void UNetworkRepeater::HandleServerEvent()
{
	OnServerEvent.ProcessMulticastDelegate<UObject>(nullptr);
}

// ctor 0x1453e3aa0 (shipping; ULuauBehavior() 0x144748860 first)
UNetworkRepeater::UNetworkRepeater()
{
	PrimaryComponentTick.bCanEverTick = false; // byte +0x42 &= ~2
	ComponentName = FString("networkRepeater"); // +0x360
}
