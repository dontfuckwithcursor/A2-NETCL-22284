#include "ADistrictSandboxVolume.h"
#include "Components/BoxComponent.h"

// ctor 0x144746fd0
ADistrictSandboxVolume::ADistrictSandboxVolume()
{
	BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent")); // +0x2A0
}

