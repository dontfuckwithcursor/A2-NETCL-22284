#include "AAxWidgetCoreActor.h"
#include "UAxWidgetCoreComponent.h"

// ctor 0x14555d470
AAxWidgetCoreActor::AAxWidgetCoreActor()
{
	PrimaryActorTick.bCanEverTick = false; // +0x3A &= 0xFD
	AxWidgetComponent = CreateDefaultSubobject<UAxWidgetCoreComponent>(TEXT("AxWidgetComponent")); // +0x2A8
	AxWidgetComponent->SetupAttachment(RootComponent); // 0x1437e2330 (RootComponent is still null here, as in shipping)
}

