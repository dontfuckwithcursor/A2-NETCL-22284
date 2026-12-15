// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453099a0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453dfc60): owned function CHANGED since CL 22284 (0x1453890a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14538f4e0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453ea230): owned function CHANGED since CL 22284 (0x145393780); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453f7790): owned function CHANGED since CL 22284 (0x14539e750); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14539f2e0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14541bbf0): owned function CHANGED since CL 22284 (0x1453c5090); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145421910): cited-game function CHANGED since CL 22284 (0x1453cbd40); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145504380); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: done: HandScannerOverlapped / HandScannerEndOverlapped (both thunks call the folded body 0x1453fbef0),
// NOTE: UpdateVerifiedTicketHolders (0x145421910). PlayLockSound is a BlueprintImplementableEvent.
// NOTE: sub_143d79590 is read as APlayerState::GetPlayerName (pawn +0x2B8 = PlayerState). UWidgetComponent slot 342 (+0xAB0) is read as
// NOTE: RequestRenderUpdate (uncertain).
// NOTE: UpdateTicketHoldersList gets the PawnList member itself (raw-pointer view via ToRawPtrTArrayUnsafe + const_cast), as in shipping.
// NOTE: left: ctor/BeginPlay/Tick (no virtuals decomp for this class yet).
#include "AArenaModerationPanel.h"
#include "UA2TouchInteractableVolumeComponent.h"
#include "UPrefabComponent.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "UA2PlayerTeamComponent.h"
#include "AVRPawn.h"
#include "UTicketHolder.h"
#include "UModerationPanelWidget.h"
#include "Components/WidgetComponent.h"
#include "GameFramework/PlayerState.h"
#include "ULoadedGameMode.h"
#include "UModuleState.h"
#include "Engine/World.h"

void AArenaModerationPanel::OnHandScannerOverlap(AActor* OtherActor)
{
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (Pawn && Pawn->IsLocallyControlled())
	{
		SavedPawn = Pawn;
		SetActorTickEnabled(true);
	}
}

// native thunk 0x145357700, impl 0x1453fbef0
void AArenaModerationPanel::HandScannerEndOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	OnHandScannerOverlap(OtherActor);
}

// native thunk 0x145357860, impl 0x1453fbef0
void AArenaModerationPanel::HandScannerOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	OnHandScannerOverlap(OtherActor);
}

// native thunk 0x145358ce0, impl 0x145421910
void AArenaModerationPanel::UpdateVerifiedTicketHolders(const TArray<TScriptInterface<ITicketHolder>>& VerifiedTicketHolders)
{
	if (VerifiedTicketHolders == LastVerifiedTicketHolders)
	{
		return;
	}
	LastVerifiedTicketHolders = VerifiedTicketHolders;

	PawnList.Empty();
	PlayerNameList.Empty();
	for (const TScriptInterface<ITicketHolder>& Holder : VerifiedTicketHolders)
	{
		// CL 31419: the holder is the pawn's UA2PlayerTeamComponent (Cast via _getUObject), its Pawn +0x130, PlayerState +0x2C0.
		const UA2PlayerTeamComponent* TeamComponent = Holder.GetObject() != nullptr && Holder.GetInterface() != nullptr
			? Cast<UA2PlayerTeamComponent>(Holder.GetInterface()->_getUObject()) : nullptr;
		AVRPawn* Pawn = TeamComponent != nullptr ? TeamComponent->Pawn.Get() : nullptr;
		if (IsValid(Pawn) && Pawn->GetPlayerState())
		{
			PawnList.Add(Pawn);
			PlayerNameList.Add(Pawn->GetPlayerState()->GetPlayerName());
		}
	}

	if (ModerationPanelWidget && PawnList.Num() > 0)
	{
		// Shipping passes the member itself. ToRawPtrTArrayUnsafe yields a const view here, so cast the const away (same storage, no copy).
		ModerationPanelWidget->UpdateTicketHoldersList(const_cast<TArray<AVRPawn*>&>(ToRawPtrTArrayUnsafe(PawnList)), PlayerNameList);
		if (WidgetComponent)
		{
			WidgetComponent->RequestRenderUpdate();
		}
	}
}

