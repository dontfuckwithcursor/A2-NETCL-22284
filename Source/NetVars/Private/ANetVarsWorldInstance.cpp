// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1446caf00): cited-game function CHANGED since CL 22284 (0x144650480); re-reconstruct from the 31419 binary
// NOTE: Done (mc helper #25). Every own function is real; nothing is left open.
// NOTE:   Default ctor 0x1446bb210 (the ictor passes only the object to AActor::AActor() 0x1434e0cc0): bReplicates (+0x63 bit 3),
// NOTE:   PrimaryActorTick.bCanEverTick (+0x3A bit 1), bAlwaysRelevant (+0x60 bit 3); UniqueIdentifier = NAME_None (+0x298 qword 0). priority
// NOTE:   (+0x2A0) is NOT written by shipping's ctor (the generated `= 0` initializer is a UPROPERTY line, left as is per rule 2; same zeroed result).
// NOTE:   GetLifetimeReplicatedProps (slot 62, 0x1446e2320): Super, then ONLY DOREPLIFETIME(priority) (GetReplicatedProperty 0x142f09810 +
// NOTE:   RegisterReplicatedLifetimeProperty 0x144000660 with default params). UniqueIdentifier is Replicated in reflection but shipping never
// NOTE:   registers it (no DISABLE_REPLICATED_PROPERTY call either); kept that way.
// NOTE:   BeginPlay (slot 114, 0x1446d1a50): Super::BeginPlay (0x1434e8890), then a tail call to AActor::GetWorld 0x1434fbf50 whose result is
// NOTE:   discarded (the remnant of an expression whose other parts were optimized out; reconstructed as a bare GetWorld() call).
// NOTE:   Slot 84 ValidateGeneratedRepEnums 0x1446f8a00 is UHT-generated (FName statics "UniqueIdentifier"/"priority"); slot 0 dtor 0x1446caf00
// NOTE:   is compiler-generated. Bytes +0x2A4..+0x2B0 are untouched by every own function (Unknown2A4 pad).
#include "ANetVarsWorldInstance.h"
#include "Net/UnrealNetwork.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(ANetVarsWorldInstance, UniqueIdentifier) == 0x2A0, "ANetVarsWorldInstance::UniqueIdentifier +0x2A0");
static_assert(STRUCT_OFFSET(ANetVarsWorldInstance, priority) == 0x2A8, "ANetVarsWorldInstance::priority +0x2A8");
static_assert(sizeof(ANetVarsWorldInstance) == 0x2B8, "ANetVarsWorldInstance shipping size 0x2B8");
#endif

// 0x1446bb210 (ictor; the ctor is inlined into it)
ANetVarsWorldInstance::ANetVarsWorldInstance()
{
	bReplicates = true;                   // or byte [+0x63], 8
	PrimaryActorTick.bCanEverTick = true; // or byte [+0x3A], 2
	bAlwaysRelevant = true;               // or byte [+0x60], 8
}

// slot 62, 0x1446e2320
void ANetVarsWorldInstance::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps); // 0x1434fa1c0
	DOREPLIFETIME(ANetVarsWorldInstance, priority);
}

// slot 114, 0x1446d1a50
void ANetVarsWorldInstance::BeginPlay()
{
	Super::BeginPlay(); // 0x1434e8890
	GetWorld();         // tail jmp 0x1434fbf50, result unused in shipping
}
