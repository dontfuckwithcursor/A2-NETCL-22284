// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x14537dbd0): owned function CHANGED since CL 22284 (0x14532a830); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x14532d3a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145441720); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done: SetSpeedText (0x145441720[22284]) and NativeConstruct (slot 108, 0x145539a10, which only tail-jumps to UUserWidget::NativeConstruct).
// NOTE: The real vtable is 0x1484fbc88[22284] (decomp/virtuals is wrong: the ctor was inlined).
#include "UHUDCanvas.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"

// slot 108, 0x145539a10
void UHUDCanvas::NativeConstruct()
{
	Super::NativeConstruct();
}
// ctor 0x14537dbd0 (shipping; UUserWidget(const FObjectInitializer&) first)
UHUDCanvas::UHUDCanvas(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): speedometerText = FText::FromString(TEXT("0.00 m/s")); // +0x2E0 (FString temp -> FText 0x141060380)
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): BlueBoostColor = FLinearColor(0.0f, 0.487426996f, 1.0f, 1.0f); // +0x2F0
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): RedBoostColor = FLinearColor(1.0f, 0.0f, 0.1f, 1.0f);           // +0x300
}
// native thunk 0x14537fc00
void UHUDCanvas::OnPlayerOutOfBounds(AVRPawn* PlayerPawn)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14537fc90
void UHUDCanvas::OnPlayerReturnedToBounds(AVRPawn* PlayerPawn)
{
	// TODO: reconstruct from IDA
}



#if 0 // CL 31419: the CL 22284 reconstruction below has no 31419 counterpart under the same name
       // (UFUNCTION/type renamed or removed). Kept as reference for the 31419 equivalent; not compiled.
// native thunk 0x14532d3a0[22284]
// impl 0x145441720[22284]
void UHUDCanvas::SetSpeedText(const FText& speed)
{
	speedTextBlock->SetText(speed);
}
#endif // CL 22284 reference


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout

// ctor 0x14537dbd0 (shipping; UUserWidget(const FObjectInitializer&) first)
UHUDCanvas::UHUDCanvas(const FObjectInitializer& ObjectInitializer)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}
// ctor 0x14537dbd0 (shipping; UUserWidget(const FObjectInitializer&) first)
UHUDCanvas::UHUDCanvas(const FObjectInitializer& ObjectInitializer)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}
// ctor 0x14537dbd0 (shipping; UUserWidget(const FObjectInitializer&) first)
UHUDCanvas::UHUDCanvas(const FObjectInitializer& ObjectInitializer)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}
// ctor 0x14537dbd0 (shipping; UUserWidget(const FObjectInitializer&) first)
UHUDCanvas::UHUDCanvas(const FObjectInitializer& ObjectInitializer)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}
#endif // CL 22284 reference (stubbed)

// 0x145484740
void UHUDCanvas::SetMicMutedIconVisible(bool bMuted)
{
	MuteMicImage->SetVisibility(bMuted ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed); // vtable +0x2C8, no null check
}
