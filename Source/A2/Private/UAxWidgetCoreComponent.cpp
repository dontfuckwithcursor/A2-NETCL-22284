#include "UAxWidgetCoreComponent.h"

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
AAxWidgetView* UAxWidgetCoreComponent::CreateAxWidgetView()
{
	// TODO: reconstruct from IDA
	return nullptr;
}

// native thunk 0x14535dd60
void UAxWidgetCoreComponent::RequestWidgetAtTransform(const FTransform& SpawnTransform)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14535de70
AAxWidgetView* UAxWidgetCoreComponent::RequestWidgetView()
{
	// TODO: reconstruct from IDA
	return nullptr;
}

// native thunk 0x14535df90
void UAxWidgetCoreComponent::ReturnWidget()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x142dfaff0
void UAxWidgetCoreComponent::ReturnWidgetView(AAxWidgetView* WidgetView)
{
	// TODO: reconstruct from IDA
}

