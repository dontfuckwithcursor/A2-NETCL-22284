#include "AAxMover.h"
#include "UAxMoverSubsystem.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Materials/MaterialInstanceDynamic.h"

// shipping 0x145464d40
AAxMover::AAxMover()
{
	PrimaryActorTick.bCanEverTick = false; // +0x3A &= 0xF9
	PrimaryActorTick.bStartWithTickEnabled = false;
	CurrentMode = EMoveMode::WPOMove;
	COMPONENT_MOVE_DISTANCE = 400.f;
	WPO_MOVE_DISTANCE = 5000.f;
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("AxMoverRoot")); // +0x2A0
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MoverMesh")); // +0x2D0
	RootComponent = Root;
	MeshComponent->SetupAttachment(Root); // 0x1437e2330
}

// slot 114, shipping 0x14546c700
void AAxMover::BeginPlay()
{
	Super::BeginPlay(); // 0x1434e8890
	if (ParentMaterial != nullptr) // +0x2C0
	{
		WPOMaterial = UMaterialInstanceDynamic::Create(ParentMaterial, this); // 0x143b05e10
	}
	if (MeshComponent != nullptr)
	{
		for (int32 Index = 0; Index < MeshComponent->GetNumMaterials(); ++Index) // vtable +0x7C0
		{
			MeshComponent->SetMaterial(Index, WPOMaterial); // vtable +0x668
		}
		CurrentLocation = MeshComponent->GetRelativeLocation(); // +0x2E0 <- +0x130
		CurrentRotation = MeshComponent->GetComponentRotation(); // +0x2F8
		DefaultRotation = GetActorRotation();                    // +0x310
		MeshComponent->SetWorldRotation(DefaultRotation);        // 0x1437df330
		SetActorRotation(FRotator::ZeroRotator);                 // 0x14350da40
	}
	ServerWorldTime = (float)GetWorld()->TimeSeconds; // +0x32C
	if (UWorld* World = GetWorld())
	{
		if (UAxMoverSubsystem* Movers = World->GetSubsystem<UAxMoverSubsystem>()) // 0x145461520
		{
			Movers->Movers.Add(this);
		}
	}

	// CalculateMinimumDistance (inlined): the component-move range covers the mesh's scaled bounding box plus 200.
	if (MeshComponent == nullptr || MeshComponent->GetStaticMesh() == nullptr) // +0x570
	{
		COMPONENT_MOVE_DISTANCE = 400.f;
	}
	if (UStaticMesh* StaticMesh = MeshComponent->GetStaticMesh())
	{
		const FBox Box = StaticMesh->GetBoundingBox(); // 0x143f0c380
		const FVector Scale = MeshComponent->GetComponentScale(); // +0x220
		COMPONENT_MOVE_DISTANCE = (float)FMath::Max(FMath::Max((Box.Max.Y - Box.Min.Y) * Scale.Y, (Box.Max.X - Box.Min.X) * Scale.X),
			(Box.Max.Z - Box.Min.Z) * Scale.Z) + 200.f;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("AxMover::CalculateMinimumDistance : StaticMesh not found")); // record 0x1486664f8
	}
	MeshComponent->SetBoundsScale(100.f);
	WPO_MOVE_DISTANCE = WPO_MOVE_DISTANCE * WPO_MOVE_DISTANCE * 100.f;
	COMPONENT_MOVE_DISTANCE = COMPONENT_MOVE_DISTANCE * COMPONENT_MOVE_DISTANCE;
	MeshComponent->SetCustomPrimitiveDataVector3(0, CurrentLocation); // 0x143796660
	StartPosition = GetActorLocation(); // +0x2A8
}

// slot 115, shipping 0x145476de0
void AAxMover::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason); // 0x1434f09d0
	UWorld* World = GetWorld();
	if (World == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("AxMover: EndPlay World not found")); // record 0x1486663b8
		return;
	}
	UAxMoverSubsystem* Movers = World->GetSubsystem<UAxMoverSubsystem>();
	if (Movers == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("AxMover: EndPlay MoverSubsystem not found")); // record 0x148666478
		return;
	}
	Movers->Movers.Remove(this);
}

