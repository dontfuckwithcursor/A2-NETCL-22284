#include "AAxWidgetView.h"
#include "UAxWidgetCoreComponent.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

// ctor 0x14555d500
AAxWidgetView::AAxWidgetView()
{
	PrimaryActorTick.bCanEverTick = true;          // +0x3A |= 6
	PrimaryActorTick.bStartWithTickEnabled = true;
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("AxWidgetView Root")); // +0x2A8
	RootComponent = Root;                          // +0x1B0
	PlaneMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("AxWidgetView Mesh")); // +0x2B0
	PlaneMesh->SetupAttachment(Root);              // 0x1437e2330
	ConstructorHelpers::FObjectFinder<UStaticMesh> PlaneFinder(TEXT("/Game/Developers/MarkPutong/Meshes/SM_WidgetPlane.SM_WidgetPlane"));
	if (PlaneFinder.Object != nullptr)
	{
		PlaneMesh->SetStaticMesh(PlaneFinder.Object); // vtable +0xA68
	}
	PlaneMesh->SetWorldScale3D(FVector::OneVector); // 0x1437e20a0, 0x1495cc2f8 = (1,1,1)
}

// 0x1455906e0: Super::Tick (0x143511db0), then the CopyWidgetRT body inlined; CopyWidgetRT turns ticking off once the copy is made.
void AAxWidgetView::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	CopyWidgetRT();
}

// native thunk 0x14535d4e0
void AAxWidgetView::CopyWidgetRT()
{

	// impl 0x145568470: the plane takes the widget's draw size (cm -> m) and samples its render target
	if (MainWidget == nullptr) // +0x2A0
	{
		UE_LOG(LogTemp, Warning, TEXT("AAxWidgetView: Widget not set")); // record 0x148680568 (:64)
		return;
	}
	UTextureRenderTarget2D* RenderTarget = MainWidget->AxGetRenderTarget();
	if (RenderTarget == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("AxWidgetCopy: RenderTarget null")); // record 0x148680608 (:72)
		return;
	}
	const FVector2D DrawSize = MainWidget->GetDrawSize(); // 0x14329ee10
	const FVector Scale = GetActorScale3D(); // 0x1434f65c0
	PlaneMesh->SetWorldScale3D(FVector(Scale.X, DrawSize.X * Scale.Y * 0.01f, DrawSize.Y * Scale.Z * 0.01f)); // +0x2B0, 0x1437e20a0
	DynMat->SetTextureParameterValue(FName(TEXT("Texture")), RenderTarget); // +0x2C0, 0x143b17a40
	SetActorTickEnabled(false); // vtable +0x480
}

// native thunk 0x14535d5c0
void AAxWidgetView::Disable()
{

	// impl 0x145569c50
	SetActorHiddenInGame(true); // vtable +0x360
}

// native thunk 0x14535d600
void AAxWidgetView::Enable()
{

	// impl 0x145157c60
	SetActorHiddenInGame(false); // vtable +0x360
}

// native thunk 0x14535e130
void AAxWidgetView::SetParentMaterial(UMaterialInstance* Material)
{

	// impl 0x1455841e0
	if (Material != nullptr)
	{
		DynMat = UMaterialInstanceDynamic::Create(Material, this, NAME_None); // 0x143b05e10
	}
	PlaneMesh->SetMaterial(0, DynMat); // vtable +0x668
}

