// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145307450): cited-game function CHANGED since CL 22284 (0x1452d7250); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453eef30): owned function CHANGED since CL 22284 (0x145368550); re-reconstruct from the 31419 binary
// NOTE: Done: ctor (0x1453e2000), CalcSceneView (slot 94, 0x1453eef30: off-axis projection), GetGameLoginOptions (slot 107),
// NOTE:   SetOffAxisProjection (ILevelEditorLocalPlayer I-vtable +0x10, 0x1453e7c80; now an override, by-value args),
// NOTE:   Unknown_ImGuiSlot3 (IImGuiDebuggable I-vtable +0x18, 0x145321d50; mc helper #11 12:5x).
// NOTE: Left: slot 90 (0x1453ef1c0) only tail-calls the parent (0x143abd300) and returns its FVector; it's a slot the
// NOTE:   Meta/A2 engine fork adds to ULocalPlayer (vtable has 112 slots vs 111 in stock 5.4), so it can't be declared here.
// NOTE:   No other ImGui code was found for this class (secondary vtables 0x14854eb40 / 0x14854eb78 checked).
// NOTE: Findings: 0x143e1c7f0 = FSceneView::UpdateProjectionMatrix; 0x1410dce30 = VectorMatrixMultiply (FMatrix operator*);
// NOTE:   FSceneView +0x1460 = ViewMatrices.ProjectionMatrix.
#include "UA2LocalPlayer.h"
#include "SceneView.h"

// shipping 0x1453e2000 (default ctor: FObjectInitializer::Get())
UA2LocalPlayer::UA2LocalPlayer()
{
	bUseOffAxisProjection = false;
	bFlag2D9 = false;
}

// shipping 0x1453e7c80 (ILevelEditorLocalPlayer I-vtable +0x10; by value: caller 0x145307450 copies each FVector2D)
void UA2LocalPlayer::SetOffAxisProjection(FVector2D InViewportSize, FVector2D InMin, FVector2D InMax)
{
	bUseOffAxisProjection = true;
	OffAxisViewportSize = InViewportSize;
	OffAxisMin = InMin;
	OffAxisMax = InMax;
}

// shipping 0x145321d50 (IImGuiDebuggable I-vtable +0x18; ANSI literal -> FString::FString_Ansi)
FString UA2LocalPlayer::Unknown_ImGuiSlot3()
{
	return FString("Player/LocalPlayer");
}

// slot 94, shipping 0x1453eef30
FSceneView* UA2LocalPlayer::CalcSceneView(FSceneViewFamily* ViewFamily, FVector& OutViewLocation, FRotator& OutViewRotation,
	FViewport* Viewport, FViewElementDrawer* ViewDrawer, int32 StereoViewIndex)
{
	FSceneView* View = Super::CalcSceneView(ViewFamily, OutViewLocation, OutViewRotation, Viewport, ViewDrawer, StereoViewIndex);
	if (View && bUseOffAxisProjection)
	{
		// Crop the projection to the [Min, Max] rect of the full viewport: scale, then shift the rect's centre to NDC 0.
		const double InvWidth = 1.0 / OffAxisViewportSize.X;
		const double InvHeight = 1.0 / OffAxisViewportSize.Y;
		const double ScaleX = 1.0 / (1.0 / ((OffAxisMax.X - OffAxisMin.X) * InvWidth));
		const double ScaleY = 1.0 / (1.0 / ((OffAxisMax.Y - OffAxisMin.Y) * InvHeight));
		const double OffsetX = (OffAxisMax.X + OffAxisMin.X) * InvWidth - 1.0;
		const double CenterY = (OffAxisMax.Y + OffAxisMin.Y) * 0.5 * InvHeight;
		const double OffsetY = 1.0 - (CenterY + CenterY);

		const FMatrix ScaleMatrix(
			FPlane(ScaleX, 0.0, 0.0, 0.0),
			FPlane(0.0, ScaleY, 0.0, 0.0),
			FPlane(0.0, 0.0, 1.0, 0.0),
			FPlane(0.0, 0.0, 0.0, 1.0));
		const FMatrix OffsetMatrix(
			FPlane(1.0, 0.0, 0.0, 0.0),
			FPlane(0.0, 1.0, 0.0, 0.0),
			FPlane(0.0, 0.0, 1.0, 0.0),
			FPlane(OffsetX, OffsetY, 0.0, 1.0));

		const FMatrix ProjectionMatrix = View->ViewMatrices.GetProjectionMatrix();
		View->UpdateProjectionMatrix(ScaleMatrix * ProjectionMatrix * OffsetMatrix);
	}
	return View;
}

// slot 107 (folded body 0x140ff2980 zero-fills the returned FString)
FString UA2LocalPlayer::GetGameLoginOptions() const
{
	return FString();
}