// 0x1453dfc60 (+0x2A8 = 0.1f, +0x2AC = 1.0f, +0x2B0 = 1: the in-class defaults of Unknown2A8 / LoadingPercent / bPanelUnlocked)
AArenaModerationPanel::AArenaModerationPanel()
{
	ObjectPrefabComp = CreateDefaultSubobject<UPrefabComponent>(TEXT("objectPrefabComponent")); // +0x2F0
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root"))); // CL 31419 0x1453dfc60: new native root, 0x143510cc0
	HandPrintIconMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HandPrintIconMesh")); // +0x308
	HandPrintIconMesh->SetupAttachment(RootComponent);
	ScoreboardMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ScoreboardMesh")); // +0x310
	ScoreboardMesh->SetupAttachment(RootComponent);
	HandScannerCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("HandScannerCollider")); // +0x318
	HandScannerCollider->SetupAttachment(RootComponent);
	ProximityCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("ProximityCollider")); // +0x320
	ProximityCollider->SetupAttachment(RootComponent);
	LoadingBar = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LoadingBar")); // +0x2F8
	LoadingBar->SetupAttachment(RootComponent);
	WidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("WidgetComponent")); // +0x328
	WidgetComponent->SetupAttachment(RootComponent);
	TouchInteractableVolume = CreateDefaultSubobject<UA2TouchInteractableVolumeComponent>(TEXT("TouchInteractableVolume")); // +0x358 (CL 31419)
	TouchInteractableVolume->SetupAttachment(RootComponent); // 0x1437e2330
	PrimaryActorTick.bCanEverTick = true; // +0x3A = (+0x3A & 0xF9) | 2
	PrimaryActorTick.bStartWithTickEnabled = false;
}

// slot 114, 0x1453ea230: Super (GetWorld() evaluated and discarded); the moderation widget is cached from the widget component (+0x330),
// the module slot taken from the prefab's gamemode when one is loaded, the scanner overlap events bound (begin on the hand scanner,
// end on the proximity collider), and the prefab's game-data bind / unbind notifications hooked (lambdas 0x148556d48[22284] / 0x148556db0[22284]).
void AArenaModerationPanel::BeginPlay()
{
	Super::BeginPlay();
	GetWorld();
	if (WidgetComponent != nullptr) // +0x328
	{
		ModerationPanelWidget = Cast<UModerationPanelWidget>(WidgetComponent->GetWidget());
	}
	if (ObjectPrefabComp != nullptr && ObjectPrefabComp->Gamemode != nullptr) // +0x2F0, +0x440
	{
		ModuleSlot = ObjectPrefabComp->Gamemode->AttachedSlot; // +0x320
	}
	HandScannerCollider->OnComponentBeginOverlap.AddDynamic(this, &AArenaModerationPanel::HandScannerOverlapped);  // +0x318
	ProximityCollider->OnComponentEndOverlap.AddDynamic(this, &AArenaModerationPanel::HandScannerEndOverlapped);   // +0x320
	BindGameDataHandle = ObjectPrefabComp->OnBindGameData.AddLambda([this]() { BindModuleState(); }); // +0x2A8
	UnbindNetVarsHandle = ObjectPrefabComp->OnUnbindNetVars.AddLambda([this]() // +0x2C0, body 0x14539f2e0[22284]
	{
		if (VerifiedTicketHoldersHandle.IsValid())
		{
			UModuleState* ModuleState = ObjectPrefabComp->Gamemode->ModuleState.Get();
			// Shipping removes the handle from the delegate at +0x6A0 (OnTeamSizesUpdated), not from +0x730 where BindModuleState added
			// it; kept as is.
			ModuleState->OnTeamSizesUpdated.Remove(VerifiedTicketHoldersHandle);
		}
	});
}

// 0x14538f4e0[22284]
void AArenaModerationPanel::BindModuleState()
{
	ModuleSlot = ObjectPrefabComp->Gamemode->AttachedSlot;
	UModuleState* ModuleState = ObjectPrefabComp->Gamemode->ModuleState.Get(); // weak +0x28C
	VerifiedTicketHoldersHandle = ModuleState->OnVerifiedTicketHoldersChanged.AddLambda( // +0x730, lambda 0x148556ce0[22284]
		[this](const TArray<TScriptInterface<ITicketHolder>>& Holders) { UpdateVerifiedTicketHolders(Holders); });
}

