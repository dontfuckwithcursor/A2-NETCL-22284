#include "AAxOrbitMover.h"
#include "Components/StaticMeshComponent.h"

// shipping 0x14535b430
AAxOrbitMover::AAxOrbitMover()
{
	OrbitSpeed = 30.f;
	OrbitRadius = 2000.f;
	StartTime = 0.f;
	SpinSpeed = FRotator(10.0, 15.0, 5.0);
}

// slot 114, shipping 0x14546cbb0: OrbitSpeed becomes an angular speed (radians per second for the given radius).
void AAxOrbitMover::BeginPlay()
{
	Super::BeginPlay(); // 0x14546c700
	StartPosition = FVector::ZeroVector; // +0x2A8
	MeshComponent->SetBoundsScale(10.f);
	OrbitSpeed = OrbitSpeed / OrbitRadius;
}

// slot 227, shipping 0x145493090
void AAxOrbitMover::Update(float ServerTime)
{
	if (StartTime == 0.f)
	{
		StartTime = ServerTime;
	}
	float Sin, Cos;
	FMath::SinCos(&Sin, &Cos, OrbitSpeed * CurrentTime); // 0x14725d910
	const FVector Offset(StartPosition.X + (double)(Cos * OrbitRadius), StartPosition.Y + (double)(Sin * OrbitRadius), StartPosition.Z);
	CurrentLocation = DefaultRotation.RotateVector(Offset); // 0x1410ad310
}