// native thunk 0x1453574d0
void AAxMover::DebugColorChangesByDistance()
{

	// impl 0x145476510: red while moving by WPO (mode 1), green-ish while moving the component (mode 2)
	if (CurrentMode == 1) // +0x2D8
	{
		WPOMaterial->SetVectorParameterValue(FName("Color"), FLinearColor(1.0f, 0.0f, 0.0f, 1.0f)); // 0x143b17cd0, 0x147408c90
	}
	if (CurrentMode == 2 && !bDisableComponentMove) // +0x330
	{
		WPOMaterial->SetVectorParameterValue(FName("Color"), FLinearColor(0.0f, 1.0f, 0.1f, 1.0f)); // 0x14866b160
	}
}

// native thunk 0x145357530, impl 0x145478670: the mesh moves to CurrentLocation (relative), keeping its relative rotation.
void AAxMover::FullMoveUpdate(float ServerTime)
{
	if (MeshComponent == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("AxMover: Mesh Component is not defined")); // record 0x148666610
		return;
	}
	MeshComponent->SetRelativeLocationAndRotation(CurrentLocation, MeshComponent->GetRelativeRotation().Quaternion()); // 0x1437de610
}

// native thunk 0x145358970
void AAxMover::PauseMovement()
{

	// impl 0x1435fa590
	bIsPaused = true;
}

// native thunk 0x1453589d0 (body inlined in the thunk)
void AAxMover::PlayMovement()
{
	bIsPaused = false; // +0x344
}

// native thunk 0x1453589f0
void AAxMover::ResetComponentTransform()
{

	// impl 0x1454831f0
	MeshComponent->SetRelativeLocationAndRotation(FVector::ZeroVector, DefaultRotation, false, nullptr, ETeleportType::None); // 0x1437df070
}

// native thunk 0x145358a30
void AAxMover::ResetWPO()
{

	// impl 0x145483940
	MeshComponent->SetCustomPrimitiveDataVector3(0, FVector::ZeroVector); // 0x143796660
}

// native thunk 0x145358b70
void AAxMover::TimeUpdate(float ServerTime, float DeltaTime)
{

	// impl 0x1454922d0: while paused the offset grows, so CurrentTime holds still
	if (bIsPaused)
	{
		OffsetDuration = DeltaTime + OffsetDuration;
	}
	CurrentTime = ServerTime - OffsetDuration;
}

// native thunk 0x142dfabd0 -> vtable slot 227; the base body 0x140faad80 is empty.
void AAxMover::Update(float ServerTime)
{
}

// native thunk 0x145358c40, impl 0x145493290 (ServerTime unused)
void AAxMover::UpdateByMode(float ServerTime)
{
	if (bIsPaused)
	{
		return;
	}
	if (CurrentMode == EMoveMode::WPOMove)
	{
		if (WPOMaterial != nullptr)
		{
			MeshComponent->SetCustomPrimitiveDataVector3(0, CurrentLocation); // 0x143796660
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("AxMover: WPO Material is not defined")); // record 0x148666598
		}
	}
	else if (CurrentMode == EMoveMode::ComponentMove)
	{
		FullMoveUpdate(ServerTime); // 0x145478670
	}
}

// native thunk 0x145358d90
void AAxMover::WPOMoveUpdate(float ServerTime)
{

	// impl 0x145493b50
	if (WPOMaterial != nullptr) // +0x2C8
	{
		MeshComponent->SetCustomPrimitiveDataVector3(0, CurrentLocation); // 0x143796660, +0x2E0
		return;
	}
	UE_LOG(LogTemp, Warning, TEXT("AxMover: WPO Material is not defined")); // record 0x148666598 (:162)
}

