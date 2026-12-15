#include "UAxWidgetCoreComponent.h"
#include "AAxWidgetView.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"

// 0x14555f3f0
UAxWidgetCoreComponent::UAxWidgetCoreComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer) // 0x143287540
{
	TickWhenOffscreen = true; // +0x5DE
	static ConstructorHelpers::FObjectFinder<UMaterialInstance> ViewMaterialFinder(TEXT("/Game/Developers/MarkPutong/Materials/MI_WidgetView.MI_WidgetView"));
	if (ViewMaterialFinder.Object != nullptr)
	{
		ViewMaterial = ViewMaterialFinder.Object; // +0x710
	}
}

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
// impl 0x14557d4d0: the parked widget itself comes back at SpawnTransform; once it is out, every further request gets a view actor.
void UAxWidgetCoreComponent::RequestWidgetAtTransform(const FTransform& SpawnTransform)
{
	if (bWidgetReturned) // +0x6A0
	{
		SetWorldTransform(SpawnTransform, false, nullptr, ETeleportType::None); // 0x1437e21e0
		SetTickMode(ETickMode::Automatic); // 0x1432bd700
		SetVisibility(true, true);         // 0x1437e13f0
		if (AActor* Owner = GetOwner())    // +0x98
		{
			Owner->SetActorHiddenInGame(false); // vtable +0x360
		}
		SetManuallyRedraw(false); // 0x1432bade0
		bWidgetReturned = false;
		return;
	}
	AAxWidgetView* View = RequestWidgetView(); // 0x14557d580
	View->SetActorTransform(SpawnTransform, false, nullptr, ETeleportType::None); // 0x14350db00
	View->SetActorHiddenInGame(false); // vtable +0x360 (tail call)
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
// impl 0x14557dfa0: parks the widget at HomeTransform; when it is already parked, every checked-out view (bIsCheckedIn == 0) is moved to the
// home location turned by yaw 180 and hidden (shipping hides it twice around disabling its collision).
void UAxWidgetCoreComponent::ReturnWidget()
{
	if (!bWidgetReturned) // +0x6A0
	{
		SetWorldTransform(HomeTransform, false, nullptr, ETeleportType::None); // +0x6B0, 0x1437e21e0
		SetTickMode(ETickMode::Disabled); // 0x1432bd700
		SetVisibility(false, true);       // 0x1437e13f0
		SetManuallyRedraw(true);          // 0x1432bade0
		if (AActor* Owner = GetOwner())
		{
			Owner->SetActorHiddenInGame(true); // vtable +0x360
		}
		bWidgetReturned = true;
		return;
	}
	for (const FWidgetView& Entry : WidgetViews) // +0x718
	{
		if (Entry.bIsCheckedIn)
		{
			continue;
		}
		AAxWidgetView* View = Entry.View;
		const FTransform ViewTransform(FRotator(0.0, 180.0, 0.0).Quaternion(), HomeTransform.GetTranslation(), FVector::OneVector); // 0x147f0cad0, 0x1410a9780
		View->SetActorTransform(ViewTransform, false, nullptr, ETeleportType::None); // 0x14350db00
		View->SetActorHiddenInGame(true);       // vtable +0x360
		View->SetActorEnableCollision(false);   // vtable +0x480
		View->SetActorHiddenInGame(true);       // vtable +0x360
	}
}

// native thunk 0x142dfaff0
// impl 0x140faad80 is the shared empty function
void UAxWidgetCoreComponent::ReturnWidgetView(AAxWidgetView* WidgetView)
{
}

