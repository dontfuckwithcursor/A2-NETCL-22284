#include "UA2PreventQuestCheatingComponent.h"
#include "A2Log.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"
#include "APlayerRenderer.h"
#include "UBasicBoostComponent.h"
#include "UGrabComponent.h"
#include "UGrabbableComponent.h"
#include "UHUDCanvas.h"
#include "Engine/World.h"
#include "TimerManager.h"

// 0x1455b5f40 (AVRPawn, name INFERRED; file-local here): the pawn is climbing on another player.
static bool IsClimbingOtherPawn(const AVRPawn* Pawn)
{
	return Pawn->Bool1752 && Pawn->CurrentClimber != nullptr && Pawn->CurrentClimber->currentGrabbable != nullptr // +0x1752, +0xF30 -> +0xC0
		&& Cast<AVRPawn>(Pawn->CurrentClimber->currentGrabbable->GetOwner()) != nullptr;
}

// 0x1455785c0
void UA2PreventQuestCheatingComponent::HandleThrusterFailure()
{
	AVRPawn* Pawn = Cast<AVRPawn>(GetOwner()); // +0x98
	if (Pawn == nullptr)
	{
		return;
	}
	UBasicBoostComponent* Boost = Pawn->BoostComponent; // +0x1948
	{
		FScopeLock Lock(&Boost->ThrusterDisablingComponentsLock); // +0x120
		Boost->ThrusterDisablingComponents.Empty(); // +0x148
	}
	const bool bEconomy = Boost->bBoostEconomyEnabled || Boost->bForceZoneBoostEconomy; // +0xC8, +0x298
	if ((double)(bEconomy ? Boost->Energy : Boost->ImpulseCharge) < 0.15) // 0x1474de698
	{
		(bEconomy ? Boost->Energy : Boost->ImpulseCharge) = 0.15f; // +0xA8 / +0xB0
	}
	if (IsValid(Pawn))
	{
		if (APlayerRenderer* Renderer = Pawn->GetRenderer()) // 0x1455b3510
		{
			if (Renderer->HUDCanvas != nullptr) // +0x4A8
			{
				Renderer->HUDCanvas->SetThrusterWarning(false, 0.5f); // 0x145492540
			}
		}
	}
	GetWorld()->GetTimerManager().ClearTimer(FailTimer); // 0x143fada60 / 0x143fb8fa0, +0xC8 zeroed
	OnCheated.Broadcast(); // +0xA8, 0x14322ca20
}

// native thunk 0x14532f390
// impl 0x1455787c0
void UA2PreventQuestCheatingComponent::OnThrustersStateChanged(const AVRPawn* Pawn, const bool bOn)
{
	if (GetWorld() == nullptr) // +0xA0, else 0x14370bda0
	{
		return;
	}
	if (IsValid(Pawn))
	{
		if (APlayerRenderer* Renderer = Pawn->GetRenderer())
		{
			if (Renderer->HUDCanvas != nullptr)
			{
				Renderer->HUDCanvas->SetThrusterWarning(bOn, 0.5f);
			}
		}
	}
	if (bOn)
	{
		GetWorld()->GetTimerManager().SetTimer(FailTimer, FTimerDelegate::CreateUObject(this, &UA2PreventQuestCheatingComponent::HandleThrusterFailure),
			0.5f, false, -1.0f); // 0x144029540, 0x143fb9430
	}
	else
	{
		GetWorld()->GetTimerManager().ClearTimer(FailTimer);
	}
}

// native thunk 0x145330140
// impl 0x14558f050
void UA2PreventQuestCheatingComponent::StartPreventCheating(USceneComponent* StartingComponent, const FA2PreventQuestCheatingParams& Parameters)
{
	AVRPawn* Pawn = Cast<AVRPawn>(GetOwner());
	if (!IsValid(Pawn))
	{
		return;
	}
	if (IsValid(ActiveComponent)) // +0xB8
	{
		A2_LOG_FL(LogA2, Warning, "UA2PreventQuestCheatingComponent::StartPreventCheating", 27, TEXT("Can't start prevent cheating, there is already an active component."));
		return;
	}
	if (Parameters.ThrusterResponse == EA2PreventQuestCheatingThrusterResponse::PreventThrustersAndFailAfterDuration) // +0x01
	{
		{
			FScopeLock Lock(&Pawn->BoostComponent->ThrusterDisablingComponentsLock);
			Pawn->BoostComponent->ThrusterDisablingComponents.Add(StartingComponent); // 0x140fe1c30
		}
		Pawn->vrController->OnThrustersStateChanged.AddUniqueDynamic(this, &UA2PreventQuestCheatingComponent::OnThrustersStateChanged); // +0x1708 -> +0xD28
	}
	if (Parameters.GrabResponse == EA2PreventQuestCheatingGrabResponse::PreventGrabbingOtherPlayers) // +0x00
	{
		Pawn->bCanGrabOtherPawns = false; // 0x1455c4c10 (+0xF38)
		if (IsClimbingOtherPawn(Pawn)) // 0x1455b5f40
		{
			Pawn->DisableGrabbingFor(0.25f); // 0x1455ae820
		}
	}
	ActiveComponent = StartingComponent;
	Params = Parameters; // +0xC0
}

// native thunk 0x145330220
// impl 0x14558f9a0
void UA2PreventQuestCheatingComponent::StopPreventCheating(const USceneComponent* StoppingComponent)
{
	AVRPawn* Pawn = Cast<AVRPawn>(GetOwner());
	if (!IsValid(Pawn))
	{
		return;
	}
	if (ActiveComponent != StoppingComponent)
	{
		A2_LOG_FL(LogA2, Warning, "UA2PreventQuestCheatingComponent::StopPreventCheating", 76, TEXT("Can't stop prevent cheating, the stopping component is not the active component."));
		return;
	}
	if (Params.ThrusterResponse == EA2PreventQuestCheatingThrusterResponse::PreventThrustersAndFailAfterDuration) // +0xC1
	{
		{
			FScopeLock Lock(&Pawn->BoostComponent->ThrusterDisablingComponentsLock);
			Pawn->BoostComponent->ThrusterDisablingComponents.Remove(const_cast<USceneComponent*>(StoppingComponent));
		}
		if (Pawn->BoostComponent->ThrusterDisablingComponents.Num() == 0)
		{
			Pawn->vrController->OnThrustersStateChanged.RemoveDynamic(this, &UA2PreventQuestCheatingComponent::OnThrustersStateChanged);
		}
	}
	if (Params.GrabResponse == EA2PreventQuestCheatingGrabResponse::PreventGrabbingOtherPlayers) // +0xC0
	{
		Pawn->bCanGrabOtherPawns = true;
	}
	ActiveComponent = nullptr;
}
