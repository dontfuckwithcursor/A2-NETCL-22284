// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1447236c0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14540de30): cited-game function CHANGED since CL 22284 (0x1453b3e00); re-reconstruct from the 31419 binary
// NOTE: Done: all 4 UFUNCTIONs. The *OverlappedOnServer handlers broadcast the BlueprintAssignable delegates; the
// NOTE:   *EmitNetEvent functions send a UNetEventsManager event (SendEvent 0x14541f9d0). (mc helper #44) Event names are the prefab
// NOTE:   node's Idx (NetworkedObjectPrefab.h: GetPrefabNode(RootRef.Id)->GetData() 0x1447236c0[22284], data +0x10) +
// NOTE:   "_DriftballControlPanel_RestartButtonHit_OnServer" / "_DriftballControlPanel_PracticeModeButtonHit_OnServer".
// NOTE: Done (CL 31419): slot 200 0x1453e8ef0 (CL 22284 slot 199 0x145392110) registers the two server listeners. EndPlay is only a Super thunk.
// NOTE: Findings: 0x14541f9d0 = UNetEventsManager send: if the manager is server-side (+0x108) it fires locally (0x1446d94f0);
// NOTE:   else, with a channel (+0x110), it either queues {pending args, name} into +0x1C8 or calls Event::entOnClient.
#include "UDriftballControlPanelComponent.h"
#include "NetworkedObjectPrefab.h"
#include "UNetEventsManager.h"
#include "Engine/World.h"

// native thunk 0x145371f80
void UDriftballControlPanelComponent::PracticeButtonOverlappedOnServer()
{
	PracticeModeButtonHit.Broadcast();
}

// native thunk 0x145371fa0
void UDriftballControlPanelComponent::PracticeModeButtonEmitNetEvent()
{
	// impl 0x14540de30 (also inlined into ADriftballControlPanel::PracticeButtonOverlapped)
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>();
	const FString EventSuffix = FString("_DriftballControlPanel_PracticeModeButtonHit_OnServer"); // FString_Ansi
	NetEventsManager->SendEvent(GetPrefabNode(RootRef.Id)->GetData()->Idx.ToString(EGuidFormats::DigitsWithHyphens) + EventSuffix); // 0x1447236c0[22284], operator+ 0x140fd30a0, 0x14541f9d0
}

// native thunk 0x145371fc0
void UDriftballControlPanelComponent::RestartButtonEmitNetEvent()
{
	// (also inlined into ADriftballControlPanel::RestartButtonOverlapped)
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>();
	const FString EventSuffix = FString("_DriftballControlPanel_RestartButtonHit_OnServer"); // FString_Ansi
	NetEventsManager->SendEvent(GetPrefabNode(RootRef.Id)->GetData()->Idx.ToString(EGuidFormats::DigitsWithHyphens) + EventSuffix); // 0x1447236c0[22284], operator+ 0x140fd30a0, 0x14541f9d0
}

// native thunk 0x145371fe0
void UDriftballControlPanelComponent::RestartButtonOverlappedOnServer()
{
	RestartButtonHit.Broadcast();
}

// slot 200, 0x1453e8ef0. Shipping builds the prefix as the prefab data's 31419 FGuid (+0x10) .ToString(DigitsWithHyphens) (0x1410e9f00);
// see the NetworkedObjectPrefab.h Idx note.
void UDriftballControlPanelComponent::LuauSlot200_BindGameData()
{
	Super::LuauSlot200_BindGameData(); // 0x144751f70
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>(); // +0xA0 / 0x14370bda0, 0x14473bc00
	NetEventsManager->AddServerListener(this, &UDriftballControlPanelComponent::RestartButtonOverlappedOnServer,
		GetPrefabNode(RootRef.Id)->GetData()->Idx.ToString(EGuidFormats::DigitsWithHyphens) + FString("_DriftballControlPanel_RestartButtonHit_OnServer")); // 0x1447c5130, 0x1453d9c40 (0x145408300)
	NetEventsManager->AddServerListener(this, &UDriftballControlPanelComponent::PracticeButtonOverlappedOnServer,
		GetPrefabNode(RootRef.Id)->GetData()->Idx.ToString(EGuidFormats::DigitsWithHyphens) + FString("_DriftballControlPanel_PracticeModeButtonHit_OnServer")); // (0x14540de20)
}

// ctor 0x1453e2e80 (shipping; ULuauBehavior() 0x144748860 first)
UDriftballControlPanelComponent::UDriftballControlPanelComponent()
{
	PrimaryComponentTick.bCanEverTick = false; // byte +0x42 &= ~2
	ComponentName = FString("driftballControlPanel"); // +0x360
}
