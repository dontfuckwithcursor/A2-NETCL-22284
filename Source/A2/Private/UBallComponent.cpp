// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x14535c310): cited-game function CHANGED since CL 22284 (0x14530da70); re-reconstruct from the 31419 binary
// NOTE: (mc helper #31) done: ctor 0x1453e2590, OnRegister 0x145407e10, BeginPlay 0x1453ec6f0; layout asserted. Nothing left.
// NOTE: Slots verified against the USceneComponent vtable: only 0 (implicit dtor 0x14535c310), 102 (OnRegister) and 118 (BeginPlay)
// NOTE:   differ (190 slots each). No UFUNCTIONs. Original source: A2\Source\A2\Private\GameModeComponents\BallComponent.cpp.
// NOTE: Native readers: UPasserSpawnerComponent (FindComponentByClass<UBallComponent>).
#include "UBallComponent.h"
#include "Components/SphereComponent.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(USceneComponent) == 0x240, "USceneComponent shipping size 0x240");
static_assert(STRUCT_OFFSET(UBallComponent, inGoal) == 0x240, "shipping +0x240");
static_assert(STRUCT_OFFSET(UBallComponent, collider) == 0x248, "shipping +0x248");
static_assert(sizeof(UBallComponent) == 0x250, "UBallComponent shipping size 0x250");
#endif

// 0x1453e2590: default ctor (FObjectInitializer::Get() 0x14138ea00 -> USceneComponent 0x1437b0950).
// +0x42 |= 2 = PrimaryComponentTick.bCanEverTick. collider = CreateDefaultSubobject (0x1412e33d0, USphereComponent::StaticClass
// 0x143814290 twice, bRequired 1, bTransient 0) named from the ANSI literal "Collider" (0x1484e2578[22284]); then the virtual
// SetCollisionProfileName (vtable +0x738, slot 231) with FName(TEXT("Trigger")) (wide 0x147f35600[22284], 0x141149e70) and bUpdateOverlaps true.
// inGoal (+0x230) = false is stored last, after the subobject calls.
UBallComponent::UBallComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	collider = CreateDefaultSubobject<USphereComponent>("Collider");
	collider->SetCollisionProfileName(TEXT("Trigger"));
	inGoal = false;
}

// slot 102, 0x145407e10: if (collider) collider->SetupAttachment(this, NAME_None) (0x1437e2330), then tail jump to
// USceneComponent::OnRegister (0x1437d5690).
void UBallComponent::OnRegister()
{
	if (collider)
	{
		collider->SetupAttachment(this);
	}
	Super::OnRegister();
}

// slot 118, 0x1453ec6f0: Super (0x1436f9ba0), then UE_LOG LogTemp Error "test" (record 0x1486574d0, BallComponent.cpp:30).
void UBallComponent::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Error, TEXT("test"));
}
