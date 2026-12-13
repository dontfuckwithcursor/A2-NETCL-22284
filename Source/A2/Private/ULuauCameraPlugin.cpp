// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1455208b0): owned function CHANGED since CL 22284 (0x145455b10); re-reconstruct from the 31419 binary
// NOTE:   BeginPlay (118) / TickComponent (121) are shared Super jump thunks. ctor not decompiled (inlined in the ictor).
// NOTE: Findings: AActor vtable slot 222 (+0x6F0) = FindComponentByClass.
#include "ULuauCameraPlugin.h"
#include "A2LuauClasses.h"
#include "UCameraLoader.h"
#include "GameFramework/Actor.h"

// slot 116, shipping 0x145533390
void ULuauCameraPlugin::InitializeComponent()
{
	Super::InitializeComponent();
	CameraLoader = Cast<UCameraLoader>(GetOwner()->FindComponentByClass(UCameraLoader::StaticClass()));
}

// native thunk 0x145384690, impl 0x1455264a0
void ULuauCameraPlugin::BindLuauClasses(ULuauVM* luauVM)
{
	// 0x1455264a0: the class table _G.Camera (LuaBridge beginClass; its members come from reflection here)
	if (lua_State* L = A2LuauClasses::StateOf(luauVM))
	{
		LuauBinding::EnsureGlobalClassTable(L, "Camera");
	}
}

// ctor 0x1455208b0 (shipping; UActorComponent() first)
ULuauCameraPlugin::ULuauCameraPlugin()
{
	PrimaryComponentTick.bCanEverTick = true; // byte +0x42 |= 2
	bWantsInitializeComponent = true;         // byte +0x92 |= 0x80
	// NOTE: shipping also initializes non-reflected state that has no member here: word +0xD0 = 0x0A00 (+0xD1 = 10),
	// int +0xE0 = result of the folded thunk 0x14533c320 (FNetworkVersion::GetNetworkCompatibleChangelist body), +0xD8..+0x130 zeroed.
}
