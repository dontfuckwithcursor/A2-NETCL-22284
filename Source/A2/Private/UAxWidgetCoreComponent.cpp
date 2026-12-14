#include "UAxWidgetCoreComponent.h"
#include "AAxWidgetView.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/World.h"

// slot 118, shipping 0x145564af0: draws the widget once so the render target is valid before the first tick.
void UAxWidgetCoreComponent::BeginPlay()
{
	Super::BeginPlay(); // UWidgetComponent::BeginPlay 0x14328fe20
	DrawWidgetToRenderTarget(1.0f); // vtable +0xAC8 (slot 345)
}

// native thunk 0x14535d280
UTextureRenderTarget2D* UAxWidgetCoreComponent::AxGetRenderTarget()
{

	// impl 0x1432a1060
	return RenderTarget;
}

// native thunk 0x14535d500
// impl 0x1455685d0
AAxWidgetView* UAxWidgetCoreComponent::CreateAxWidgetView()
{
	UWorld* World = GetWorld(); // +0xA0, else 0x14370bda0
	if (World == nullptr)
	{
		return nullptr;
	}
	FActorSpawnParameters Params; // 0x144016810
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn; // +0x30 = 1
	AAxWidgetView* View = World->SpawnActor<AAxWidgetView>(AAxWidgetView::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, Params); // 0x143aabd40
	if (View != nullptr)
	{
		View->MainWidget = this;
		if (ViewMaterial != nullptr)
		{
			View->DynMat = UMaterialInstanceDynamic::Create(ViewMaterial, View, NAME_None); // 0x143b05e10
			View->PlaneMesh->SetMaterial(0, View->DynMat); // vtable +0x668
		}
	}
	return View;
}

// native thunk 0x14535dd60
// TODO(ida31419 stub): impl 0x14557d4d0 uses non-reflected native members (+0x6A0 returned flag, +0x6B0 home transform) that this
// header does not declare yet: if returned, SetWorldTransform(SpawnTransform), SetTickMode(Automatic), SetVisibility(true, true),
// owner SetActorHiddenInGame(false), SetManuallyRedraw(false), clear the flag.
void UAxWidgetCoreComponent::RequestWidgetAtTransform(const FTransform& SpawnTransform)
{
}

// native thunk 0x14535de70
// impl 0x14557d580. Shipping reuses the first entry whose bIsCheckedIn is set and leaves the flag as it is.
AAxWidgetView* UAxWidgetCoreComponent::RequestWidgetView()
{
	AAxWidgetView* View = nullptr;
	for (const FWidgetView& Entry : WidgetViews)
	{
		if (Entry.bIsCheckedIn)
		{
			View = Entry.View;
			View->SetActorHiddenInGame(false); // vtable +0x360
			return View;
		}
	}
	View = CreateAxWidgetView(); // inlined
	FWidgetView NewEntry;
	NewEntry.View = View;
	NewEntry.bIsCheckedIn = false;
	WidgetViews.Add(NewEntry);
	View->SetActorHiddenInGame(false); // vtable +0x360 (shipping does not null-check)
	return View;
}

// native thunk 0x14535df90
// TODO(ida31419 stub): impl 0x14557dfa0 uses the same native members as RequestWidgetAtTransform: if not returned, move back to the
// +0x6B0 home transform, SetTickMode(Disabled), SetVisibility(false, true), SetManuallyRedraw(true), owner SetActorHiddenInGame(true), set
// the flag; otherwise re-place every checked-out view (bIsCheckedIn == 0) at the home location rotated by (0, 180, 0).
void UAxWidgetCoreComponent::ReturnWidget()
{
}

// native thunk 0x142dfaff0
// impl 0x140faad80 is the shared empty function
void UAxWidgetCoreComponent::ReturnWidgetView(AAxWidgetView* WidgetView)
{
}

