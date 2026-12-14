#include "AAxWidgetView.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"

// native thunk 0x14535d4e0
void AAxWidgetView::CopyWidgetRT()
{
	// TODO: reconstruct from IDA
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

