// @wip (CL 31419 delta)
// TODO(ida31419 0x145560330): owned function CHANGED since CL 22284 (0x145499de0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14556a3d0): cited-game function CHANGED since CL 22284 (0x1454a97c0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145570d50): cited-game function CHANGED since CL 22284 (0x1454b0fb0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145571360): cited-game function CHANGED since CL 22284 (0x1454b3240); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1455781b0): cited-game function CHANGED since CL 22284 (0x1454ba6a0); re-reconstruct from the 31419 binary
// NOTE: mc helper #3 (2026-12-05): all 9 UFUNCTION bodies, the ctor (0x145560330) and the own virtual overrides
// NOTE:   (BeginPlay 0x145564ed0, Multicast_DropOnSocket_Implementation slot 349 0x145572160) reconstructed from IDA/disasm.
// NOTE: Impl EAs: DropOnSocket 0x14556a3d0 (IDA had it named DoThingLater), DoThingLater 0x14556a230, HighlightZone 0x145570d50,
// NOTE:   IsInRange 0x145571360, OnSocketedGrabbableGrabbed 0x1455781b0, OnZoneBeginOverlap 0x145579080, UnhighlightZone 0x145594de0.
// NOTE: OnZoneEndOverlap is empty in shipping (exec thunk 0x14537b260 calls the COMDAT-folded empty function).
// NOTE: Layout: no non-reflected members (SMC ends 0x5E0, HighlightTimer ends 0x638, size 0x640); asserted below.
// NOTE: Findings: the DropOnSocket debug print is GEngine->AddOnScreenDebugMessage (0x140faad80, empty in shipping, no GEngine null check).
// NOTE: BeginPlay's last call is UA2AnimationSubsystem::AttachToSocket 0x1453b98b0 (guarded against a missing renderer / instance id, see there).
#include "UGrabbableSocketComponent.h"
#include "AVRPawn.h"
#include "APlayerRenderer.h"
#include "UA2AnimationSubsystem.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "TimerManager.h"
#include "UGrabbableComponent.h"
#include "UGrabComponent.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UGrabbableSocketComponent, SocketName) == 0x5F0, "UGrabbableSocketComponent::SocketName +0x5F0");
static_assert(STRUCT_OFFSET(UGrabbableSocketComponent, FullSocketBehavior) == 0x5F8, "UGrabbableSocketComponent::FullSocketBehavior +0x5F8");
static_assert(STRUCT_OFFSET(UGrabbableSocketComponent, EmptyHighlightColor) == 0x5FC, "UGrabbableSocketComponent::EmptyHighlightColor +0x5FC");
static_assert(STRUCT_OFFSET(UGrabbableSocketComponent, FullHighlightColor) == 0x60C, "UGrabbableSocketComponent::FullHighlightColor +0x60C");
static_assert(STRUCT_OFFSET(UGrabbableSocketComponent, GrabbableHighlightColor) == 0x61C, "UGrabbableSocketComponent::GrabbableHighlightColor +0x61C");
static_assert(STRUCT_OFFSET(UGrabbableSocketComponent, SocketedGrabbable) == 0x630, "UGrabbableSocketComponent::SocketedGrabbable +0x630");
static_assert(STRUCT_OFFSET(UGrabbableSocketComponent, ZoneMaterial) == 0x638, "UGrabbableSocketComponent::ZoneMaterial +0x638");
static_assert(STRUCT_OFFSET(UGrabbableSocketComponent, HighlightTimer) == 0x640, "UGrabbableSocketComponent::HighlightTimer +0x640");
static_assert(sizeof(UGrabbableSocketComponent) == 0x650, "UGrabbableSocketComponent size 0x650");
#endif

// ctor 0x145560330 (ictor 0x145379100 tail-jumps here). Starts with FObjectInitializer::Get() -> default ctor.
UGrabbableSocketComponent::UGrabbableSocketComponent()
{
	PrimaryComponentTick.bCanEverTick = false; // +0x42 &= ~2
	FullSocketBehavior = FullSocketDropNew;
	EmptyHighlightColor = FLinearColor(0.2f, 1.0f, 0.2f, 1.0f);
	FullHighlightColor = FLinearColor(1.0f, 0.2f, 0.2f, 1.0f);
	GrabbableHighlightColor = FLinearColor(0.2f, 1.0f, 0.2f, 1.0f);
	SetCollisionProfileName(FName("OverlapOnlyProp")); // 0x1438269e0, bUpdateOverlaps = true
	SetSimulatePhysics(false);       // 0x143d7f1f0 (devirtualized in the ctor): BodyInstance.SetInstanceSimulatePhysics(false, false, false)
	SetGenerateOverlapEvents(true);  // 0x143796f90
}

