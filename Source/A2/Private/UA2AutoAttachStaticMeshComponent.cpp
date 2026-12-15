#include "UA2AutoAttachStaticMeshComponent.h"

// ctor 0x14530e230 (Super = UStaticMeshComponent 0x1437fa480)
UA2AutoAttachStaticMeshComponent::UA2AutoAttachStaticMeshComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	AutoAttachLocationRule = EAttachmentRule::SnapToTarget; // +0x604 = 0x0202
	AutoAttachRotationRule = EAttachmentRule::SnapToTarget;
	AutoAttachScaleRule = EAttachmentRule::KeepRelative;    // +0x606 = 0
}