// slot 115, 0x1453f7790: Super, then the two prefab notification bindings are removed.
void AArenaModerationPanel::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	if (ObjectPrefabComp != nullptr)
	{
		if (BindGameDataHandle.IsValid())
		{
			ObjectPrefabComp->OnBindGameData.Remove(BindGameDataHandle);
		}
		if (UnbindNetVarsHandle.IsValid())
		{
			ObjectPrefabComp->OnUnbindNetVars.Remove(UnbindNetVarsHandle);
		}
	}
}

// slot 158, 0x14541bbf0: the hand-scan unlock. While the saved pawn is in the proximity volume and looking at the loading bar
// (IsPointNearCenterOfCamera, dot 0.65), a hand on the scanner drains LoadingPercent by 0.0085 per tick; at 0 the panel opens (bar and
// hand print hidden, scoreboard / widget shown, pawn widget interaction on, lock sound, tick off). Otherwise the bar hides and refills by
// 0.02; once full with no hand on the scanner the panel closes again.
void AArenaModerationPanel::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (SavedPawn == nullptr) // +0x2E8
	{
		return;
	}
	const bool bLooking = SavedPawn->IsPointNearCenterOfCamera(LoadingBar->GetComponentLocation(), 0.65f); // +0x2F8, float 0x1494a45bc[22284]
	const bool bOnScanner = HandScannerCollider->IsOverlappingActor(SavedPawn);
	const bool bInProximity = ProximityCollider->IsOverlappingActor(SavedPawn);
	if (bInProximity && bLooking)
	{
		if (!bOnScanner)
		{
			if (!LoadingBar->bHiddenInGame)
			{
				LoadingBar->SetHiddenInGame(true, true);
			}
			return;
		}
		if (LoadingBar->bHiddenInGame)
		{
			LoadingBar->SetHiddenInGame(false, true);
		}
		const float OldPercent = LoadingPercent;
		LoadingPercent = OldPercent <= 0.0085 ? 0.0f : (float)(OldPercent - 0.0085);
		if (OldPercent != LoadingPercent)
		{
			LoadingBar->SetScalarParameterValueOnMaterials(FName("Percent"), LoadingPercent);
		}
		if (LoadingPercent == 0.0f)
		{
			LoadingBar->SetHiddenInGame(true, true);
			HandPrintIconMesh->SetHiddenInGame(true, true);  // +0x308
			ScoreboardMesh->SetHiddenInGame(false, true);    // +0x310
			WidgetComponent->SetVisibility(true, true);      // 0x1437e13f0
			ModerationPanelWidget->SetVisibility(ESlateVisibility::Visible); // vtable +0x2C8
			SavedPawn->SetWidgetInteractionEnabled(true);    // 0x145504380[22284]
			if (OldPercent != LoadingPercent)
			{
				PlayLockSound(); // 0x1453099a0[22284]
			}
			bPanelUnlocked = true;
			SetActorTickEnabled(false);
		}
		return;
	}
	if (!LoadingBar->bHiddenInGame)
	{
		LoadingBar->SetHiddenInGame(true, true);
	}
	const float OldPercent = LoadingPercent;
	LoadingPercent = OldPercent >= 0.98 ? 1.0f : (float)(OldPercent + 0.02);
	if (OldPercent != LoadingPercent)
	{
		LoadingBar->SetScalarParameterValueOnMaterials(FName("Percent"), LoadingPercent);
	}
	if (!bOnScanner && LoadingPercent == 1.0f)
	{
		bPanelUnlocked = false;
		HandPrintIconMesh->SetHiddenInGame(false, true);
		if (OldPercent != LoadingPercent)
		{
			PlayLockSound();
		}
		ScoreboardMesh->SetHiddenInGame(true, true);
		WidgetComponent->SetVisibility(false, true);
		ModerationPanelWidget->SetVisibility(ESlateVisibility::Hidden);
		SavedPawn->SetWidgetInteractionEnabled(false);
		SetActorTickEnabled(false);
	}
}


