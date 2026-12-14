#include "AAxWidgetView.h"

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
	// TODO: reconstruct from IDA
}

