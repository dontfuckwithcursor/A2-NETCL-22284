#include "UHandScannerInteraction.h"

// native thunk 0x14537f140
void UHandScannerInteraction::HandScannerEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14537f2a0
void UHandScannerInteraction::HandScannerOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1453800e0
void UHandScannerInteraction::ResetLoadingBarStatus()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1453803a0
void UHandScannerInteraction::ShowHandScanner()
{

	// impl 0x145485500
	SetVisibility(true, true); // 0x1437e13f0
}

