#include "UHandScannerInteraction.h"
#include "Components/StaticMeshComponent.h"
#include "AVRPawn.h"
#include "Components/SphereComponent.h"

// native thunk 0x14537f140
void UHandScannerInteraction::HandScannerEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{

	// impl 0x14547a2b0
	if (!IsVisible() || OtherActor == nullptr)
	{
		return;
	}
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (Pawn != nullptr && Pawn->IsLocallyControlled() && OtherComp != Pawn->rootCollision)
	{
		bScanning = false;
		SetComponentTickEnabled(false);
		ResetLoadingBarStatus(); // 0x1454832f0
	}
}

// native thunk 0x14537f2a0
void UHandScannerInteraction::HandScannerOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{

	// impl 0x14547a350: any overlapping component of the local pawn other than its root collision starts the scan
	if (!IsVisible() || OtherActor == nullptr) // vtable +0x510
	{
		return;
	}
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (Pawn != nullptr && Pawn->IsLocallyControlled() && OtherComp != Pawn->rootCollision && !bScanning) // 0x1455b35e0 = +0x1958
	{
		SavedPawn = Pawn; // +0x260
		bScanning = true; // +0x248
		LoadingBar->SetVisibility(true, true); // 0x1437e13f0
		SetComponentTickEnabled(true); // vtable +0x3D8
	}
}

// native thunk 0x1453800e0
void UHandScannerInteraction::ResetLoadingBarStatus()
{

	// impl 0x1454832f0
	LoadingProgress = 0.f; // +0x244
	if (LoadingBar != nullptr) // +0x268
	{
		LoadingBar->SetScalarParameterValueOnMaterials(FName("Percent"), 0.f); // 0x1437987e0
	}
	SetVisibility(false, true); // 0x1437e13f0
}

// native thunk 0x1453803a0
void UHandScannerInteraction::ShowHandScanner()
{

	// impl 0x145485500
	SetVisibility(true, true); // 0x1437e13f0
}