// vslot 118 0x145564ed0
void UGrabbableSocketComponent::BeginPlay()
{
	Super::BeginPlay(); // 0x1438026d0
	ZoneMaterial = UMaterialInstanceDynamic::Create(GetMaterial(0), GetOwner());
	SetMaterial(0, ZoneMaterial);
	SetVisibility(false); // 0x1437e13f0(false, DirtyOnly)
	SetVisibility(true);  // 0x1437e13f0(true, DirtyOnly)
	OnComponentBeginOverlap.AddDynamic(this, &UGrabbableSocketComponent::OnZoneBeginOverlap); // 0x1453e7240
	if (AVRPawn* Pawn = Cast<AVRPawn>(GetOwner()))
	{
		// 0x145461320 world subsystem, renderer 0x1455b3510 (+0x944 instance id). Deviation: shipping passes these unchecked; a missing renderer or an
		// instance id of -1 (before the chassis is applied) would crash the editor build's range checks, so the attach is skipped then.
		UA2AnimationSubsystem* AnimationSubsystem = GetWorld()->GetSubsystem<UA2AnimationSubsystem>();
		const APlayerRenderer* Renderer = Pawn->GetRenderer();
		if (AnimationSubsystem != nullptr && Renderer != nullptr && Renderer->AnimationInstanceId != -1)
		{
			AnimationSubsystem->AttachToSocket(Renderer->AnimationInstanceId, SocketName, FMatrix::Identity, this); // 0x1453b98b0
		}
	}
}

// native thunk 0x14537a2a0, impl 0x14556a230
void UGrabbableSocketComponent::DoThingLater()
{
	UGrabbableComponent* Grabbable = SocketedGrabbable;
	SocketedGrabbable = nullptr;
	DropOnSocket(Grabbable);
}

// native thunk 0x14537a2c0, impl 0x14556a3d0
bool UGrabbableSocketComponent::DropOnSocket(UGrabbableComponent* Grabbable)
{
	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Green, FString::Printf(TEXT("DROP!  DropOnSocket: %s, auth: %d"), *GetName(), GetOwner()->GetLocalRole() == ROLE_Authority));

	if (Grabbable == SocketedGrabbable)
	{
		return true;
	}

	if (SocketedGrabbable != nullptr)
	{
		if (FullSocketBehavior == FullSocketDropNew)
		{
			return false;
		}
		if (FullSocketBehavior == FullSocketDropOld)
		{
			SocketedGrabbable->GetOwner()->GetRootComponent()->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform); // vslot 153
		}
		else if (FullSocketBehavior == FullSocketDestroyOld)
		{
			SocketedGrabbable->GetOwner()->Destroy(); // 0x1434eda20(false, true)
		}
	}

	SocketedGrabbable = Grabbable;
	// rules dword 0x01010202 built inline (not the SnapToTargetNotIncludingScale global); vslot 151, socket NAME_None
	Grabbable->GetOwner()->GetRootComponent()->AttachToComponent(this, FAttachmentTransformRules(EAttachmentRule::SnapToTarget, EAttachmentRule::SnapToTarget, EAttachmentRule::KeepWorld, true));
	SocketedGrabbable->OnGrabbed.AddDynamic(this, &UGrabbableSocketComponent::OnSocketedGrabbableGrabbed);
	return true;
}

// native thunk 0x14537a4d0, impl 0x145570d50
void UGrabbableSocketComponent::HighlightZone()
{
	// InternalSetTimer 0x143fb9430(Handle, Delegate, 2.0f, false, 2.0f): the first delay is passed explicitly.
	GetOwner()->GetWorldTimerManager().SetTimer(HighlightTimer, this, &UGrabbableSocketComponent::UnhighlightZone, 2.0f, false, 2.0f);
	ZoneMaterial->SetVectorParameterValue(FName(TEXT("BaseColor")), SocketedGrabbable != nullptr ? FullHighlightColor : EmptyHighlightColor); // 0x143b17cd0
	SetVisibility(true);
}

// native thunk 0x14537a510, impl 0x145571360: (Location - ComponentToWorld.Translation) squared, compared with 900.0 (double)
bool UGrabbableSocketComponent::IsInRange(const FVector& Location)
{
	return FVector::DistSquared(GetComponentLocation(), Location) < 900.0;
}

// native thunk 0x14537a6e0 -> vslot 349 (0x145572160, tail-jumps to DropOnSocket 0x14556a3d0)
void UGrabbableSocketComponent::Multicast_DropOnSocket_Implementation(UGrabbableComponent* Grabbable)
{
	DropOnSocket(Grabbable);
}

// native thunk 0x14537af70, impl 0x1455781b0
void UGrabbableSocketComponent::OnSocketedGrabbableGrabbed(UGrabComponent* Grabbable)
{
	if (Grabbable != nullptr)
	{
		UGrabbableComponent* Held = Grabbable->currentGrabbable; // UGrabComponent +0xC0
		if (Held != nullptr && SocketedGrabbable == Held)
		{
			SocketedGrabbable->OnGrabbed.RemoveDynamic(this, &UGrabbableSocketComponent::OnSocketedGrabbableGrabbed);
			SocketedGrabbable = nullptr;
		}
	}
}

// native thunk 0x14537b000, impl 0x145579080
void UGrabbableSocketComponent::OnZoneBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor->ActorHasTag(FName("Prop"))) // 0x1434e5780, ANSI FName
	{
		if (!GetOwner()->GetWorldTimerManager().IsTimerActive(HighlightTimer)) // FindTimer 0x143fada60, Status != Paused
		{
			HighlightZone();
		}
	}
}

// native thunk 0x14537b260: empty in shipping
void UGrabbableSocketComponent::OnZoneEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
}

// native thunk 0x14537bd50, impl 0x145594de0
void UGrabbableSocketComponent::UnhighlightZone()
{
	FTimerManager& TimerManager = GetOwner()->GetWorldTimerManager();
	TimerManager.ClearTimer(HighlightTimer); // FindTimer 0x143fada60 + InternalClearTimer 0x143fb8fa0, then Invalidate
	SetVisibility(false);
}
