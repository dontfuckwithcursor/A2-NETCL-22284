// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1447236c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145392110); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14540de30): cited-game function CHANGED since CL 22284 (0x1453b3e00); re-reconstruct from the 31419 binary
// NOTE: Done: all 4 UFUNCTIONs. The *OverlappedOnServer handlers broadcast the BlueprintAssignable delegates; the
// NOTE:   *EmitNetEvent functions send a UNetEventsManager event (SendEvent 0x14541f9d0). (mc helper #44) Event names are the prefab
// NOTE:   node's Idx (NetworkedObjectPrefab.h: GetPrefabNode(RootRef.Id)->GetData() 0x1447236c0[22284], data +0x10) +
// NOTE:   "_DriftballControlPanel_RestartButtonHit_OnServer" / "_DriftballControlPanel_PracticeModeButtonHit_OnServer".
// NOTE: Left: ULuauBehavior game-virtual slot 199 (0x145392110[22284]) registers the two server listeners (-> *OverlappedOnServer);
// NOTE:   ULuauBehavior doesn't declare those virtuals yet. EndPlay is only a Super thunk.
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
	NetEventsManager->SendEvent(GetPrefabNode(RootRef.Id)->GetData()->Idx + EventSuffix); // 0x1447236c0[22284], operator+ 0x140fd30a0, 0x14541f9d0
}

// native thunk 0x145371fc0
void UDriftballControlPanelComponent::RestartButtonEmitNetEvent()
{
	// (also inlined into ADriftballControlPanel::RestartButtonOverlapped)
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>();
	const FString EventSuffix = FString("_DriftballControlPanel_RestartButtonHit_OnServer"); // FString_Ansi
	NetEventsManager->SendEvent(GetPrefabNode(RootRef.Id)->GetData()->Idx + EventSuffix); // 0x1447236c0[22284], operator+ 0x140fd30a0, 0x14541f9d0
}

// native thunk 0x145371fe0
void UDriftballControlPanelComponent::RestartButtonOverlappedOnServer()
{
	RestartButtonHit.Broadcast();
}

// ctor 0x1453e2e80 (shipping; ULuauBehavior() 0x144748860 first)
UDriftballControlPanelComponent::UDriftballControlPanelComponent()
{
	PrimaryComponentTick.bCanEverTick = false; // byte +0x42 &= ~2
	ComponentName = FString("driftballControlPanel"); // +0x360
}
