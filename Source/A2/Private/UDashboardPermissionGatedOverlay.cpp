#include "UDashboardPermissionGatedOverlay.h"
#include "AVRPlayerController.h"
#include "Engine/World.h"

// native thunk 0x145363f60
void UDashboardPermissionGatedOverlay::CheckPermission()
{

	// impl 0x145566cc0
	UWorld* World = GetWorld(); // vtable +0x188
	if (World == nullptr)
	{
		return;
	}
	AVRPlayerController* Controller = Cast<AVRPlayerController>(World->GetFirstPlayerController()); // 0x144027dc0
	if (Controller == nullptr)
	{
		SetVisibility(ESlateVisibility::Visible); // vtable +0x2C8
		return;
	}
	if (Controller->HasStationDashboardPermission(RequiredPermission, false, false)) // 0x1455d4af0
	{
		SetVisibility(ESlateVisibility::Visible);
	}
	else
	{
		SetVisibility(ESlateVisibility::Hidden);
	}
}

